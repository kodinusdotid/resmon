// Run: gjs -m tests/js/format.test.js
import {formatRate, formatSize, formatUptime, formatPercent, niceMax, pushPoint, formatWindow, formatDayLabel, localDayKey, formatSpan, formatRange}
    from '../../extension/resmon@projects.kodinus.id/lib/format.js';

let failed = 0;
function eq(a, b, msg) {
    if (JSON.stringify(a) !== JSON.stringify(b)) {
        failed++;
        printerr(`FAIL ${msg}: got ${JSON.stringify(a)}, want ${JSON.stringify(b)}`);
    }
}

eq(formatRate(0), '0 B/s', 'zero');
eq(formatRate(1023), '1023 B/s', 'b');
eq(formatRate(1024), '1.00 KB/s', 'kb');
eq(formatRate(12.4 * 1024 * 1024), '12.40 MB/s', 'mb');
eq(formatRate(3 * 1024 ** 3), '3.00 GB/s', 'gb');
eq(formatRate(NaN), '0 B/s', 'nan');
eq(formatRate(-1), '0 B/s', 'neg');
eq(formatRate(undefined), '0 B/s', 'undef');
eq(formatSize(1536), '1.50 KB', 'size');
eq(formatSize(2 ** 40), '1.00 TB', 'tb');
eq(formatUptime(59), '0m 59s', 'up s');
eq(formatUptime(3 * 86400 + 4 * 3600 + 120), '3d 4h 2m', 'up d');
eq(formatUptime(NaN), '—', 'up nan');
eq(formatPercent(12.34), '12.3%', 'pct');
eq(formatPercent(100), '100%', 'pct100');
eq(formatPercent(undefined), '—', 'pct undef');
eq(formatWindow(300), '5 min', 'w5');
eq(formatWindow(3600), '1 h', 'w1h');
eq(niceMax(0), 1024, 'min axis');
eq(niceMax(1500), 2048, 'nice 1.46KB -> 2KB');
eq(niceMax(3 * 1024 * 1024), 5 * 1024 * 1024, 'nice 3MB -> 5MB');
eq(niceMax(12 * 1024 * 1024), 20 * 1024 * 1024, 'nice 12MB -> 20MB');

const pts = [];
pushPoint(pts, {t: 100, rx: 10, tx: 0}, 5, 3);
pushPoint(pts, {t: 102, rx: 30, tx: 0}, 5, 3);
eq(pts.length, 1, 'merge within slot');
eq(pts[0].rx, 20, 'average');
for (let i = 1; i <= 5; i++)
    pushPoint(pts, {t: 100 + i * 10, rx: i, tx: 0}, 5, 3);
eq(pts.length, 3, 'bounded');

eq(formatDayLabel('2026-12-17', Date.UTC(2026, 11, 17, 12) / 1000), 'Today', 'today');
eq(formatDayLabel('2026-12-16', Date.UTC(2026, 11, 17, 12) / 1000), 'Yesterday', 'yesterday');
eq(formatDayLabel('2026-12-10', Date.UTC(2026, 11, 17, 12) / 1000), 'Thu 10 Dec', 'weekday');
eq(localDayKey(new Date(2026, 11, 5, 23, 59).getTime() / 1000), '2026-12-05', 'local day key');
const t0 = new Date(2026, 11, 17, 20, 0).getTime() / 1000;
eq(formatSpan(t0, t0 + 3600), '17 Dec 20:00 – 21:00', 'span same day');
eq(formatSpan(t0 - 86400, t0), '16 Dec 20:00 – 17 Dec 20:00', 'span across days');
eq(formatSpan(t0 - 7 * 86400, t0), '10 Dec – 17 Dec', 'span week');
eq(formatRange(3600), '1 h', 'range h');
eq(formatRange(604800), '7 d', 'range d');

if (failed) {
    printerr(`${failed} failed`);
    imports.system.exit(1);
}
print('format.js: all tests passed');
