/*
 * ir_pins.cpp  -  Soundmodul Mini (projektlokal), siehe ir_pins.h
 */

#include "ir_pins.h"

#if defined(BOARD_C3_PRO_MINI)

// Der C3 hat keinen IR-Empfaenger (Flash knapp, Modul ist ein Stub).
bool irPinAllowed(uint8_t, const IrPortRoles&) { return false; }
uint8_t irPinOptions(const IrPortRoles&, uint8_t*, uint8_t) { return 0; }
const char* irPinPortName(uint8_t, const IrPortRoles&) { return nullptr; }

#else

// Fest freie Header-Pins des S3-Zero (IO14-IO16 gibt es dort nicht).
static const uint8_t IR_FIXED_PINS[] = { 9, 10, 11, 12, 13 };
static const uint8_t IR_FIXED_COUNT  = sizeof(IR_FIXED_PINS);

static bool irIsFixed(uint8_t pin) {
    for (uint8_t i = 0; i < IR_FIXED_COUNT; i++) {
        if (pin == IR_FIXED_PINS[i]) return true;
    }
    return false;
}

const char* irPinPortName(uint8_t pin, const IrPortRoles& roles) {
    if (roles.a == APP_UROLE_IR) {
        if (pin == PIN_CRSF_RX) return "Port A RX";
        if (pin == PIN_CRSF_TX) return "Port A TX";
    }
    if (roles.b == APP_UROLE_IR) {
        if (pin == PIN_PORTB_RX) return "Port B RX";
        if (pin == PIN_PORTB_TX) return "Port B TX";
    }
#if HAS_PORT_C
    if (roles.c == APP_UROLE_IR) {
        if (pin == PIN_PORTC_RX) return "Port C RX";
        if (pin == PIN_PORTC_TX) return "Port C TX";
    }
#else
    (void)roles.c;
#endif
    return nullptr;
}

bool irPinAllowed(uint8_t pin, const IrPortRoles& roles) {
    if (irIsFixed(pin)) return true;
    return irPinPortName(pin, roles) != nullptr;
}

uint8_t irPinOptions(const IrPortRoles& roles, uint8_t* out, uint8_t max) {
    if (!out || !max) return 0;
    uint8_t n = 0;

    // Feste Pins immer zuerst, damit der Default (IO11) auch in der Liste steht.
    for (uint8_t i = 0; i < IR_FIXED_COUNT && n < max; i++) out[n++] = IR_FIXED_PINS[i];

    // Danach nur die Pins von Ports mit Rolle "IR".
    const uint8_t ports[] = {
        PIN_CRSF_RX, PIN_CRSF_TX,
        PIN_PORTB_RX, PIN_PORTB_TX,
#if HAS_PORT_C
        PIN_PORTC_RX, PIN_PORTC_TX,
#endif
    };
    for (uint8_t i = 0; i < sizeof(ports) && n < max; i++) {
        const uint8_t pin = ports[i];
        if (pin == 0xFF || irIsFixed(pin)) continue;
        if (!irPinPortName(pin, roles)) continue;
        bool dup = false;
        for (uint8_t k = 0; k < n; k++) {
            if (out[k] == pin) { dup = true; break; }
        }
        if (!dup) out[n++] = pin;
    }
    return n;
}

#endif // BOARD_C3_PRO_MINI
