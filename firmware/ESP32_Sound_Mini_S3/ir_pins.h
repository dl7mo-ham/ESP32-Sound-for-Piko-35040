#ifndef IR_PINS_H
#define IR_PINS_H

/*
 * ir_pins.h  -  Soundmodul Mini (projektlokal, NICHT RC_Common)
 *
 * Welche Pins fuer den IR-Empfaenger waehlbar sind:
 *   - fest freie Board-Pins (S3-Zero: IO9-IO13)
 *   - RX/TX jedes Ports, dessen Rolle "IR" ist (APP_UROLE_IR)
 *
 * "Aus" gibt bewusst KEINE Pins frei: Wer einen Port fuer IR nutzen will,
 * stellt dort die Rolle "IR" ein. Dadurch ist die Freigabe sichtbar und
 * kollidiert nicht mit Reed (INPUT_PULLUP + Flankenerkennung) oder einer
 * UART-Rolle (CRSF/S.Port/GPS/Raw).
 *
 * Der IR-Empfaenger belegt genau eine Datenleitung; die Rolle gibt nur die
 * beiden Port-Pins zur Auswahl frei.
 *
 * Ohne Arduino-Abhaengigkeit, laeuft auch in den Host-Tests (tests/).
 */

#include <stdint.h>
#include "pins.h"        // Board-Pins (S3/C3)
#include "reed_roles.h"  // APP_UROLE_IR

// Werkseinstellung und Rueckfall, wenn der gespeicherte Pin nicht mehr
// freigegeben ist (z. B. Port-Rolle geaendert).
static constexpr uint8_t IR_PIN_DEFAULT = 11;

// Aktuell gespeicherte Rollen der drei Ports (App-Werte, inkl. 100/101).
struct IrPortRoles {
    uint8_t a;
    uint8_t b;
    uint8_t c;
};

// true, wenn pin jetzt als IR-Eingang erlaubt ist.
bool irPinAllowed(uint8_t pin, const IrPortRoles& roles);

// Erlaubte Pins in out[] schreiben (feste Pins zuerst, dann Port A/B/C
// RX/TX fuer Rollen mit "IR"). Rueckgabe = Anzahl; max begrenzt das Feld.
uint8_t irPinOptions(const IrPortRoles& roles, uint8_t* out, uint8_t max);

// "Port B RX" usw. fuer ein Port-Pin, nullptr fuer einen festen Pin.
const char* irPinPortName(uint8_t pin, const IrPortRoles& roles);

#endif // IR_PINS_H
