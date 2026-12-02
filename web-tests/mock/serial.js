// Fake Web Serial API for tools/serial-config.html. Used with page.addInitScript(installSerial, opts).
// opts.info is the full "info" reply, opts.reboots maps command -> reboots (both come from the firmware via node).
// Exposes window.__serial for tests: sent, fail, noReply, info, emit(text), end(), unplug().
module.exports = function installSerial(opts) {
  const enc = new TextEncoder(), dec = new TextDecoder();
  const st = window.__serial = {
    sent: [],                 // every command the page wrote
    fail: {},                 // cmd -> error message
    noReply: false,
    requestError: opts.requestError || null,
    openError: opts.openError || null,
    signals: null,
    portsOpened: 0,
    listeners: [],
    port: null,
    controller: null,
    ended: false,
    info: opts.info,
    emit(text) { try { st.controller.enqueue(enc.encode(text)); } catch (e) {} },
    end() { st.ended = true; try { st.controller.close(); } catch (e) {} },
    unplug() { st.listeners.forEach(l => l({ target: st.port })); },
  };

  const line = obj => JSON.stringify(obj) + '\n';
  function reply(cmd) {
    if (cmd.cmd === 'get') return st.emit(line(st.info));
    if (st.noReply) return;
    if (!(cmd.cmd in opts.reboots)) return st.emit(line({ type: 'error', message: 'Unknown command' }));
    if (st.fail[cmd.cmd]) return st.emit(line({ type: 'error', message: st.fail[cmd.cmd] }));
    st.emit(line({ type: 'ok', cmd: cmd.cmd, reboot: opts.reboots[cmd.cmd] }));
  }

  function makePort() {
    const readable = new ReadableStream({ start(c) { st.controller = c; } });
    const writable = new WritableStream({
      write(chunk) {
        dec.decode(chunk).split('\n').filter(Boolean).forEach(text => {
          const cmd = JSON.parse(text);
          st.sent.push(cmd);
          setTimeout(() => reply(cmd), 0);
        });
      },
    });
    const port = {
      get readable() { return st.ended ? null : readable; },
      writable,
      async open() { if (st.openError) throw new Error(st.openError); st.portsOpened++; },
      async close() {},
      async setSignals(s) { st.signals = s; },
    };
    st.ended = false;
    st.port = port;
    return port;
  }

  const serial = {
    async requestPort() { if (st.requestError) throw new Error(st.requestError); return makePort(); },
    addEventListener(type, fn) { if (type === 'disconnect') st.listeners.push(fn); },
  };
  Object.defineProperty(navigator, 'serial', { value: serial, configurable: true });
};
