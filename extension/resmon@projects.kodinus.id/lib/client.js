// D-Bus client for the optional resmond daemon (org.resmon.Monitor1). Reports
// when the daemon appears or vanishes; backend.js falls back to the built-in
// sampler meanwhile. Depends only on Gio/GLib so it can be tested outside the shell.

import Gio from 'gi://Gio';
import GLib from 'gi://GLib';

export const BUS_NAME = 'org.resmon.Monitor';
export const OBJECT_PATH = '/org/resmon/Monitor';
export const IFACE = 'org.resmon.Monitor1';

Gio._promisify(Gio.DBusProxy, 'new_for_bus', 'new_for_bus_finish');
Gio._promisify(Gio.DBusProxy.prototype, 'call', 'call_finish');
Gio._promisify(Gio.DBusConnection.prototype, 'call', 'call_finish');

export class Client {
    /**
     * @param {object} cb  {onConnected(bool), onSnapshot(obj), onSettings(obj)}
     */
    constructor(cb) {
        this._cb = cb;
        this._proxy = null;
        this._signalId = 0;
        this._watchId = 0;
        this._cancellable = null;
        this._connected = false;
    }

    get connected() {
        return this._connected;
    }

    start() {
        if (this._watchId)
            return;
        this._cancellable = new Gio.Cancellable();
        this._watchId = Gio.bus_watch_name(
            Gio.BusType.SESSION, BUS_NAME, Gio.BusNameWatcherFlags.AUTO_START,
            () => this._onAppeared(), () => this._onVanished());
    }

    stop() {
        if (this._watchId) {
            Gio.bus_unwatch_name(this._watchId);
            this._watchId = 0;
        }
        this._cancellable?.cancel();
        this._cancellable = null;
        this._dropProxy();
        this._connected = false;
    }

    _dropProxy() {
        if (this._proxy && this._signalId)
            this._proxy.disconnect(this._signalId);
        this._signalId = 0;
        this._proxy = null;
    }

    async _onAppeared() {
        const cancellable = this._cancellable;
        try {
            const proxy = await Gio.DBusProxy.new_for_bus(
                Gio.BusType.SESSION,
                Gio.DBusProxyFlags.DO_NOT_LOAD_PROPERTIES | Gio.DBusProxyFlags.DO_NOT_AUTO_START,
                null, BUS_NAME, OBJECT_PATH, IFACE, cancellable);
            if (cancellable?.is_cancelled())
                return;
            this._dropProxy();
            this._proxy = proxy;
            this._signalId = proxy.connect('g-signal', (_p, _sender, name, params) => {
                const [json] = params.deepUnpack();
                this._dispatch(name, json);
            });
            this._connected = true;
            this._cb.onConnected?.(true);
            const snap = await this.call('GetSnapshot');
            if (snap && snap.network)
                this._cb.onSnapshot?.(snap);
            const settings = await this.call('GetSettings');
            if (settings)
                this._cb.onSettings?.(settings);
        } catch (e) {
            if (!cancellable?.is_cancelled()) {
                console.warn(`resmon: connecting failed: ${e.message}`);
                this._onVanished();
            }
        }
    }

    _onVanished() {
        this._dropProxy();
        this._connected = false;
        this._cb.onConnected?.(false);
    }

    _dispatch(name, json) {
        let obj;
        try {
            obj = JSON.parse(json);
        } catch (e) {
            console.warn(`resmon: bad ${name} payload: ${e.message}`);
            return;
        }
        if (name === 'Updated')
            this._cb.onSnapshot?.(obj);
        else if (name === 'SettingsChanged')
            this._cb.onSettings?.(obj);
    }

    /** Call a method returning a single JSON string; resolves to the parsed value (or null on error). */
    async call(method, params = null) {
        if (!this._proxy)
            return null;
        try {
            const reply = await this._proxy.call(
                method, params, Gio.DBusCallFlags.NONE, 5000, this._cancellable);
            const [json] = reply.deepUnpack();
            return json === undefined ? null : JSON.parse(json);
        } catch (e) {
            if (!this._cancellable?.is_cancelled())
                console.warn(`resmon: ${method} failed: ${e.message}`);
            return null;
        }
    }

    async history(windowSecs, maxPoints) {
        return this.call('GetNetworkHistory', new GLib.Variant('(uu)', [windowSecs, maxPoints]));
    }

    /** Buckets for an absolute span (unix seconds) – used to browse earlier data. */
    historyRange(start, end, maxPoints) {
        return this.call('GetNetworkHistoryRange', new GLib.Variant('(xxu)', [start, end, maxPoints]));
    }

    summary(start, end) {
        return this.call('GetTrafficSummary', new GLib.Variant('(xx)', [start, end]));
    }

    /** [{day: 'YYYY-MM-DD', rx_bytes, tx_bytes}], oldest first. */
    daily(days) {
        return this.call('GetDailyUsage', new GLib.Variant('(u)', [days]));
    }

    interfaces() {
        return this.call('GetInterfaces');
    }

    /** Resolves true on success. */
    async setSetting(key, value) {
        if (!this._proxy)
            return false;
        try {
            await this._proxy.call('SetSetting', new GLib.Variant('(ss)', [key, String(value)]),
                Gio.DBusCallFlags.NONE, 5000, this._cancellable);
            return true;
        } catch (e) {
            console.warn(`resmon: SetSetting(${key}) failed: ${e.message}`);
            return false;
        }
    }
}
