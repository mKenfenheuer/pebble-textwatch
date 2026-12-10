// Runs the built pebble-js-app.js with a mocked Pebble object, fires
// "showConfiguration" and prints the settings page URL the phone would open.
// Usage: node tools/test/clay_url.js <pbw-unpacked pebble-js-app.js> <platform> [clay-settings JSON]
const fs = require('fs');
const vm = require('vm');
const [file, platform = 'gabbro', stored] = process.argv.slice(2);
const store = {};
if (stored) store['clay-settings'] = stored;
const listeners = {};
let url = null;
const Pebble = {
  addEventListener: (ev, fn) => { (listeners[ev] = listeners[ev] || []).push(fn); },
  removeEventListener() {},
  openURL: u => { url = u; },
  sendAppMessage() {},
  getActiveWatchInfo: () => ({ platform, model: 'test', language: 'en_US', firmware: { major: 4, minor: 4, patch: 0, suffix: '' } }),
  getAccountToken: () => '', getWatchToken: () => '',
};
const localStorage = { getItem: k => (k in store ? store[k] : null), setItem: (k, v) => { store[k] = String(v); }, removeItem: k => { delete store[k]; } };
const ctx = { Pebble, localStorage, console, setTimeout, clearTimeout, navigator: { userAgent: 'node' } };
ctx.window = ctx; ctx.self = ctx;
vm.createContext(ctx);
vm.runInContext(fs.readFileSync(file, 'utf8'), ctx);
(listeners.ready || []).forEach(fn => fn({}));
(listeners.showConfiguration || []).forEach(fn => fn({}));
if (!url) { console.error('no URL opened'); process.exit(1); }
process.stdout.write(url);
