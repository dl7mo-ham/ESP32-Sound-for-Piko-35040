// Projektlokale Erweiterung der Sound-Mini-Simulation: Reed-Trigger und IR.
//
// mock_sound.js bleibt upstream-nah und bindet diese Datei nur ueber wenige
// Haken ein. Die Startwerte entsprechen reedConfigAppendJson() /
// irConfigAppendJson() in config_reed.cpp und ir_control.cpp; build.py kann
// diese String&-Helfer nicht trocken ausfuehren.
PST.soundFork = function (o) {
  var C = o.C, K = o.K;
  var boot = { a: C.settings.porta_role, b: o.boot.portb, c: o.boot.portc };
  var REED_ACTIONS = 'Keine;Sound 1;Sound 2;Sound 3;Sound 4;Motor Ein/Aus;Flamme Ein/Aus;Drehzahl +;Drehzahl -';
  var REED_LABELS = { a: 'Port A', b: 'Port B', c: 'Port C' };
  var REED_PINS = { a: [K.PIN_CRSF_RX, K.PIN_CRSF_TX], b: [K.PIN_PORTB_RX, K.PIN_PORTB_TX], c: [K.PIN_PORTC_RX, K.PIN_PORTC_TX] };
  var IR_FIXED = [9, 10, 11, 12, 13];
  var irActive = 11;
  var irLearn = { active: false, action: 0, started: 0, until: 0, resultAction: 0, resultProtocol: 0, resultAddress: 0, resultCommand: 0 };
  var irLast = { protocol: 0, address: 0, command: 0, action: 0, ms: 0 };

  function pinNo(p) { return p == null || p === 255 ? 255 : +p; }
  function isReed(r) { return r === 100 || r === 5; }      // 5 = Migration v0.14
  function isIr(r) { return r === 101; }
  function portThere(k) { return k !== 'c' || !!K.HAS_PORT_C; }
  function storedRoles() { return { a: C.settings.porta_role, b: C.settings.portb_role, c: C.settings.portc_role }; }
  function bootRoles() { return { a: boot.a, b: boot.b, c: boot.c }; }

  function refreshReed() {
    var r = C.reed || {}, rn = storedRoles(), br = bootRoles();
    r.debounce_ms = r.debounce_ms == null ? 50 : +r.debounce_ms;
    r.debounce_min = 5; r.debounce_max = 500;
    r.speed_step = r.speed_step == null ? 20 : +r.speed_step;
    r.speed_step_min = 5; r.speed_step_max = 50;
    r.action_options = REED_ACTIONS;
    r.actions = r.actions || {};
    ['a', 'b', 'c'].forEach(function (k) {
      ['rx', 'tx'].forEach(function (p) { if (r.actions[k + '_' + p] == null) r.actions[k + '_' + p] = 0; });
    });
    r.ports = ['a', 'b', 'c'].map(function (k) {
      var n = REED_PINS[k] || [];
      return { key: k, label: REED_LABELS[k], pins: { rx: pinNo(n[0]), tx: pinNo(n[1]) },
        present: portThere(k) ? 1 : 0, configured: (portThere(k) && isReed(rn[k])) ? 1 : 0,
        active: (portThere(k) && isReed(br[k])) ? 1 : 0 };
    });
    C.reed = r;
  }

  function irAllowed(pin, roles) {
    if (IR_FIXED.indexOf(pin) >= 0) return true;
    var ok = false;
    ['a', 'b', 'c'].forEach(function (k) {
      var n = REED_PINS[k] || [];
      if (isIr(roles[k]) && (pinNo(n[0]) === pin || pinNo(n[1]) === pin)) ok = true;
    });
    return ok;
  }

  function irLabel(pin, roles) {
    var t = 'IO' + pin;
    ['a', 'b', 'c'].forEach(function (k) {
      var n = REED_PINS[k] || [];
      if (isIr(roles[k])) {
        if (pinNo(n[0]) === pin) t = REED_LABELS[k] + ' RX (IO' + pin + ')';
        if (pinNo(n[1]) === pin) t = REED_LABELS[k] + ' TX (IO' + pin + ')';
      }
    });
    return t;
  }

  function refreshIr() {
    var ir = C.ir || {}, avail = !!K.HAS_PORT_C, rn = storedRoles(), opts = avail ? IR_FIXED.slice() : [];
    ['a', 'b', 'c'].forEach(function (k) {
      if (!portThere(k) || !isIr(rn[k])) return;
      var n = REED_PINS[k] || [];
      [pinNo(n[0]), pinNo(n[1])].forEach(function (p) { if (p !== 255 && opts.indexOf(p) < 0) opts.push(p); });
    });
    ir.codes = ir.codes || [];
    for (var a = 1; a <= 8; a++) {
      if (!ir.codes.filter(function (x) { return x.action === a; })[0])
        ir.codes.push({ action: a, protocol: 0, address: 0, command: 0 });
    }
    ir.codes.sort(function (x, y) { return x.action - y.action; });
    ir.available = avail ? 1 : 0;
    ir.timeout_ms = 10000;
    ir.pin = ir.pin == null ? 11 : +ir.pin;
    ir.pin_active = avail ? irActive : 255;
    ir.pin_default = 11;
    ir.pin_options = opts;
    ir.pin_labels = opts.map(function (p) { return irLabel(p, rn); });
    C.ir = ir;
  }

  function irStatus() {
    var now = Date.now();
    if (irLearn.active) {
      // Ohne echte Fernbedienung simuliert der Pruefstand nach 2 s einen
      // NEC-Tastendruck; die Firmware-Felder bleiben dieselben.
      if (now - irLearn.started >= 2000) {
        var action = irLearn.action, code = { protocol: 1, address: 255, command: (16 + action) & 255 };
        C.ir.codes.forEach(function (c) {
          if (c.action !== action && c.protocol === code.protocol && c.address === code.address && c.command === code.command) {
            c.protocol = 0; c.address = 0; c.command = 0;
          }
        });
        var own = C.ir.codes.filter(function (c) { return c.action === action; })[0];
        if (own) { own.protocol = code.protocol; own.address = code.address; own.command = code.command; }
        irLearn.active = false; irLearn.resultAction = action;
        irLearn.resultProtocol = code.protocol; irLearn.resultAddress = code.address; irLearn.resultCommand = code.command;
        irLast = { protocol: code.protocol, address: code.address, command: code.command, action: action, ms: now };
        PST.note('IR-Code gelernt (simuliert)');
      } else if (now > irLearn.until) {
        irLearn.active = false;
      }
    }
    return { active: irLearn.active, action: irLearn.action,
      remaining_ms: irLearn.active ? Math.max(0, irLearn.until - now) : 0,
      result_action: irLearn.resultAction, result_protocol: irLearn.resultProtocol,
      result_address: irLearn.resultAddress, result_command: irLearn.resultCommand,
      last_protocol: irLast.protocol, last_address: irLast.address, last_command: irLast.command,
      last_action: irLast.action, last_age_ms: irLast.ms ? (now - irLast.ms) : 0 };
  }

  function setIrPin(v) {
    if (!K.HAS_PORT_C || v < 0 || v > 255 || !irAllowed(v, storedRoles())) return;
    C.ir.pin = v;
    if (irAllowed(v, bootRoles())) irActive = v;
  }

  function refresh() { refreshReed(); refreshIr(); }

  // POST-Felder aus handleApiConfigPost(); true = hier behandelt.
  function post(k, v) {
    var f;
    if (k === 'reed_debounce_ms') { C.reed.debounce_ms = +v; return true; }
    if (k === 'reed_speed_step') { C.reed.speed_step = Math.max(5, Math.min(50, +v)); return true; }
    if ((f = /^reed_([abc])_(rx|tx)$/.exec(k))) { C.reed.actions[f[1] + '_' + f[2]] = +v; return true; }
    if (k === 'ir_pin') { setIrPin(+v); return true; }
    if ((f = /^ir_(\d+)_(protocol|address|command)$/.exec(k))) {
      var code = C.ir.codes.filter(function (x) { return x.action === +f[1]; })[0];
      if (code) code[f[2]] = +v;
      return true;
    }
    return false;
  }

  function reboot() {
    boot.a = C.settings.porta_role; boot.b = C.settings.portb_role; boot.c = C.settings.portc_role;
    if (!K.HAS_PORT_C) irActive = 255;
    else { if (!irAllowed(C.ir.pin, bootRoles())) C.ir.pin = 11; irActive = C.ir.pin; }
    refresh();
  }

  var routes = {
    '/api/led-order': function (q, b, m) {
      if (m === 'GET') return PST.json({ rgb: !o.getLed() });
      var d = PST.parseBody(b); if (d.rgb != null) o.setLed((+d.rgb) ? 0 : 1); return PST.json({ ok: true });
    },
    '/api/reed/test': function (q, b) {
      var d = PST.parseBody(b), a = +d.action;
      PST.note('Reed-Test: ' + ((C.reed.action_options || '').split(';')[a] || 'Aktion ' + a));
      return PST.json({ ok: true });
    },
    '/api/ir/learn': function (q, b) {
      var d = PST.parseBody(b), a = +d.action;
      if (a === 0) irLearn.active = false;
      else if (a >= 1 && a <= 8 && C.ir.available) {
        irLearn.active = true; irLearn.action = a; irLearn.started = Date.now();
        irLearn.until = irLearn.started + (C.ir.timeout_ms || 10000);
        irLearn.resultAction = 0; irLearn.resultProtocol = 0; irLearn.resultAddress = 0; irLearn.resultCommand = 0;
      }
      return PST.json({ ok: true });
    },
    '/api/ir/clear': function (q, b) {
      var a = +PST.parseBody(b).action;
      var code = C.ir.codes.filter(function (x) { return x.action === a; })[0];
      if (code) { code.protocol = 0; code.address = 0; code.command = 0; }
      return PST.json({ ok: true });
    },
    '/api/ir/status': function () { return PST.json(irStatus()); },
    '/reed_ui.js': function () { return PST.text('/* /reed_ui.js wird im Prüfstand inline eingebunden */'); }
  };

  refresh();
  return { refresh: refresh, post: post, reboot: reboot, routes: routes };
};
