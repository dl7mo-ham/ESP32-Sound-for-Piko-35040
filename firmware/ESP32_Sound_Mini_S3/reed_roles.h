#ifndef REED_ROLES_H
#define REED_ROLES_H

/*
 * reed_roles.h  -  Soundmodul Mini (projektlokal, NICHT RC_Common)
 *
 * RC_Common 1.4.0 behandelt Rollenwerte als dichten Index 0..UROLE_COUNT-1.
 * Die Projektrollen werden deshalb hier als App-Werte gefuehrt: weit
 * ausserhalb des Upstream-Bereichs, kollidieren nicht mit spaeteren
 * Upstream-Rollen 5..99.
 *   Reed (100): RC_Common sieht UROLE_OFF; die Pull-ups setzt reedBegin().
 *   IR   (101): RC_Common sieht UROLE_OFF; der Port gibt nur seine beiden
 *               Pins fuer das IR-Pin-Dropdown frei (ir_pins.h). Der
 *               IR-Empfaenger selbst belegt genau einen Pin.
 *
 * Gespeicherte Werte (NVS/Web/Lua): 0..4 wie RC_Common, 100 = Reed, 101 = IR.
 * Der alte Wert 5 aus v0.14 (dort UROLE_REED in RC_Common 1.5.0) wird beim
 * Laden und an allen UI-Grenzen auf 100 umgerechnet.
 *
 * Ohne Arduino-Abhaengigkeit, laeuft auch in den Host-Tests (tests/).
 */

#include <stdint.h>
#include "src/RC_Common/uart_roles.h"

static constexpr uint8_t APP_UROLE_REED        = 100;
static constexpr uint8_t APP_UROLE_REED_LEGACY = 5;    // nur Migration v0.14
static constexpr uint8_t APP_UROLE_REED_INDEX  = 5;    // Eintrag im Dropdown
static constexpr uint8_t APP_UROLE_IR          = 101;
static constexpr uint8_t APP_UROLE_IR_INDEX    = 6;    // Eintrag im Dropdown

// Name/Optionen inklusive Reed und IR
// ("Aus;CRSF;S.Port;GPS;Raw;Reed;IR", auf dem C3 ohne IR).
const char* appRoleName(uint8_t role);
const char* appRoleOptions();
const char* appRoleValues();  // "0;1;2;3;4;100;101" passend zu appRoleOptions()
// 0..4 bleibt upstream-identisch, 5 (Legacy) und 100 -> Reed, 101 -> IR,
// alles andere -> Aus. Auf dem C3 gibt es kein IR (-> Aus).
uint8_t     appRoleClamp(int raw);
// Reed/IR brauchen keine UART-Baudrate (0); sonst Delegation an RC_Common.
uint32_t    appRoleDefaultBaud(uint8_t role);
// App-Wert -> Index in appRoleOptions() (Reed -> 5, IR -> 6), fuer Lua/Web.
uint8_t     appRoleUiIndex(uint8_t role);
// Umkehrung fuer die UI-Grenze: Index -> App-Wert. Wichtig, weil die
// Indizes 5/6 nicht als Rohwerte durch appRoleClamp() passen.
uint8_t     appRoleFromUiIndex(uint8_t index);

#endif // REED_ROLES_H
