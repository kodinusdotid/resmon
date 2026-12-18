// Pure helpers: no GNOME Shell imports, so they can be unit-tested with plain gjs.

const RATE_UNITS = ['B/s', 'KB/s', 'MB/s', 'GB/s'];
const SIZE_UNITS = ['B', 'KB', 'MB', 'GB', 'TB'];

function scale(v, maxIdx) {
    let i = 0;
    while (v >= 1024 && i < maxIdx) {
        v /= 1024;
        i++;
    }
    return [v, i];
}

function sane(v) {
    return Number.isFinite(v) && v > 0 ? v : 0;
}

/** 12.40 MB/s (bytes/s have no decimals, everything else two). */
export function formatRate(bytesPerSec) {
    const [v, i] = scale(sane(bytesPerSec), RATE_UNITS.length - 1);
    return i === 0 ? `${v.toFixed(0)} ${RATE_UNITS[0]}` : `${v.toFixed(2)} ${RATE_UNITS[i]}`;
}

export function formatSize(bytes) {
    const [v, i] = scale(sane(bytes), SIZE_UNITS.length - 1);
    return i === 0 ? `${v.toFixed(0)} B` : `${v.toFixed(2)} ${SIZE_UNITS[i]}`;
}

export function formatPercent(p) {
    return Number.isFinite(p) ? `${p.toFixed(p >= 99.95 || p === 0 ? 0 : 1)}%` : '—';
}

export function formatUptime(secs) {
    if (!Number.isFinite(secs) || secs < 0)
        return '—';
    const s = Math.floor(secs);
    const d = Math.floor(s / 86400);
    const h = Math.floor((s % 86400) / 3600);
    const m = Math.floor((s % 3600) / 60);
    if (d > 0)
        return `${d}d ${h}h ${m}m`;
    if (h > 0)
        return `${h}h ${m}m`;
    return `${m}m ${s % 60}s`;
}

export function formatWindow(secs) {
    if (secs < 3600)
        return `${Math.round(secs / 60)} min`;
    if (secs < 86400)
        return `${Math.round(secs / 3600)} h`;
    return `${Math.round(secs / 86400)} d`;
}

/** Round a rate up to a "nice" axis maximum (1, 2, 5 x 10^n within the 1024-based unit). */
export function niceMax(v) {
    v = sane(v);
    if (v < 1024)
        return 1024; // never scale below 1 KB/s: avoids a jumpy empty graph
    const [m, i] = scale(v, 3);
    const mag = Math.pow(10, Math.floor(Math.log10(m)));
    const n = m / mag;
    const nice = n <= 1 ? 1 : n <= 2 ? 2 : n <= 5 ? 5 : 10;
    return nice * mag * Math.pow(1024, i);
}

/** Time-weighted merge used to keep the live tail of the graph bounded. */
export function pushPoint(points, p, slot, maxLen) {
    const last = points[points.length - 1];
    if (last && p.t - last.t < slot && last.n !== undefined) {
        const n = last.n;
        last.rx = (last.rx * n + p.rx) / (n + 1);
        last.tx = (last.tx * n + p.tx) / (n + 1);
        last.n = n + 1;
    } else {
        points.push({t: p.t, rx: p.rx, tx: p.tx, n: 1});
    }
    while (points.length > maxLen)
        points.shift();
}

const MONTHS = ['Jan', 'Feb', 'Mar', 'Apr', 'May', 'Jun', 'Jul', 'Aug', 'Sep', 'Oct', 'Nov', 'Dec'];
const WEEKDAYS = ['Sun', 'Mon', 'Tue', 'Wed', 'Thu', 'Fri', 'Sat'];
const pad = n => String(n).padStart(2, '0');

export function formatClock(ts) {
    const d = new Date(ts * 1000);
    return `${pad(d.getHours())}:${pad(d.getMinutes())}`;
}

export function formatDate(ts) {
    const d = new Date(ts * 1000);
    return `${d.getDate()} ${MONTHS[d.getMonth()]}`;
}

/** "17 Dec 20:00 – 21:00", "16 Dec 21:00 – 17 Dec 21:00", or "10 Dec – 17 Dec" for multi-day spans. */
export function formatSpan(start, end) {
    if (end - start > 2 * 86400)
        return `${formatDate(start)} – ${formatDate(end)}`;
    const sameDay = formatDate(start) === formatDate(end);
    return sameDay
        ? `${formatDate(start)} ${formatClock(start)} – ${formatClock(end)}`
        : `${formatDate(start)} ${formatClock(start)} – ${formatDate(end)} ${formatClock(end)}`;
}

/** 'YYYY-MM-DD' (local) for a unix timestamp. */
export function localDayKey(ts) {
    const d = new Date(ts * 1000);
    return `${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())}`;
}

/** "Today", "Yesterday" or "Wed 17 Dec" for a 'YYYY-MM-DD' key. */
export function formatDayLabel(key, nowTs) {
    if (key === localDayKey(nowTs))
        return 'Today';
    if (key === localDayKey(nowTs - 86400))
        return 'Yesterday';
    const [y, m, d] = key.split('-').map(Number);
    const wd = WEEKDAYS[new Date(Date.UTC(y, m - 1, d)).getUTCDay()];
    return `${wd} ${d} ${MONTHS[m - 1]}`;
}

export function formatRange(secs) {
    return secs >= 86400 ? `${Math.round(secs / 86400)} d` : `${Math.round(secs / 3600)} h`;
}
