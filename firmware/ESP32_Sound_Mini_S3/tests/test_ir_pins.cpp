/*
 * tests/test_ir_pins.cpp  -  Soundmodul Mini (projektlokal)
 *
 * Host-Tests fuer die Freigabe der IR-Pins: feste Pins IO9-IO13 plus die
 * RX/TX-Pins von Ports mit Rolle "IR". "Aus" und "Reed" geben nichts frei.
 * Start: sh firmware/ESP32_Sound_Mini_S3/tests/run_tests.sh
 */

#ifdef RC_COMMON_HOST_TEST

#include <unity.h>
#include "ir_pins.h"

void setUp() {}
void tearDown() {}

static const IrPortRoles NO_IR = { UROLE_OFF, UROLE_OFF, UROLE_OFF };

static int countPin(const uint8_t* pins, uint8_t n, uint8_t pin) {
    int c = 0;
    for (uint8_t i = 0; i < n; i++) if (pins[i] == pin) c++;
    return c;
}

void test_fixed_pins_only_without_ir_role() {
    uint8_t pins[16];
    const uint8_t n = irPinOptions(NO_IR, pins, sizeof(pins));
    TEST_ASSERT_EQUAL_UINT8(5, n);
    for (uint8_t p = 9; p <= 13; p++) {
        TEST_ASSERT_TRUE(irPinAllowed(p, NO_IR));
        TEST_ASSERT_EQUAL_INT(1, countPin(pins, n, p));
    }
    // Port-Pins sind ohne Rolle "IR" NICHT waehlbar.
    TEST_ASSERT_FALSE(irPinAllowed(PIN_CRSF_RX, NO_IR));
    TEST_ASSERT_FALSE(irPinAllowed(PIN_CRSF_TX, NO_IR));
    TEST_ASSERT_FALSE(irPinAllowed(PIN_PORTB_RX, NO_IR));
    TEST_ASSERT_FALSE(irPinAllowed(PIN_PORTB_TX, NO_IR));
    TEST_ASSERT_FALSE(irPinAllowed(PIN_PORTC_RX, NO_IR));
    TEST_ASSERT_FALSE(irPinAllowed(PIN_PORTC_TX, NO_IR));
    TEST_ASSERT_NULL(irPinPortName(PIN_PORTB_RX, NO_IR));
}

void test_ir_role_frees_both_port_pins() {
    uint8_t pins[16];
    IrPortRoles b = { UROLE_OFF, APP_UROLE_IR, UROLE_OFF };
    uint8_t n = irPinOptions(b, pins, sizeof(pins));
    TEST_ASSERT_EQUAL_UINT8(7, n);
    TEST_ASSERT_TRUE(irPinAllowed(PIN_PORTB_RX, b));
    TEST_ASSERT_TRUE(irPinAllowed(PIN_PORTB_TX, b));
    TEST_ASSERT_EQUAL_STRING("Port B RX", irPinPortName(PIN_PORTB_RX, b));
    TEST_ASSERT_EQUAL_STRING("Port B TX", irPinPortName(PIN_PORTB_TX, b));

    IrPortRoles c = { UROLE_OFF, UROLE_OFF, APP_UROLE_IR };
    n = irPinOptions(c, pins, sizeof(pins));
    TEST_ASSERT_EQUAL_UINT8(7, n);
    TEST_ASSERT_TRUE(irPinAllowed(PIN_PORTC_RX, c));
    TEST_ASSERT_TRUE(irPinAllowed(PIN_PORTC_TX, c));
    TEST_ASSERT_EQUAL_STRING("Port C RX", irPinPortName(PIN_PORTC_RX, c));
    TEST_ASSERT_EQUAL_STRING("Port C TX", irPinPortName(PIN_PORTC_TX, c));

    IrPortRoles a = { APP_UROLE_IR, UROLE_OFF, UROLE_OFF };
    n = irPinOptions(a, pins, sizeof(pins));
    TEST_ASSERT_EQUAL_UINT8(7, n);
    TEST_ASSERT_TRUE(irPinAllowed(PIN_CRSF_RX, a));
    TEST_ASSERT_TRUE(irPinAllowed(PIN_CRSF_TX, a));
    TEST_ASSERT_EQUAL_STRING("Port A RX", irPinPortName(PIN_CRSF_RX, a));
    TEST_ASSERT_EQUAL_STRING("Port A TX", irPinPortName(PIN_CRSF_TX, a));
}

void test_all_ports_ir_and_other_roles() {
    uint8_t pins[16];
    IrPortRoles all = { APP_UROLE_IR, APP_UROLE_IR, APP_UROLE_IR };
    const uint8_t n = irPinOptions(all, pins, sizeof(pins));
    TEST_ASSERT_EQUAL_UINT8(11, n);
    for (uint8_t i = 0; i < 5; i++) TEST_ASSERT_EQUAL_UINT8(9 + i, pins[i]);
    TEST_ASSERT_EQUAL_INT(1, countPin(pins, n, PIN_CRSF_RX));
    TEST_ASSERT_EQUAL_INT(1, countPin(pins, n, PIN_CRSF_TX));
    TEST_ASSERT_EQUAL_INT(1, countPin(pins, n, PIN_PORTB_RX));
    TEST_ASSERT_EQUAL_INT(1, countPin(pins, n, PIN_PORTB_TX));
    TEST_ASSERT_EQUAL_INT(1, countPin(pins, n, PIN_PORTC_RX));
    TEST_ASSERT_EQUAL_INT(1, countPin(pins, n, PIN_PORTC_TX));

    // Reed gibt bewusst keine Pins frei - der Reed-Eingang hat Pull-up und
    // Flankenerkennung, das wuerde mit dem IR-Signal kollidieren.
    IrPortRoles reed = { APP_UROLE_REED, APP_UROLE_REED, APP_UROLE_REED };
    TEST_ASSERT_EQUAL_UINT8(5, irPinOptions(reed, pins, sizeof(pins)));
    TEST_ASSERT_FALSE(irPinAllowed(PIN_PORTB_RX, reed));
    TEST_ASSERT_FALSE(irPinAllowed(PIN_PORTC_RX, reed));

    // Auch eine UART-Rolle (CRSF) gibt ihre Pins nicht fuer IR frei.
    IrPortRoles crsf = { UROLE_CRSF, UROLE_CRSF, UROLE_CRSF };
    TEST_ASSERT_FALSE(irPinAllowed(PIN_PORTB_RX, crsf));
    TEST_ASSERT_FALSE(irPinAllowed(PIN_CRSF_RX, crsf));
}

void test_default_pin_always_allowed_and_max_limit() {
    IrPortRoles all = { APP_UROLE_IR, APP_UROLE_IR, APP_UROLE_IR };
    TEST_ASSERT_TRUE(irPinAllowed(IR_PIN_DEFAULT, NO_IR));
    TEST_ASSERT_TRUE(irPinAllowed(IR_PIN_DEFAULT, all));

    uint8_t pins[16];
    TEST_ASSERT_EQUAL_UINT8(7, irPinOptions(all, pins, 7));
    TEST_ASSERT_EQUAL_UINT8(0, irPinOptions(all, pins, 0));
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_fixed_pins_only_without_ir_role);
    RUN_TEST(test_ir_role_frees_both_port_pins);
    RUN_TEST(test_all_ports_ir_and_other_roles);
    RUN_TEST(test_default_pin_always_allowed_and_max_limit);
    return UNITY_END();
}

#endif // RC_COMMON_HOST_TEST
