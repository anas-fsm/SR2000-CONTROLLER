#include <Arduino.h>
#include <unity.h>
#include "sr2000_protocol.h"

void setUp(void) {}
void tearDown(void) {}

void test_parse_empty_returns_incomplete() {
    TEST_ASSERT_EQUAL_INT(SR2000Protocol::PARSE_INCOMPLETE, SR2000Protocol::parseResponse("", "LON\r"));
}

void test_parse_ok_returns_ok() {
    TEST_ASSERT_EQUAL_INT(SR2000Protocol::PARSE_OK, SR2000Protocol::parseResponse("OK\r", "LON\r"));
}

void test_parse_lon_echo_returns_ok() {
    TEST_ASSERT_EQUAL_INT(SR2000Protocol::PARSE_OK, SR2000Protocol::parseResponse("LON\r", "LON\r"));
}

void test_parse_loff_echo_returns_ok() {
    TEST_ASSERT_EQUAL_INT(SR2000Protocol::PARSE_OK, SR2000Protocol::parseResponse("LOFF\r", "LOFF\r"));
}

void test_parse_er_returns_error() {
    TEST_ASSERT_EQUAL_INT(SR2000Protocol::PARSE_ERROR, SR2000Protocol::parseResponse("ER,LON,01\r", "LON\r"));
}

void test_parse_unknown_returns_error() {
    TEST_ASSERT_EQUAL_INT(SR2000Protocol::PARSE_ERROR, SR2000Protocol::parseResponse("WHAT\r", "LON\r"));
}

void test_parse_expected_command_match() {
    TEST_ASSERT_EQUAL_INT(SR2000Protocol::PARSE_OK, SR2000Protocol::parseResponse("LON", "LON\r"));
}

void setup() {
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_parse_empty_returns_incomplete);
    RUN_TEST(test_parse_ok_returns_ok);
    RUN_TEST(test_parse_lon_echo_returns_ok);
    RUN_TEST(test_parse_loff_echo_returns_ok);
    RUN_TEST(test_parse_er_returns_error);
    RUN_TEST(test_parse_unknown_returns_error);
    RUN_TEST(test_parse_expected_command_match);
    UNITY_END();
}

void loop() {}
