#include <Arduino.h>
#include <unity.h>

const uint8_t LED_PIN = LED_BUILTIN; // или ваш пин, например D13

void test_led_blink(void)
{
    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, HIGH);
    TEST_ASSERT_EQUAL_INT(HIGH, digitalRead(LED_PIN));
    delay(500); // задержка, чтобы увидеть свечение глазами

    digitalWrite(LED_PIN, LOW);
    TEST_ASSERT_EQUAL_INT(LOW, digitalRead(LED_PIN));
}

void setup()
{
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_led_blink);
    UNITY_END();
}

void loop() {}
