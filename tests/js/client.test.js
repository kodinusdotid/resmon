// Integration test of lib/client.js against a real resmond.
// Run via scripts/test-extension.sh (it exports RESMOND and RESMON_DB).
import Gio from 'gi://Gio';
import GLib from 'gi://GLib';
import {Client} from '../../extension/resmon@projects.kodinus.id/lib/client.js';

Gio._promisify(Gio.Subprocess.prototype, 'wait_async', 'wait_finish');
const RESMOND = GLib.getenv('RESMOND');
let proc = null;
let failed = 0;
const check = (cond, msg) => {
    if (!cond) {
        failed++;
        printerr(`FAIL ${msg}`);
    } else {
        print(`ok   ${msg}`);
    }
};
const sleep = ms => new Promise(r => GLib.timeout_add(GLib.PRIORITY_DEFAULT, ms, () => (r(), GLib.SOURCE_REMOVE)));
async function waitFor(fn, ms, what) {
    const end = GLib.get_monotonic_time() + ms * 1000;
    while (GLib.get_monotonic_time() < end) {
        if (fn())
            return true;
        await sleep(50);
    }
    printerr(`timeout waiting for ${what}`);
    return false;
}
const spawn = () => Gio.Subprocess.new([RESMOND], Gio.SubprocessFlags.STDERR_SILENCE);

const loop = new GLib.MainLoop(null, false);

(async () => {
    const state = {connected: false, snaps: 0, last: null, settings: null, connects: 0};
    const client = new Client({
        onConnected: ok => { state.connected = ok; if (ok) state.connects++; },
        onSnapshot: s => { state.snaps++; state.last = s; },
        onSettings: s => { state.settings = s; },
    });

    // 1. start our own daemon first and wait until it owns the name, so that D-Bus activation
    //    (if the real service is installed) can never start the user's installed daemon instead.
    proc = spawn();
    const owned = () => {
        try {
            Gio.DBus.session.call_sync('org.freedesktop.DBus', '/org/freedesktop/DBus', 'org.freedesktop.DBus',
                'GetNameOwner', new GLib.Variant('(s)', ['org.resmon.Monitor']), null, Gio.DBusCallFlags.NONE, 1000, null);
            return true;
        } catch (_e) {
            return false;
        }
    };
    check(await waitFor(owned, 8000, 'daemon name'), 'test daemon owns the bus name');
    client.start();
    check(await waitFor(() => state.connected, 8000, 'connect'), 'connects once the daemon owns the name');
    check(await waitFor(() => state.snaps >= 2, 8000, 'signals'), 'receives Updated signals');
    check(state.last.network && state.last.resources && state.last.system, 'snapshot has network/resources/system');
    check(state.settings?.refresh_ms === 1000, 'settings delivered on connect');

    // 2. method calls
    const ifs = await client.interfaces();
    check(Array.isArray(ifs), 'GetInterfaces returns an array');
    const hist = await client.history(300, 100);
    check(Array.isArray(hist), 'GetNetworkHistory returns an array');
    const now = Math.floor(Date.now() / 1000);
    check(Array.isArray(await client.historyRange(now - 3600, now, 60)), 'GetNetworkHistoryRange returns an array');
    const sum = await client.summary(now - 3600, now + 1);
    check(sum && typeof sum.rx_bytes === 'number' && typeof sum.peak_rx_bps === 'number', 'GetTrafficSummary returns totals and peaks');
    check(Array.isArray(await client.daily(14)), 'GetDailyUsage returns an array');
    check(await client.setSetting('refresh_ms', 500), 'SetSetting accepts a valid value');
    check(await waitFor(() => state.settings?.refresh_ms === 500, 3000, 'SettingsChanged'), 'SettingsChanged signal arrives');
    check(!(await client.setSetting('refresh_ms', 5)), 'SetSetting rejects an invalid value');

    // 3. backend dies: the client reports it and picks the daemon up again once it is back.
    //    (backend.js falls back to the built-in sampler meanwhile; it never restarts the daemon.)
    const before = state.connects;
    proc.force_exit();
    await proc.wait_async(null).catch(() => {});
    check(await waitFor(() => !state.connected, 5000, 'offline'), 'detects backend loss');
    check((await client.call('GetSnapshot')) === null, 'calls fail soft while offline');
    proc = spawn();
    check(await waitFor(() => state.connected && state.connects > before, 15000, 'reconnect'), 'reconnects after backend restart');
    check(await waitFor(() => state.settings?.refresh_ms === 500, 3000, 'settings'), 'persisted setting survived restart');

    // 4. clean shutdown
    client.stop();
    check(!client.connected, 'stop() disconnects');
    proc.force_exit();
    await proc.wait_async(null).catch(() => {});
})().catch(e => {
    failed++;
    printerr(`exception: ${e.message}\n${e.stack}`);
}).finally(() => {
    proc?.force_exit();
    loop.quit();
});

loop.run();
print(failed ? `${failed} FAILED` : 'client.js: all tests passed');
imports.system.exit(failed ? 1 : 0);
