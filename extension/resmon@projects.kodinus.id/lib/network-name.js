// Name of the network an interface is connected to: the SSID for Wi-Fi, the
// connection profile name otherwise. Read from the shell's NetworkManager
// client; every lookup is a cached getter, so it is cheap to call per sample.

import Gio from 'gi://Gio';

export class NetworkName {
    constructor() {
        this._nm = null;
        this._client = null;
        this._cancellable = null;
    }

    async start() {
        if (this._cancellable)
            return;
        this._cancellable = new Gio.Cancellable();
        const cancellable = this._cancellable;
        try {
            const {default: NM} = await import('gi://NM');
            Gio._promisify(NM.Client, 'new_async', 'new_finish');
            const client = await NM.Client.new_async(cancellable);
            if (cancellable.is_cancelled())
                return;
            this._nm = NM;
            this._client = client;
        } catch (e) {
            if (!cancellable.is_cancelled())
                console.warn(`resmon: NetworkManager is unavailable: ${e.message}`);
        }
    }

    stop() {
        this._cancellable?.cancel();
        this._cancellable = null;
        this._client = null;
        this._nm = null;
    }

    /** @returns {string|null} */
    get(iface) {
        if (!this._client || !iface)
            return null;
        try {
            const dev = this._client.get_device_by_iface(iface);
            if (!dev)
                return null;
            if (dev.get_device_type() === this._nm.DeviceType.WIFI) {
                const ssid = dev.get_active_access_point()?.get_ssid();
                if (ssid)
                    return this._nm.utils_ssid_to_utf8(ssid.get_data());
            }
            return dev.get_active_connection()?.get_id() ?? null;
        } catch (_e) {
            return null;
        }
    }
}
