// NetSpeed & Resource Monitor – GNOME Shell presentation layer.
// Measuring happens in lib/backend.js (built-in sampler, or the optional resmond daemon); this file only renders.

import Clutter from 'gi://Clutter';
import GLib from 'gi://GLib';
import GObject from 'gi://GObject';
import St from 'gi://St';

import {Extension} from 'resource:///org/gnome/shell/extensions/extension.js';
import * as Main from 'resource:///org/gnome/shell/ui/main.js';
import * as PanelMenu from 'resource:///org/gnome/shell/ui/panelMenu.js';
import * as PopupMenu from 'resource:///org/gnome/shell/ui/popupMenu.js';

import {Backend} from './lib/backend.js';
import {NetworkName} from './lib/network-name.js';
import {TrafficGraph} from './lib/graph.js';
import {
    formatClock, formatDate, formatDayLabel, formatPercent, formatRange, formatRate,
    formatSize, formatSpan, formatUptime, formatWindow,
} from './lib/format.js';

const DASH = '—';
const V = Clutter.Orientation.VERTICAL;
const LIVE_WINDOWS = [60, 300, 900, 3600];
const HISTORY_RANGES = [3600, 21600, 86400, 604800];
const REFRESHES = [[500, '0.5 s'], [1000, '1 s'], [2000, '2 s'], [5000, '5 s']];
const GRAPH_POINTS = 150;
const DAILY_DAYS = 14;
const HISTORY_REFRESH_SECONDS = 15;

const box = (vertical, cls = '', extra = {}) =>
    new St.BoxLayout({x_expand: true, ...(vertical ? {orientation: V} : {}), style_class: cls, ...extra});
const SETTINGS_RETENTION = [[7, '7 d'], [14, '14 d'], [30, '30 d'], [90, '90 d']];
const label = (text, cls = '', extra = {}) => new St.Label({text, style_class: cls, ...extra});

/** Horizontal bar made of one or more coloured segments sized as fractions of the track. */
class SegBar {
    constructor() {
        this.actor = new St.BoxLayout({style_class: 'resmon-bar-track', x_expand: true, y_align: Clutter.ActorAlign.CENTER});
        this._segs = [];
        this._fracs = [];
        this._id = this.actor.connect('notify::width', () => this._layout());
    }

    /** @param {{frac: number, cls: string}[]} segments */
    set(segments) {
        while (this._segs.length < segments.length) {
            const w = new St.Widget({style_class: 'resmon-bar-seg'});
            this.actor.add_child(w);
            this._segs.push(w);
        }
        this._segs.forEach((w, i) => {
            const seg = segments[i];
            w.visible = !!seg;
            if (seg)
                w.style_class = `resmon-bar-seg ${seg.cls}`;
        });
        this._fracs = segments.map(s => (Number.isFinite(s.frac) ? Math.max(0, Math.min(1, s.frac)) : 0));
        this._layout();
    }

    setPercent(pct) {
        const cls = pct >= 90 ? 'crit' : pct >= 75 ? 'warn' : 'accent';
        this.set([{frac: (pct ?? 0) / 100, cls}]);
    }

    _layout() {
        const total = this.actor.width;
        this._fracs.forEach((f, i) => this._segs[i].set_width(Math.round(total * f)));
    }

    destroy() {
        if (this._id) {
            this.actor.disconnect(this._id);
            this._id = 0;
        }
        this.actor?.destroy();
        this.actor = null;
        this._segs = [];
    }
}

/** Row of pill buttons with one active value. */
class Chips {
    constructor(items, onSelect) {
        this.actor = box(false, 'resmon-chips');
        this._btns = new Map();
        for (const [value, text] of items) {
            const b = new St.Button({label: text, style_class: 'resmon-chip', can_focus: true, x_expand: true});
            b.connect('clicked', () => onSelect(value));
            this.actor.add_child(b);
            this._btns.set(value, b);
        }
    }

    setActive(value) {
        for (const [v, b] of this._btns) {
            if (v === value)
                b.add_style_class_name('active');
            else
                b.remove_style_class_name('active');
        }
    }
}

const Indicator = GObject.registerClass(
class ResmonIndicator extends PanelMenu.Button {
    _init(extension) {
        super._init(0.5, 'NetSpeed & Resource Monitor');
        this._ext = extension;
        this._snap = null;
        this._settings = null;
        this._bars = [];
                this._liveReq = 0;
        this._histReq = 0;
        this._histTimer = 0;
        this._tab = 'live';
        this._hRange = 3600;
        this._hEnd = null; // null = up to now

        this._buildPanel();
        this._buildPopup();

        this._openId = this.menu.connect('open-state-changed', (_m, open) => {
            if (open)
                this._onOpen();
            else
                this._stopHistTimer();
        });

        this._netName = new NetworkName();
        this._netName.start();
        this._client = new Backend({
            onConnected: ok => this._onConnected(ok),
            onSnapshot: s => this._onSnapshot(s),
            onSettings: s => this._onSettings(s),
        }, GLib.build_filenamev([GLib.get_user_data_dir(), extension.uuid]));
        this._client.start();
    }

    // ================= panel =================

    _buildPanel() {
        const b = new St.BoxLayout({style_class: 'resmon-panel-box panel-status-menu-box', y_align: Clutter.ActorAlign.CENTER});
        this._down = label(`↓ ${DASH}`, 'resmon-panel-label', {y_align: Clutter.ActorAlign.CENTER});
        this._up = label(`↑ ${DASH}`, 'resmon-panel-label', {y_align: Clutter.ActorAlign.CENTER});
        b.add_child(this._down);
        b.add_child(this._up);
        b.add_style_class_name('resmon-offline');
        this.add_child(b);
        this._panelBox = b;
    }

    // ================= popup =================

    _addContent(actor) {
        const item = new PopupMenu.PopupBaseMenuItem({reactive: false, can_focus: false, style_class: 'resmon-content'});
        item.add_child(actor);
        this.menu.addMenuItem(item);
        return item;
    }

    _card(title) {
        const c = box(true, 'resmon-card');
        if (title)
            c.add_child(label(title.toUpperCase(), 'resmon-card-title'));
        return c;
    }

    _rows() {
        return box(true, 'resmon-rows');
    }

    _kv(parent, key) {
        const row = box(false);
        row.add_child(label(key, 'resmon-key', {x_expand: true}));
        const v = label(DASH, 'resmon-value', {x_align: Clutter.ActorAlign.END});
        row.add_child(v);
        parent.add_child(row);
        return v;
    }

    _barRow(parent, key) {
        const wrap = box(true, 'resmon-bar-row');
        const row = box(false);
        row.add_child(label(key, 'resmon-key', {x_expand: true}));
        const v = label(DASH, 'resmon-value', {x_align: Clutter.ActorAlign.END});
        row.add_child(v);
        wrap.add_child(row);
        const bar = new SegBar();
        this._bars.push(bar);
        wrap.add_child(bar.actor);
        parent.add_child(wrap);
        return {value: v, bar};
    }

    _speedTile(parent, caption, cls) {
        const t = this._card();
        const v = label(DASH, `resmon-speed ${cls}`);
        t.add_child(v);
        t.add_child(label(caption, 'resmon-caption'));
        parent.add_child(t);
        t.x_expand = true;
        return v;
    }

    _graphBlock(card) {
        const graph = new TrafficGraph();
        card.add_child(graph);
        const axis = box(false);
        const start = label('', 'resmon-axis-label', {x_expand: true});
        const scale = label('', 'resmon-axis-label', {x_expand: true, x_align: Clutter.ActorAlign.CENTER});
        const end = label('now', 'resmon-axis-label');
        axis.add_child(start);
        axis.add_child(scale);
        axis.add_child(end);
        card.add_child(axis);
        graph.onScale = text => {
            if (scale.text !== text)
                scale.text = text;
        };
        return {graph, start, end};
    }

    _buildPopup() {
        this.menu.actor.add_style_class_name('resmon-popup');
        const root = box(true, 'resmon-root');

        this._msg = label('Starting…', 'resmon-empty');
        root.add_child(this._msg);

        // ---- tabs ----
        this._tabs = box(false, 'resmon-tabs');
        this._tabBtns = {};
        for (const [id, text] of [['live', 'Live'], ['history', 'History'], ['settings', 'Settings']]) {
            const b = new St.Button({label: text, style_class: 'resmon-tab', can_focus: true, x_expand: true});
            b.connect('clicked', () => this._showTab(id));
            this._tabs.add_child(b);
            this._tabBtns[id] = b;
        }
        root.add_child(this._tabs);

        // ---- LIVE ----
        const live = box(true, 'resmon-page');
        const speeds = box(false, 'resmon-hgap');
        this._dSpeed = this._speedTile(speeds, '↓ Download', 'resmon-down');
        this._uSpeed = this._speedTile(speeds, '↑ Upload', 'resmon-up');
        live.add_child(speeds);

        const gcard = this._card('Traffic');
        const lg = this._graphBlock(gcard);
        this._lGraph = lg.graph;
        this._lAxisStart = lg.start;
        this._lChips = new Chips(LIVE_WINDOWS.map(s => [s, formatWindow(s)]), s => this._client?.setSetting('history_window_secs', s));
        gcard.add_child(this._lChips.actor);
        live.add_child(gcard);

        const info = this._card('Connection');
        const infoRows = this._rows();
        this._iNetwork = this._kv(infoRows, 'Connected to');
        this._iIface = this._kv(infoRows, 'Interface');
        this._iIp = this._kv(infoRows, 'Address');
        this._iLink = this._kv(infoRows, 'Link speed');
        this._iSession = this._kv(infoRows, 'Session ↓ / ↑');
        this._iTotal = this._kv(infoRows, 'Total ↓ / ↑');
        info.add_child(infoRows);
        live.add_child(info);

        const res = this._card('Resources');
        this._cpu = this._barRow(res, 'CPU');
        this._ram = this._barRow(res, 'Memory');
        this._swap = this._barRow(res, 'Swap');
        this._disk = this._barRow(res, 'Disk');
        const more = this._rows();
        this._diskIo = this._kv(more, 'Disk read / write');
        this._uptime = this._kv(more, 'Uptime');
        this._load = this._kv(more, 'Load average');
        res.add_child(more);
        this._foot = label('', 'resmon-footer');
        this._foot.clutter_text.line_wrap = true;
        res.add_child(this._foot);
        live.add_child(res);
        this._pages = {live};
        root.add_child(live);

        // ---- HISTORY ----
        const hist = box(true, 'resmon-page');
        const nav = this._card();
        this._hChips = new Chips(HISTORY_RANGES.map(s => [s, formatRange(s)]), s => this._setHistRange(s));
        nav.add_child(this._hChips.actor);
        const navRow = box(false, 'resmon-hgap');
        this._hPrev = new St.Button({label: '◀', style_class: 'resmon-chip', can_focus: true});
        this._hNavIds = [[this._hPrev, this._hPrev.connect('clicked', () => this._navigate(-1))]];
        this._hSpan = label('', 'resmon-span', {x_expand: true, x_align: Clutter.ActorAlign.CENTER, y_align: Clutter.ActorAlign.CENTER});
        this._hNext = new St.Button({label: '▶', style_class: 'resmon-chip', can_focus: true});
        this._hNavIds.push([this._hNext, this._hNext.connect('clicked', () => this._navigate(1))]);
        this._hNow = new St.Button({label: 'Latest', style_class: 'resmon-chip', can_focus: true});
        this._hNavIds.push([this._hNow, this._hNow.connect('clicked', () => this._goLatest())]);
        navRow.add_child(this._hPrev);
        navRow.add_child(this._hSpan);
        navRow.add_child(this._hNext);
        navRow.add_child(this._hNow);
        nav.add_child(navRow);
        hist.add_child(nav);

        const hg = this._card('Traffic');
        const hb = this._graphBlock(hg);
        this._hGraph = hb.graph;
        this._hAxisStart = hb.start;
        this._hAxisEnd = hb.end;
        this._hEmpty = label('No data recorded for this period', 'resmon-empty', {x_align: Clutter.ActorAlign.CENTER});
        hg.add_child(this._hEmpty);
        hist.add_child(hg);

        const sum = this._card('Period summary');
        const sumRows = this._rows();
        this._sDown = this._kv(sumRows, '↓ Downloaded');
        this._sUp = this._kv(sumRows, '↑ Uploaded');
        this._sPeak = this._kv(sumRows, 'Peak ↓ / ↑');
        this._sAvg = this._kv(sumRows, 'Average ↓ / ↑');
        this._sCover = this._kv(sumRows, 'Data coverage');
        sum.add_child(sumRows);
        hist.add_child(sum);

        const daily = this._card(`Daily usage · last ${DAILY_DAYS} days`);
        this._dailyBox = box(true, 'resmon-rows');
        daily.add_child(this._dailyBox);
        hist.add_child(daily);
        this._pages.history = hist;
        root.add_child(hist);

        // ---- SETTINGS ----
        const set = box(true, 'resmon-page');
        const ifc = this._card('Network interface');
        this._ifaceBox = box(true, 'resmon-rows');
        ifc.add_child(this._ifaceBox);
        set.add_child(ifc);

        const rf = this._card('Refresh interval');
        this._rChips = new Chips(REFRESHES.map(([ms, t]) => [ms, t]), ms => this._client?.setSetting('refresh_ms', ms));
        rf.add_child(this._rChips.actor);
        set.add_child(rf);

        const rt = this._card('Keep detailed history for');
        this._tChips = new Chips(SETTINGS_RETENTION, d => this._client?.setSetting('retention_days', d));
        rt.add_child(this._tChips.actor);
        rt.add_child(label('Daily totals are always kept for 400 days.', 'resmon-caption'));
        set.add_child(rt);
        this._pages.settings = set;
        root.add_child(set);

        this._root = root;
        this._addContent(root);
        this._hChips.setActive(this._hRange);
        this._showTab('live', false);
        this._setOnline(false);
    }

    _setOnline(ok) {
        this._online = ok;
        this._msg.visible = !ok;
        this._tabs.visible = ok;
        this._applyTabVisibility();
        if (!ok) {
            this._down.text = `↓ ${DASH}`;
            this._up.text = `↑ ${DASH}`;
            this._panelBox.add_style_class_name('resmon-offline');
        } else {
            this._panelBox.remove_style_class_name('resmon-offline');
        }
    }

    _applyTabVisibility() {
        for (const [id, page] of Object.entries(this._pages))
            page.visible = !!this._online && this._tab === id;
    }

    _showTab(id, load = true) {
        this._tab = id;
        for (const [k, b] of Object.entries(this._tabBtns)) {
            if (k === id)
                b.add_style_class_name('active');
            else
                b.remove_style_class_name('active');
        }
        this._applyTabVisibility();
        this._stopHistTimer();
        if (!load)
            return;
        if (id === 'history')
            this._startHistTimer();
        else if (id === 'settings')
            this._loadSettingsTab();
        else if (this._snap)
            this._renderLive(this._snap);
    }

    // ================= events =================

    _onConnected(ok) {
        this._setOnline(ok);
        if (ok) {
            this._msg.text = '';
            this._loadLiveHistory();
        } else {
            this._snap = null;
            this._msg.text = 'Monitoring is not running.';
            this._lGraph.clear();
            this._stopHistTimer();
        }
    }

    _onSettings(s) {
        this._settings = s;
        this._lGraph.setWindow(s.history_window_secs);
        this._lAxisStart.text = `−${formatWindow(s.history_window_secs)}`;
        this._lChips.setActive(s.history_window_secs);
        this._rChips.setActive(s.refresh_ms);
        this._tChips.setActive(s.retention_days);
        if (this.menu.isOpen && this._tab === 'live')
            this._loadLiveHistory();
        if (this.menu.isOpen && this._tab === 'settings')
            this._loadSettingsTab();
    }

    _onOpen() {
        if (this._tab === 'live') {
            if (this._snap)
                this._renderLive(this._snap);
            this._loadLiveHistory();
        } else if (this._tab === 'history') {
            this._startHistTimer();
        } else {
            this._loadSettingsTab();
        }
    }

    _onSnapshot(s) {
        this._snap = s;
        const n = s.network;
        this._down.text = n.available ? `↓ ${formatRate(n.rx_bps)}` : `↓ ${DASH}`;
        this._up.text = n.available ? `↑ ${formatRate(n.tx_bps)}` : `↑ ${DASH}`;
        if (n.available)
            this._lGraph.push(s.ts, n.rx_bps, n.tx_bps);
        if (this.menu.isOpen && this._tab === 'live') {
            this._renderLive(s);
            this._lGraph.queue_repaint();
        }
    }

    // ================= live =================

    async _loadLiveHistory() {
        if (!this._client?.connected)
            return;
        const req = ++this._liveReq;
        const secs = this._settings?.history_window_secs ?? 300;
        this._lGraph.setWindow(secs);
        const h = await this._client.history(secs, GRAPH_POINTS);
        if (req === this._liveReq && h)
            this._lGraph.setHistory(h);
    }

    _renderLive(s) {
        const n = s.network, r = s.resources;
        const ok = n.available;
        this._dSpeed.text = ok ? formatRate(n.rx_bps) : DASH;
        this._uSpeed.text = ok ? formatRate(n.tx_bps) : DASH;

        this._iNetwork.text = (ok && this._netName?.get(n.iface)) || DASH;
        if (n.iface && ok)
            this._iIface.text = n.auto ? `Auto (${n.iface})` : n.iface;
        else
            this._iIface.text = n.error ?? DASH;
        this._iIp.text = n.ip ?? DASH;
        this._iLink.text = n.info?.speed_mbps ? `${n.info.speed_mbps} Mbit/s` : DASH;
        this._iSession.text = n.iface ? `${formatSize(n.session_rx)} / ${formatSize(n.session_tx)}` : DASH;
        this._iTotal.text = n.iface ? `${formatSize(n.total_rx)} / ${formatSize(n.total_tx)}` : DASH;

        const cpu = r.cpu_pct;
        this._cpu.value.text = cpu == null ? DASH : `${formatPercent(cpu)}${r.cores ? ` · ${r.cores} cores` : ''}`;
        this._cpu.bar.setPercent(cpu ?? 0);
        const m = r.memory;
        this._ram.value.text = m ? `${formatSize(m.mem_used)} / ${formatSize(m.mem_total)} · ${formatPercent(m.mem_pct)}` : DASH;
        this._ram.bar.setPercent(m?.mem_pct ?? 0);
        this._swap.value.text = !m ? DASH : m.swap_total === 0 ? 'none' : `${formatSize(m.swap_used)} / ${formatSize(m.swap_total)} · ${formatPercent(m.swap_pct)}`;
        this._swap.bar.setPercent(m?.swap_pct ?? 0);
        const d = r.disk;
        this._disk.value.text = d ? `${d.mount}: ${formatSize(d.used)} / ${formatSize(d.total)} · ${formatPercent(d.pct)}` : DASH;
        this._disk.bar.setPercent(d?.pct ?? 0);
        this._diskIo.text = r.disk_read_bps == null ? DASH : `${formatRate(r.disk_read_bps)} / ${formatRate(r.disk_write_bps)}`;
        this._uptime.text = r.uptime_secs == null ? DASH : formatUptime(r.uptime_secs);
        this._load.text = r.load ? r.load.map(v => v.toFixed(2)).join('  ') : DASH;
        const sys = s.system;
        this._foot.text = [sys.hostname, sys.os, `kernel ${sys.kernel}`, sys.cpu_model].filter(Boolean).join(' · ');
    }

    // ================= history =================

    _startHistTimer() {
        this._stopHistTimer();
        this._loadHistoryTab();
        this._histTimer = GLib.timeout_add_seconds(GLib.PRIORITY_DEFAULT, HISTORY_REFRESH_SECONDS, () => {
            if (this._hEnd === null && this.menu.isOpen && this._tab === 'history')
                this._loadHistoryTab();
            return GLib.SOURCE_CONTINUE;
        });
    }

    _stopHistTimer() {
        if (this._histTimer) {
            GLib.source_remove(this._histTimer);
            this._histTimer = 0;
        }
    }

    _setHistRange(secs) {
        this._hRange = secs;
        this._hChips.setActive(secs);
        this._loadHistoryTab();
    }

    _navigate(dir) {
        const now = Math.floor(Date.now() / 1000);
        const end = (this._hEnd ?? now) + dir * this._hRange;
        this._hEnd = end >= now ? null : end;
        this._loadHistoryTab();
    }

    _goLatest() {
        this._hEnd = null;
        this._loadHistoryTab();
    }

    async _loadHistoryTab() {
        if (!this._client?.connected)
            return;
        const req = ++this._histReq;
        const now = Math.floor(Date.now() / 1000);
        const end = this._hEnd ?? now;
        const start = end - this._hRange;

        this._hChips.setActive(this._hRange);
        this._hSpan.text = formatSpan(start, end);
        const latest = this._hEnd === null;
        this._hNext.reactive = this._hNext.can_focus = !latest;
        this._hNext.opacity = latest ? 90 : 255;
        this._hNow.visible = !latest;
        this._hGraph.setSpan(start, end);
        this._hAxisStart.text = this._hRange > 86400 ? formatDate(start) : formatClock(start);
        this._hAxisEnd.text = latest ? 'now' : this._hRange > 86400 ? formatDate(end) : formatClock(end);

        const [pts, sum, daily] = await Promise.all([
            this._client.historyRange(start, end, 120),
            this._client.summary(start, end + 1),
            this._client.daily(DAILY_DAYS),
        ]);
        if (req !== this._histReq)
            return; // superseded by a newer navigation

        this._hGraph.setHistory(pts ?? []);
        this._hEmpty.visible = !pts || pts.length === 0;
        this._renderSummary(sum, end - start);
        this._renderDaily(daily);
    }

    _renderSummary(s, spanSecs) {
        if (!s) {
            for (const l of [this._sDown, this._sUp, this._sPeak, this._sAvg, this._sCover])
                l.text = DASH;
            return;
        }
        this._sDown.text = formatSize(s.rx_bytes);
        this._sUp.text = formatSize(s.tx_bytes);
        this._sPeak.text = `${formatRate(s.peak_rx_bps)} / ${formatRate(s.peak_tx_bps)}`;
        this._sAvg.text = `${formatRate(s.avg_rx_bps)} / ${formatRate(s.avg_tx_bps)}`;
        this._sCover.text = `${Math.min(100, Math.round(100 * s.covered_secs / Math.max(1, spanSecs)))}%`;
    }

    _renderDaily(list) {
        const key = JSON.stringify(list);
        if (key === this._dailyKey)
            return;
        this._dailyKey = key;
        for (const b of this._dailyBars ?? [])
            b.destroy();
        this._dailyBars = [];
        this._dailyBox.destroy_all_children();
        if (!list || list.length === 0) {
            this._dailyBox.add_child(label('No usage recorded yet', 'resmon-empty'));
            return;
        }
        const nowTs = Math.floor(Date.now() / 1000);
        const max = Math.max(1, ...list.map(d => d.rx_bytes + d.tx_bytes));
        for (const d of [...list].reverse()) {
            const wrap = box(true, 'resmon-bar-row');
            const row = box(false);
            row.add_child(label(formatDayLabel(d.day, nowTs), 'resmon-key', {x_expand: true}));
            row.add_child(label(`↓ ${formatSize(d.rx_bytes)}   ↑ ${formatSize(d.tx_bytes)}`, 'resmon-value', {x_align: Clutter.ActorAlign.END}));
            wrap.add_child(row);
            const bar = new SegBar();
            this._dailyBars.push(bar);
            wrap.add_child(bar.actor);
            // attach to the stage first: styling a widget that is not on it logs theme_node warnings
            this._dailyBox.add_child(wrap);
            bar.set([{frac: d.rx_bytes / max, cls: 'down'}, {frac: d.tx_bytes / max, cls: 'up'}]);
        }
    }

    // ================= settings =================

    async _loadSettingsTab() {
        const list = await this._client?.interfaces();
        if (list)
            this._renderInterfaces(list);
    }

    _renderInterfaces(list) {
        const cur = this._settings?.interface ?? 'auto';
        this._ifaceBox.destroy_all_children();
        const add = (name, text) => {
            const row = box(false, 'resmon-hgap');
            row.add_child(label(text, '', {x_expand: true}));
            row.add_child(label(cur === name ? '✓' : ''));
            const b = new St.Button({style_class: 'resmon-option', can_focus: true, x_expand: true, child: row});
            if (cur === name)
                b.add_style_class_name('active');
            b.connect('clicked', () => this._client?.setSetting('interface', name));
            this._ifaceBox.add_child(b);
        };
        const active = this._snap?.network?.iface;
        add('auto', `Automatic${active ? ` (${active})` : ''}`);
        for (const i of list)
            add(i.name, `${i.name} · ${i.kind}${i.state === 'up' ? '' : ` · ${i.state}`}`);
    }

    destroy() {
        this._stopHistTimer();
        if (this._openId) {
            this.menu.disconnect(this._openId);
            this._openId = 0;
        }
        this._client?.stop();
        this._client = null;
        this._netName?.stop();
        this._netName = null;
        for (const b of [...this._bars, ...(this._dailyBars ?? [])])
            b.destroy();
        this._bars = [];
        this._dailyBars = [];
        for (const [btn, id] of this._hNavIds ?? [])
            btn.disconnect(id);
        this._hNavIds = null;
        for (const k of ['_hPrev', '_hNext', '_hNow', '_panelBox']) {
            this[k]?.destroy();
            this[k] = null;
        }
        super.destroy();
    }
});

export default class ResmonExtension extends Extension {
    enable() {
        this._indicator = new Indicator(this);
        Main.panel.addToStatusArea(this.uuid, this._indicator, 0, 'right');
    }

    disable() {
        this._indicator?.destroy();
        this._indicator = null;
    }
}
