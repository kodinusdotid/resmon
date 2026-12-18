// Built-in sampler: the same data the resmond daemon provides, read straight
// from /proc and /sys so the extension works on its own. Exposes the same
// methods and callbacks as the D-Bus Client (see client.js).
//
// Detailed history is kept in memory and is lost when the shell restarts;
// settings and per-day traffic totals are saved to a small JSON file.

import Gio from 'gi://Gio';
import GLib from 'gi://GLib';

const AUTO = 'auto';
const RESCAN_US = 10 * 1000000;
const SAVE_EVERY_SECS = 30;
const MAX_BUCKETS = 20000;
const VIRTUAL_BLOCK_PREFIXES = ['loop', 'ram', 'zram', 'dm-', 'md', 'sr', 'fd', 'nbd'];

const DEFAULTS = {
    refresh_ms: 1000,
    interface: AUTO,
    history_window_secs: 300,
    retention_days: 14,
    persist_interval_secs: 5,
    flush_interval_secs: 30,
    disk_mount: '/',
    record_resources: true,
};

const decoder = new TextDecoder();

function readText(path) {
    try {
        const [ok, bytes] = GLib.file_get_contents(path);
        return ok ? decoder.decode(bytes) : null;
    } catch (_e) {
        return null;
    }
}

function readTrim(path) {
    const s = readText(path)?.trim();
    return s ? s : null;
}

function listDir(path) {
    try {
        const en = Gio.File.new_for_path(path).enumerate_children(
            'standard::name', Gio.FileQueryInfoFlags.NONE, null);
        const names = [];
        let info;
        while ((info = en.next_file(null)) !== null)
            names.push(info.get_name());
        en.close(null);
        return names;
    } catch (_e) {
        return [];
    }
}

function integer(value, lo, hi) {
    const text = String(value).trim();
    const n = Number(text);
    if (text === '' || !Number.isInteger(n))
        throw new Error(`'${value}' is not a number`);
    if (n < lo || n > hi)
        throw new Error(`${n} is out of range ${lo}..${hi}`);
    return n;
}

/** Validate one setting; returns the normalised value or throws. */
export function validateSetting(key, value) {
    switch (key) {
    case 'refresh_ms': return integer(value, 500, 10000);
    case 'history_window_secs': return integer(value, 60, 86400);
    case 'retention_days': return integer(value, 1, 365);
    case 'persist_interval_secs': return integer(value, 1, 300);
    case 'flush_interval_secs': return integer(value, 5, 600);
    case 'interface': {
        const v = String(value).trim();
        if (v !== AUTO && !/^[A-Za-z0-9_.:@-]{1,15}$/.test(v))
            throw new Error(`'${value}' is not a valid interface name`);
        return v;
    }
    case 'disk_mount': {
        const v = String(value);
        if (!v.startsWith('/') || v.includes('\0'))
            throw new Error('disk_mount must be an absolute path');
        return v;
    }
    case 'record_resources': {
        const v = String(value).trim();
        if (v === 'true' || v === '1')
            return true;
        if (v === 'false' || v === '0')
            return false;
        throw new Error('record_resources must be true or false');
    }
    default:
        throw new Error(`unknown setting '${key}'`);
    }
}

// ---------- parsers (pure) ----------

export function parseCpuTimes(stat) {
    const line = stat.split('\n').find(l => l.startsWith('cpu '));
    if (!line)
        return null;
    const v = line.trim().split(/\s+/).slice(1).map(x => Number(x) || 0);
    if (v.length < 4)
        return null;
    const g = i => v[i] ?? 0;
    const idle = g(3) + g(4);
    const total = g(0) + g(1) + g(2) + g(3) + g(4) + g(5) + g(6) + g(7);
    return {busy: Math.max(0, total - idle), total};
}

export function countCores(stat) {
    return stat.split('\n').filter(l => /^cpu\d/.test(l)).length;
}

export function parseMeminfo(src) {
    const field = key => {
        const m = src.match(new RegExp(`^${key}:\\s+(\\d+)`, 'm'));
        return m ? Number(m[1]) * 1024 : null;
    };
    const total = field('MemTotal');
    if (total === null)
        return null;
    let avail = field('MemAvailable');
    if (avail === null) {
        const free = field('MemFree');
        if (free === null)
            return null;
        avail = free + (field('Buffers') ?? 0) + (field('Cached') ?? 0);
    }
    const used = Math.max(0, total - avail);
    const swapTotal = field('SwapTotal') ?? 0;
    const swapUsed = Math.max(0, swapTotal - (field('SwapFree') ?? 0));
    const pct = (u, t) => t === 0 ? 0 : 100 * u / t;
    return {
        mem_total: total, mem_used: used, mem_pct: pct(used, total),
        swap_total: swapTotal, swap_used: swapUsed, swap_pct: pct(swapUsed, swapTotal),
    };
}

export function parseDefaultRoute(content) {
    let best = null;
    for (const l of content.split('\n').slice(1)) {
        const f = l.trim().split(/\s+/);
        if (f.length < 8)
            continue;
        const flags = parseInt(f[3], 16);
        const metric = parseInt(f[6], 10);
        const mask = parseInt(f[7], 16);
        if (f[1] === '00000000' && mask === 0 && (flags & 1) === 1 && (!best || metric < best[0]))
            best = [metric, f[0]];
    }
    return best ? best[1] : null;
}

export function chooseAuto(list, defaultRoute) {
    const usable = i => i.state !== 'down' && i.state !== 'notpresent';
    if (defaultRoute && list.some(i => i.name === defaultRoute && usable(i)))
        return defaultRoute;
    for (const kind of ['ethernet', 'wifi']) {
        const hit = list.find(i => i.kind === kind && i.state === 'up');
        if (hit)
            return hit.name;
    }
    return null;
}

export function parseDiskstats(src, devices) {
    let r = 0, w = 0;
    for (const l of src.split('\n')) {
        const f = l.trim().split(/\s+/);
        if (f.length >= 10 && devices.has(f[2])) {
            r += Number(f[5]) || 0;
            w += Number(f[9]) || 0;
        }
    }
    return [r, w];
}

/** Time-weighted average rate per slot; empty slots are omitted. */
export function downsampleNet(buckets, now, window, maxPoints) {
    const start = now - window;
    const w = Math.max(1, Math.floor(window / Math.max(1, maxPoints)));
    const out = [];
    for (const b of buckets) {
        if (b.ts < start || b.ts > now)
            continue;
        const slot = Math.floor((b.ts - start) / w);
        const last = out[out.length - 1];
        if (last && last.slot === slot) {
            last.rx += b.rx;
            last.tx += b.tx;
            last.secs += b.secs;
        } else {
            out.push({slot, rx: b.rx, tx: b.tx, secs: b.secs});
        }
    }
    return out.map(o => ({t: start + o.slot * w, rx_bps: o.rx / o.secs, tx_bps: o.tx / o.secs}));
}

function localDay(ts) {
    return GLib.DateTime.new_from_unix_local(ts).format('%Y-%m-%d');
}

const nowSecs = () => Math.floor(GLib.get_real_time() / 1e6);

// ---------- backend ----------

export class LocalBackend {
    /**
     * @param {object} cb  {onConnected(bool), onSnapshot(obj), onSettings(obj)}
     * @param {string|null} stateDir  where settings/daily totals are saved; null disables saving
     */
    constructor(cb, stateDir = null) {
        this._cb = cb;
        this._stateDir = stateDir;
        this._stateFile = stateDir ? GLib.build_filenamev([stateDir, 'state.json']) : null;
        this._settings = {...DEFAULTS};
        this._daily = {};
        this._totals = {};
        this._dirty = false;
        this._tickId = 0;
        this._saveId = 0;
        this._running = false;
        this._resetRuntime();
    }

    get connected() {
        return this._running;
    }

    _resetRuntime() {
        this._ifaces = [];
        this._route = null;
        this._devices = new Set();
        this._lastScan = 0;
        this._prevNet = null;
        this._prevCpu = null;
        this._prevDisk = null;
        this._session = [0, 0];
        this._netAcc = null;
        this._netBuckets = [];
        this._sys = null;
    }

    start() {
        if (this._running)
            return;
        this._running = true;
        this._resetRuntime();
        this._load();
        this._sys = this._readSystem();
        this._cb.onConnected?.(true);
        this._cb.onSettings?.({...this._settings});
        this._tick();
        this._saveId = GLib.timeout_add_seconds(GLib.PRIORITY_LOW, SAVE_EVERY_SECS, () => {
            this._save();
            return GLib.SOURCE_CONTINUE;
        });
    }

    stop() {
        if (!this._running)
            return;
        this._running = false;
        if (this._tickId) {
            GLib.source_remove(this._tickId);
            this._tickId = 0;
        }
        if (this._saveId) {
            GLib.source_remove(this._saveId);
            this._saveId = 0;
        }
        this._save();
    }

    // ----- persistence -----

    _load() {
        if (!this._stateFile)
            return;
        const text = readText(this._stateFile);
        if (!text)
            return;
        try {
            const data = JSON.parse(text);
            for (const [k, v] of Object.entries(data.settings ?? {})) {
                try {
                    this._settings[k] = validateSetting(k, v);
                } catch (_e) { /* ignore an invalid stored value */ }
            }
            this._daily = data.daily ?? {};
            this._totals = data.totals ?? {};
        } catch (e) {
            console.warn(`resmon: ignoring unreadable state file: ${e.message}`);
        }
    }

    _save() {
        if (!this._stateFile || !this._dirty)
            return;
        try {
            this._pruneDaily();
            GLib.mkdir_with_parents(this._stateDir, 0o755);
            GLib.file_set_contents(this._stateFile, JSON.stringify({
                settings: this._settings, daily: this._daily, totals: this._totals,
            }));
            this._dirty = false;
        } catch (e) {
            console.warn(`resmon: could not save state: ${e.message}`);
        }
    }

    _pruneDaily() {
        const days = Object.keys(this._daily).sort();
        for (const day of days.slice(0, Math.max(0, days.length - this._settings.retention_days)))
            delete this._daily[day];
    }

    // ----- readers -----

    _readSystem() {
        const stat = readText('/proc/stat') ?? '';
        const cpuinfo = readText('/proc/cpuinfo') ?? '';
        const model = cpuinfo.split('\n')
            .find(l => /^(model name|Model|Hardware)/.test(l))?.split(':')[1]?.trim() ?? '';
        const osr = readText('/etc/os-release') ?? '';
        return {
            hostname: readTrim('/proc/sys/kernel/hostname') ?? '',
            os: osr.match(/^PRETTY_NAME="?([^"\n]*)"?/m)?.[1] ?? 'Linux',
            kernel: readTrim('/proc/sys/kernel/osrelease') ?? '',
            cpu_model: model,
            cores: countCores(stat),
        };
    }

    _readInterface(name) {
        const dir = `/sys/class/net/${name}`;
        if (!GLib.file_test(dir, GLib.FileTest.IS_DIR))
            return null;
        let target = '';
        try {
            target = GLib.file_read_link(dir);
        } catch (_e) { /* not a symlink */ }
        let kind;
        if (GLib.file_test(`${dir}/wireless`, GLib.FileTest.EXISTS) ||
            GLib.file_test(`${dir}/phy80211`, GLib.FileTest.EXISTS))
            kind = 'wifi';
        else if (target.includes('/devices/virtual/'))
            kind = 'virtual';
        else if (readTrim(`${dir}/type`) === '1')
            kind = 'ethernet';
        else
            kind = 'other';
        const speed = Number(readTrim(`${dir}/speed`));
        const mtu = Number(readTrim(`${dir}/mtu`));
        const mac = readTrim(`${dir}/address`);
        return {
            name,
            kind,
            state: readTrim(`${dir}/operstate`) ?? 'unknown',
            mac: mac && mac !== '00:00:00:00:00:00' ? mac : null,
            mtu: mtu > 0 ? mtu : null,
            speed_mbps: speed > 0 ? speed : null,
        };
    }

    _scan(nowUs) {
        this._ifaces = listDir('/sys/class/net')
            .filter(n => n !== 'lo')
            .map(n => this._readInterface(n))
            .filter(Boolean)
            .sort((a, b) => a.name < b.name ? -1 : 1);
        this._route = parseDefaultRoute(readText('/proc/net/route') ?? '');
        this._devices = new Set(listDir('/sys/block')
            .filter(n => !VIRTUAL_BLOCK_PREFIXES.some(p => n.startsWith(p))));
        this._lastScan = nowUs;
    }

    _resolveIface() {
        return this._settings.interface === AUTO
            ? chooseAuto(this._ifaces, this._route)
            : this._settings.interface;
    }

    _diskUsage(mount) {
        try {
            const info = Gio.File.new_for_path(mount).query_filesystem_info(
                'filesystem::size,filesystem::free,filesystem::used', null);
            const total = info.get_attribute_uint64('filesystem::size');
            const free = info.get_attribute_uint64('filesystem::free');
            const used = info.has_attribute('filesystem::used')
                ? info.get_attribute_uint64('filesystem::used') : Math.max(0, total - free);
            const denom = used + free;
            return {mount, total, used, available: free, pct: denom === 0 ? 0 : 100 * used / denom};
        } catch (_e) {
            return null;
        }
    }

    // ----- sampling -----

    _tick() {
        this._tickId = 0;
        if (!this._running)
            return;
        const nowUs = GLib.get_monotonic_time();
        const wall = nowSecs();
        if (this._lastScan === 0 || nowUs - this._lastScan >= RESCAN_US)
            this._scan(nowUs);

        const network = this._sampleNetwork(nowUs, wall);
        const resources = this._sampleResources(nowUs);
        this._closeBucket(wall, false);

        this._tickId = GLib.timeout_add(GLib.PRIORITY_DEFAULT, this._settings.refresh_ms, () => {
            this._tick();
            return GLib.SOURCE_REMOVE;
        });
        this._cb.onSnapshot?.({
            ts: wall,
            interval_ms: this._settings.refresh_ms,
            network,
            resources,
            system: this._sys,
        });
    }

    _sampleNetwork(nowUs, wall) {
        const st = {
            available: false, error: null, iface: null, auto: this._settings.interface === AUTO,
            info: null, ip: null, rx_bps: 0, tx_bps: 0,
            session_rx: this._session[0], session_tx: this._session[1],
            total_rx: 0, total_tx: 0,
        };
        const name = this._resolveIface();
        if (!name) {
            this._prevNet = null;
            st.error = 'no active network interface';
            return st;
        }
        st.iface = name;
        st.info = this._ifaces.find(i => i.name === name) ?? null;

        const rxText = readTrim(`/sys/class/net/${name}/statistics/rx_bytes`);
        const txText = readTrim(`/sys/class/net/${name}/statistics/tx_bytes`);
        if (rxText === null || txText === null) {
            this._prevNet = null;
            this._lastScan = 0; // the interface may have vanished: rescan next tick
            st.error = `interface ${name} is unavailable`;
            return st;
        }
        const rx = Number(rxText), tx = Number(txText);
        st.available = true;

        const prev = this._prevNet;
        this._prevNet = {name, rx, tx, at: nowUs};
        if (prev && prev.name === name && rx >= prev.rx && tx >= prev.tx && nowUs > prev.at)
            this._addDelta(st, name, rx - prev.rx, tx - prev.tx, (nowUs - prev.at) / 1e6, wall);

        const [trx, ttx] = this._totals[name] ?? [0, 0];
        st.total_rx = trx;
        st.total_tx = ttx;
        st.session_rx = this._session[0];
        st.session_tx = this._session[1];
        return st;
    }

    _addDelta(st, name, drx, dtx, secs, wall) {
        st.rx_bps = drx / secs;
        st.tx_bps = dtx / secs;
        this._session[0] += drx;
        this._session[1] += dtx;

        const total = this._totals[name] ?? [0, 0];
        total[0] += drx;
        total[1] += dtx;
        this._totals[name] = total;

        const day = localDay(wall);
        const d = this._daily[day] ?? [0, 0];
        d[0] += drx;
        d[1] += dtx;
        this._daily[day] = d;
        this._dirty = true;

        if (this._netAcc && this._netAcc.iface !== name)
            this._closeBucket(wall, true);
        // a delta covers the interval that ended now, so the bucket starts `secs` earlier
        this._netAcc ??= {start: Math.round(wall - secs), iface: name, rx: 0, tx: 0};
        this._netAcc.rx += drx;
        this._netAcc.tx += dtx;
    }

    _sampleResources(nowUs) {
        let cpuPct = null;
        const stat = readText('/proc/stat');
        const times = stat ? parseCpuTimes(stat) : null;
        if (times) {
            const p = this._prevCpu;
            if (p && times.total > p.total && times.busy >= p.busy)
                cpuPct = Math.min(100, 100 * (times.busy - p.busy) / (times.total - p.total));
            this._prevCpu = times;
        }

        let dr = null, dw = null;
        const ds = readText('/proc/diskstats');
        if (ds) {
            const [r, w] = parseDiskstats(ds, this._devices);
            const p = this._prevDisk;
            if (p && nowUs > p.at && r >= p.r && w >= p.w) {
                const secs = (nowUs - p.at) / 1e6;
                dr = (r - p.r) * 512 / secs;
                dw = (w - p.w) * 512 / secs;
            }
            this._prevDisk = {r, w, at: nowUs};
        }

        const load = readText('/proc/loadavg')?.trim().split(/\s+/).slice(0, 3).map(Number);
        const mem = readText('/proc/meminfo');
        const up = Number(readText('/proc/uptime')?.split(/\s+/)[0]);
        return {
            cpu_pct: cpuPct,
            cores: this._sys.cores,
            load: load?.length === 3 && load.every(Number.isFinite) ? load : null,
            memory: mem ? parseMeminfo(mem) : null,
            disk: this._diskUsage(this._settings.disk_mount),
            disk_read_bps: dr,
            disk_write_bps: dw,
            uptime_secs: Number.isFinite(up) ? up : null,
        };
    }

    _closeBucket(wall, force) {
        const a = this._netAcc;
        if (!a || !(force || wall - a.start >= this._settings.persist_interval_secs))
            return;
        this._netBuckets.push({ts: a.start, secs: Math.max(1, wall - a.start), iface: a.iface, rx: a.rx, tx: a.tx});
        this._netAcc = null;
        if (this._netBuckets.length > MAX_BUCKETS)
            this._netBuckets.splice(0, this._netBuckets.length - MAX_BUCKETS);
    }

    /** Closed buckets plus the one still being filled. */
    _allBuckets(wall) {
        const out = [...this._netBuckets];
        const a = this._netAcc;
        if (a)
            out.push({ts: a.start, secs: Math.max(1, wall - a.start), iface: a.iface, rx: a.rx, tx: a.tx});
        return out;
    }

    // ----- API (same shape as the D-Bus Client) -----

    async history(windowSecs, maxPoints) {
        const now = nowSecs();
        const window = Math.min(Math.max(windowSecs, 10), 31 * 86400);
        return downsampleNet(this._allBuckets(now), now, window, Math.min(Math.max(maxPoints, 1), 2000));
    }

    async historyRange(start, end, maxPoints) {
        end = Math.max(end, start + 10);
        const rows = this._allBuckets(nowSecs()).filter(b => b.ts < end);
        return downsampleNet(rows, end, end - start, Math.min(Math.max(maxPoints, 1), 2000));
    }

    async summary(start, end) {
        const s = {rx_bytes: 0, tx_bytes: 0, covered_secs: 0,
            peak_rx_bps: 0, peak_tx_bps: 0, avg_rx_bps: 0, avg_tx_bps: 0};
        for (const b of this._allBuckets(nowSecs())) {
            if (b.ts < start || b.ts >= end)
                continue;
            s.rx_bytes += b.rx;
            s.tx_bytes += b.tx;
            s.covered_secs += b.secs;
            s.peak_rx_bps = Math.max(s.peak_rx_bps, b.rx / b.secs);
            s.peak_tx_bps = Math.max(s.peak_tx_bps, b.tx / b.secs);
        }
        if (s.covered_secs > 0) {
            s.avg_rx_bps = s.rx_bytes / s.covered_secs;
            s.avg_tx_bps = s.tx_bytes / s.covered_secs;
        }
        return s;
    }

    /** [{day: 'YYYY-MM-DD', rx_bytes, tx_bytes}], oldest first. */
    async daily(days) {
        const first = localDay(nowSecs() - (Math.max(days, 1) - 1) * 86400);
        return Object.keys(this._daily).filter(d => d >= first).sort()
            .map(day => ({day, rx_bytes: this._daily[day][0], tx_bytes: this._daily[day][1]}));
    }

    async interfaces() {
        if (this._ifaces.length === 0)
            this._scan(GLib.get_monotonic_time());
        return this._ifaces;
    }

    async setSetting(key, value) {
        try {
            this._settings[key] = validateSetting(key, value);
        } catch (e) {
            console.warn(`resmon: setting ${key} rejected: ${e.message}`);
            return false;
        }
        this._dirty = true;
        this._save();
        this._cb.onSettings?.({...this._settings});
        if (this._running && (key === 'refresh_ms' || key === 'interface')) {
            if (key === 'interface') {
                this._lastScan = 0;
                this._prevNet = null;
            }
            if (this._tickId)
                GLib.source_remove(this._tickId);
            this._tick();
        }
        return true;
    }
}
