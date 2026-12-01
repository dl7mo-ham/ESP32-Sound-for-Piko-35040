/*
 * reed_roles.cpp  -  Soundmodul Mini
 * Siehe reed_roles.h. Rein additiv zu RC_Common, keine Upstream-Datei wird geoeffnet.
 */

#include "reed_roles.h"
#include "pins.h"   // BOARD_C3_PRO_MINI: dort gibt es kein IR (Stub)

const char* appRoleName(uint8_t role) {
    if (appRoleClamp(role) == APP_UROLE_REED) return "Reed";
#if !defined(BOARD_C3_PRO_MINI)
    if (appRoleClamp(role) == APP_UROLE_IR) return "IR";
#endif
    return uartRoleName(uartRoleClamp(role));
}

const char* appRoleOptions() {
#if defined(BOARD_C3_PRO_MINI)
    return "Aus;CRSF;S.Port;GPS;Raw;Reed";
#else
    return "Aus;CRSF;S.Port;GPS;Raw;Reed;IR";
#endif
}

const char* appRoleValues() {
#if defined(BOARD_C3_PRO_MINI)
    return "0;1;2;3;4;100";
#else
    return "0;1;2;3;4;100;101";
#endif
}

uint8_t appRoleClamp(int raw) {
    if (raw == APP_UROLE_REED || raw == APP_UROLE_REED_LEGACY) return APP_UROLE_REED;
#if !defined(BOARD_C3_PRO_MINI)
    if (raw == APP_UROLE_IR) return APP_UROLE_IR;
#else
    if (raw == APP_UROLE_IR) return UROLE_OFF;   // IR gibt es auf dem C3 nicht
#endif
    return uartRoleClamp(raw);
}

uint32_t appRoleDefaultBaud(uint8_t role) {
    const uint8_t r = appRoleClamp(role);
    if (r == APP_UROLE_REED || r == APP_UROLE_IR) return 0;
    return uartRoleDefaultBaud(uartRoleClamp(r));
}

uint8_t appRoleUiIndex(uint8_t role) {
    const uint8_t r = appRoleClamp(role);
    if (r == APP_UROLE_REED) return APP_UROLE_REED_INDEX;
    if (r == APP_UROLE_IR)   return APP_UROLE_IR_INDEX;
    return uartRoleClamp(r);
}

uint8_t appRoleFromUiIndex(uint8_t index) {
    if (index == APP_UROLE_REED_INDEX) return APP_UROLE_REED;
#if !defined(BOARD_C3_PRO_MINI)
    if (index == APP_UROLE_IR_INDEX) return APP_UROLE_IR;
#endif
    return uartRoleClamp(index);
}
