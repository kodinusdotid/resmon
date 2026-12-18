// Unit + live tests of lib/local-backend.js (built-in sampler). Reads the real /proc and /sys.
import GLib from 'gi://GLib';
import * as M from '../../extension/resmon@projects.kodinus.id/lib/local-backend.js';

let failed = 0;
const check = (cond, msg) => {
    if (!cond) {
        failed++;
        printerr(`FAIL ${msg}`);
    } else {
        print(`ok   ${msg}`);
    }
};
const same = (a, b, msg) => check(JSON.stringify(a) === JSON.stringify(b), `${msg}${JSON.stringify(a) === JSON.stringify(b) ? '' : ` (got ${JSON.stringify(a)})`}`);

same(M.parseCpuTimes('cpu  100 0 100 700 100 0 0 0 0 0\ncpu0 1\n'), {busy: 200, total: 1000}, 'cpu times');
check(M.parseCpuTimes('garbage') === null, 'cpu garbage');
same(M.countCores('cpu  1\ncpu0 1\ncpu1 1\nintr 1'), 2, 'core count');

const m = M.parseMeminfo('MemTotal: 1000 kB\nMemFree: 100 kB\nMemAvailable: 400 kB\nSwapTotal: 200 kB\nSwapFree: 150 kB\n');
same([m.mem_used, m.swap_used, m.mem_pct, m.swap_pct], [600 * 1024, 50 * 1024, 60, 25], 'meminfo');
const legacy = M.parseMeminfo('MemTotal: 1000 kB\nMemFree: 100 kB\nBuffers: 100 kB\nCached: 100 kB\nSwapTotal: 0 kB\nSwapFree: 0 kB\n');
same([legacy.mem_used, legacy.swap_total, legacy.swap_pct], [700 * 1024, 0, 0], 'meminfo without MemAvailable / swap');
check(M.parseMeminfo('nonsense') === null, 'meminfo garbage');

const route = 'Iface\tDestination\tGateway \tFlags\tRefCnt\tUse\tMetric\tMask\tMTU\tWindow\tIRTT\n' +
    'wlan0\t00000000\t0100A8C0\t0003\t0\t0\t600\t00000000\t0\t0\t0\n' +
    'eth0\t00000000\t0100A8C0\t0003\t0\t0\t100\t00000000\t0\t0\t0\n' +
    'eth0\t0000A8C0\t00000000\t0001\t0\t0\t100\t00FFFFFF\t0\t0\t0\n';
same(M.parseDefaultRoute(route), 'eth0', 'default route picks the lowest metric');
check(M.parseDefaultRoute('') === null, 'default route empty');

const i = (name, kind, state) => ({name, kind, state});
const list = [i('docker0', 'virtual', 'up'), i('enp3s0', 'ethernet', 'down'), i('wlan0', 'wifi', 'up')];
same(M.chooseAuto(list, 'wlan0'), 'wlan0', 'auto: default route wins');
same(M.chooseAuto(list, 'enp3s0'), 'wlan0', 'auto: skips a down default route');
check(M.chooseAuto([i('docker0', 'virtual', 'up')], null) === null, 'auto: virtual only -> none');

same(M.parseDiskstats('   8  0 sda 10 0 1000 5 20 0 2000 9 0 0 0\n   8  1 sda1 10 0 900 5 20 0 1900 9 0 0 0\n', new Set(['sda'])),
    [1000, 2000], 'diskstats counts selected devices only');
same(M.downsampleNet([{ts: 100, secs: 5, rx: 500, tx: 0}, {ts: 105, secs: 5, rx: 1000, tx: 100}], 110, 20, 2),
    [{t: 100, rx_bps: 150, tx_bps: 10}], 'downsample is time-weighted');

for (const [k, v, ok] of [['refresh_ms', '10', false], ['refresh_ms', '2000', true], ['refresh_ms', 'abc', false],
    ['interface', '../etc', false], ['interface', 'wlp2s0', true], ['interface', 'auto', true],
    ['disk_mount', 'rel', false], ['record_resources', 'maybe', false], ['nope', '1', false]]) {
    let got = true;
    try {
        M.validateSetting(k, v);
    } catch (_e) {
        got = false;
    }
    check(got === ok, `validate ${k}=${v} -> ${ok ? 'accepted' : 'rejected'}`);
}

// live run
const loop = new GLib.MainLoop(null, false);
const snaps = [];
let settings = null;
const dir = GLib.build_filenamev([GLib.get_tmp_dir(), `resmon-test-${GLib.random_int()}`]);
const b = new M.LocalBackend({
    onConnected: () => {}, onSnapshot: s => snaps.push(s), onSettings: s => { settings = s; },
}, dir);
b.start();
check(b.connected, 'start() marks it connected');
check(settings?.refresh_ms === 1000, 'defaults delivered on start');

GLib.timeout_add(GLib.PRIORITY_DEFAULT, 2600, () => {
    (async () => {
        const s = snaps[snaps.length - 1];
        check(snaps.length >= 2, 'delivers a snapshot per tick');
        check(s.system.cores > 0 && s.resources.memory?.mem_total > 0, 'snapshot has system + memory');
        check(s.resources.disk?.total > 0, 'snapshot has disk usage');
        check(Array.isArray(await b.history(60, 10)), 'history returns an array');
        const sum = await b.summary(0, 2e10);
        check(typeof sum.rx_bytes === 'number' && typeof sum.peak_rx_bps === 'number', 'summary has totals and peaks');
        check(Array.isArray(await b.daily(14)), 'daily returns an array');
        check((await b.interfaces()).every(x => x.name !== 'lo'), 'interfaces excludes loopback');
        check(await b.setSetting('retention_days', 30), 'setSetting accepts a valid value');
        check(!(await b.setSetting('retention_days', 0)), 'setSetting rejects an invalid value');
        check(settings.retention_days === 30, 'onSettings reflects the change');
        b.stop();
        check(!b.connected, 'stop() disconnects');
        const again = new M.LocalBackend({onSnapshot: () => {}, onSettings: x => { settings = x; }}, dir);
        again.start();
        await new Promise(r => GLib.timeout_add(GLib.PRIORITY_DEFAULT, 300, () => { r(); return GLib.SOURCE_REMOVE; }));
        check(settings.retention_days === 30, 'settings persist across instances');
        again.stop();
        GLib.spawn_command_line_sync(`rm -rf ${GLib.shell_quote(dir)}`);
    })().catch(e => {
        failed++;
        printerr(`exception: ${e.message}\n${e.stack}`);
    }).finally(() => loop.quit());
    return GLib.SOURCE_REMOVE;
});

loop.run();
print(failed ? `${failed} FAILED` : 'local-backend.js: all tests passed');
imports.system.exit(failed ? 1 : 0);
