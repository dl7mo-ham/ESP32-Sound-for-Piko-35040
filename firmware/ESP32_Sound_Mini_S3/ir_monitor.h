#ifndef IR_MONITOR_H
#define IR_MONITOR_H

#include <Arduino.h>
#include "pins.h"     // BOARD_C3_PRO_MINI
#include "ir_pins.h"  // IR_PIN_DEFAULT

/*
 * ir_monitor.h - projektlokal (nicht upstream)
 *
 * Liest einen IR-Empfaenger (z. B. TSOP38238) an einem konfigurierbaren Pin
 * aus. Werkseinstellung ist IO11; waehlbar sind die fest freien Pins und die
 * Pins von Ports mit Rolle "IR" (siehe ir_pins.h). NEC/NEC2-Frames werden auf
 * gelernte Aktionen geprueft (ir_control.*); alle anderen Frames weiterhin
 * ueber Serial ausgegeben, damit sich ein Sender identifizieren laesst.
 *
 * Der Pin liegt bewusst HIER und nicht in pins.h: pins.h ist upstream-
 * identisch und soll fuer den patchfreien Upstream-Sync unberuehrt bleiben.
 * Auf dem ESP32-C3 ist der Flash fast voll, daher ist das Modul dort nur ein
 * Stub (Rolle "IR" wird dort gar nicht angeboten).
 */

void irMonitorBegin();
void irMonitorLoop();

// Wechselt den Empfaenger-Pin zur Laufzeit (nur wenn der neue Pin mit den
// aktuell laufenden Port-Rollen kollisionsfrei ist - die Pruefung macht
// ir_control.cpp, siehe irPinSelect()).
void irMonitorSetPin(uint8_t pin);

// Tatsaechlich aktiver Pin; 0xFF = keine IR-Hardware (C3) / noch nicht gestartet.
uint8_t irMonitorActivePin();

#endif // IR_MONITOR_H
