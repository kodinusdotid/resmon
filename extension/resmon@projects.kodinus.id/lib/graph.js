// Traffic history graph: St.DrawingArea + Cairo. Download and upload are drawn
// as separate series (blue filled area / orange line) with a shared, "nice" scale.

import GObject from 'gi://GObject';
import St from 'gi://St';

import {formatRate, niceMax, pushPoint} from './format.js';

export const DOWN_RGB = [0.47, 0.68, 0.93];
export const UP_RGB = [1.0, 0.64, 0.28];
const MAX_POINTS = 150;

export const TrafficGraph = GObject.registerClass(
class TrafficGraph extends St.DrawingArea {
    _init() {
        super._init({style_class: 'resmon-graph', x_expand: true, height: 96});
        this._points = []; // {t, rx, tx, n}
        this._window = 300;
        this._span = null; // [start, end] for a fixed (historic) view; null = live sliding window
        this._scaleLabel = null;
        this._repaintId = this.connect('repaint', () => this._draw());
        this._destroyId = this.connect('destroy', () => {
            this._points = [];
            this._scaleLabel = null;
        });
    }

    /** Called with the callback that receives the current axis maximum text. */
    set onScale(cb) {
        this._scaleLabel = cb;
    }

    get windowSecs() {
        return this._window;
    }

    setWindow(secs) {
        this._window = secs;
        this._span = null;
    }

    /** Show a fixed absolute time span instead of a sliding live window. */
    setSpan(start, end) {
        this._span = [start, end];
        this._window = end - start;
    }

    get hasData() {
        return this._points.length > 0;
    }

    /** Replace contents with server-side history ([{t, rx_bps, tx_bps}]). */
    setHistory(list) {
        this._points = (list ?? []).map(p => ({t: p.t, rx: p.rx_bps, tx: p.tx_bps, n: 1}));
        this.queue_repaint();
    }

    clear() {
        this._points = [];
        this.queue_repaint();
    }

    /** Append one live sample; samples closer than one slot are averaged. */
    push(t, rx, tx) {
        const slot = Math.max(1, this._window / MAX_POINTS);
        pushPoint(this._points, {t, rx, tx}, slot, MAX_POINTS * 2);
        const cutoff = t - this._window - slot;
        while (this._points.length && this._points[0].t < cutoff)
            this._points.shift();
    }

    _draw() {
        const cr = this.get_context();
        try {
            const [w, h] = this.get_surface_size();
            const fg = this.get_theme_node().get_foreground_color();
            const now = this._span ? this._span[1] : Date.now() / 1000;
            const start = this._span ? this._span[0] : now - this._window;
            const pts = this._points.filter(p => p.t >= start - this._window / MAX_POINTS && p.t <= now);

            let peak = 0;
            for (const p of pts)
                peak = Math.max(peak, p.rx, p.tx);
            const max = niceMax(peak * 1.05);
            this._scaleLabel?.(formatRate(max));

            const padT = 2, padB = 2;
            const gh = h - padT - padB;
            const x = t => Math.max(0, Math.min(w, (t - start) / this._window * w));
            const y = v => padT + gh * (1 - Math.min(v, max) / max);

            // grid: 0 %, 50 %, 100 %
            cr.setLineWidth(1);
            cr.setSourceRGBA(fg.red / 255, fg.green / 255, fg.blue / 255, 0.14);
            for (const f of [0, 0.5, 1]) {
                const gy = Math.round(padT + gh * f) + 0.5;
                cr.moveTo(0, gy);
                cr.lineTo(w, gy);
                cr.stroke();
            }

            if (pts.length >= 1) {
                this._series(cr, pts, p => p.rx, x, y, gh + padT, DOWN_RGB, true);
                this._series(cr, pts, p => p.tx, x, y, gh + padT, UP_RGB, false);
            }
        } finally {
            cr.$dispose();
        }
    }

    _path(cr, pts, val, x, y) {
        // smooth curve through midpoints
        cr.moveTo(x(pts[0].t), y(val(pts[0])));
        for (let i = 1; i < pts.length; i++) {
            const x0 = x(pts[i - 1].t), y0 = y(val(pts[i - 1]));
            const x1 = x(pts[i].t), y1 = y(val(pts[i]));
            const mx = (x0 + x1) / 2;
            cr.curveTo(mx, y0, mx, y1, x1, y1);
        }
    }

    _series(cr, pts, val, x, y, baseY, rgb, fill) {
        if (fill) {
            this._path(cr, pts, val, x, y);
            cr.lineTo(x(pts[pts.length - 1].t), baseY);
            cr.lineTo(x(pts[0].t), baseY);
            cr.closePath();
            cr.setSourceRGBA(rgb[0], rgb[1], rgb[2], 0.25);
            cr.fill();
        }
        this._path(cr, pts, val, x, y);
        cr.setLineWidth(1.6);
        cr.setLineJoin(1); // round
        cr.setSourceRGBA(rgb[0], rgb[1], rgb[2], 1);
        cr.stroke();
    }
});
