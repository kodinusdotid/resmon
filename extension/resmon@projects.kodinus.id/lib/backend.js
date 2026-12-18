// Picks the data source. The built-in sampler (local-backend.js) runs by
// default. If the optional resmond daemon is on the session bus it takes over
// (long-term history in SQLite) and the built-in sampler is paused; when the
// daemon goes away the built-in sampler resumes. Same API as either source.

import {Client} from './client.js';
import {LocalBackend} from './local-backend.js';

export class Backend {
    /**
     * @param {object} cb  {onConnected(bool), onSnapshot(obj), onSettings(obj)}
     * @param {string|null} stateDir  where the built-in sampler saves its state
     */
    constructor(cb, stateDir) {
        this._cb = cb;
        this._active = null; // 'local' | 'daemon'
        this._local = new LocalBackend(this._from('local', {}), stateDir);
        this._daemon = new Client(this._from('daemon', {
            onConnected: ok => this._onDaemon(ok),
        }));
    }

    /** Callbacks that only pass through while `name` is the active source. */
    _from(name, override) {
        const pass = fn => (...args) => {
            if (this._active === name)
                this._cb[fn]?.(...args);
        };
        return {
            onConnected: override.onConnected ?? pass('onConnected'),
            onSnapshot: pass('onSnapshot'),
            onSettings: pass('onSettings'),
        };
    }

    _onDaemon(ok) {
        if (ok && this._active !== 'daemon') {
            this._active = 'daemon';
            this._local.stop();
            this._cb.onConnected?.(true);
        } else if (!ok && this._active === 'daemon') {
            this._active = 'local';
            this._local.start();
        }
    }

    get source() {
        return this._active;
    }

    get connected() {
        return this._cur()?.connected ?? false;
    }

    _cur() {
        return this._active === 'daemon' ? this._daemon : this._local;
    }

    start() {
        if (this._active)
            return;
        this._active = 'local';
        this._local.start();
        this._daemon.start();
    }

    stop() {
        this._daemon.stop();
        this._local.stop();
        this._active = null;
    }

    history(windowSecs, maxPoints) {
        return this._cur().history(windowSecs, maxPoints);
    }

    historyRange(start, end, maxPoints) {
        return this._cur().historyRange(start, end, maxPoints);
    }

    summary(start, end) {
        return this._cur().summary(start, end);
    }

    daily(days) {
        return this._cur().daily(days);
    }

    interfaces() {
        return this._cur().interfaces();
    }

    setSetting(key, value) {
        return this._cur().setSetting(key, value);
    }
}
