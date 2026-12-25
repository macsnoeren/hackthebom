/**
 * This file is part of HackTheBom.
 * HackTheBom is free software: you can redistribute it and/or modify it under the
 * terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 3 of the License, or (at your option) any later
 * version.
 *
 * HackTheBom is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 * You should have received a copy of the GNU General Public License along with
 * HackTheBom. If not, see <https://www.gnu.org/licenses/>.
 *
 * @file       : test/test_plant/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of Plant and Modbus, the plant and the protocol of game 7.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <string.h>

#include <games/game7_factory/modbus.hpp>
#include <games/game7_factory/plant.hpp>
#include <unity.h>

namespace {

// A repeatable source of random numbers: the Lehmer generator.
uint32_t s_seed = 1;

uint32_t randomBelow(uint32_t upperExclusive)
{
  s_seed = static_cast<uint32_t>((static_cast<uint64_t>(s_seed) * 48271U) % 2147483647U);
  return s_seed % upperExclusive;
}

constexpr uint16_t CODE = 0x388D;
Plant s_plant;
Modbus s_modbus;

// Sends a request byte by byte; every byte but the last must ask for more.
Modbus::Result send(const uint8_t *request, uint16_t size)
{
  Modbus::Result result = Modbus::Result::MORE;
  for (uint16_t i = 0; i < size; i++) {
    TEST_ASSERT_EQUAL_INT(static_cast<int>(Modbus::Result::MORE), static_cast<int>(result));
    result = s_modbus.feed(request[i], s_plant);
  }
  return result;
}

void expectAnswer(const uint8_t *request, uint16_t size, const uint8_t *answer, uint16_t answerSize)
{
  TEST_ASSERT_EQUAL_INT(static_cast<int>(Modbus::Result::RESPONSE), static_cast<int>(send(request, size)));
  TEST_ASSERT_EQUAL_UINT16(answerSize, s_modbus.responseSize());
  TEST_ASSERT_EQUAL_HEX8_ARRAY(answer, s_modbus.response(), answerSize);
}

void step(uint16_t times)
{
  for (uint16_t i = 0; i < times; i++) {
    s_plant.step();
  }
}

} // namespace

void setUp(void)
{
  (void)randomBelow(2); // not used by this game
  s_plant.start(CODE);
  s_modbus.reset();
}

void tearDown(void)
{
}

static void test_the_plant_is_stable_at_the_start()
{
  step(1000);
  TEST_ASSERT_UINT16_WITHIN(2, 800, s_plant.pressureKpa());
  TEST_ASSERT_EQUAL_UINT16(0, s_plant.readRegister(Plant::REGISTER_CODE));
}

static void test_the_safe_way_gives_the_code_in_about_a_minute()
{
  TEST_ASSERT_TRUE(s_plant.writeRegister(Plant::REGISTER_PUMP, 0) == Plant::Write::DONE);
  TEST_ASSERT_TRUE(s_plant.writeRegister(Plant::REGISTER_VALVE, 100) == Plant::Write::DONE);
  uint16_t steps = 0;
  while (s_plant.pressureKpa() >= Plant::MAINTENANCE_LIMIT_KPA && steps < 1000) {
    s_plant.step();
    steps++;
  }
  TEST_ASSERT_UINT16_WITHIN(20, 125, steps); // of half a second
  TEST_ASSERT_TRUE(s_plant.writeCoil(Plant::COIL_MAINTENANCE, true) == Plant::Write::DONE);
  TEST_ASSERT_FALSE(s_plant.takeTrip());
  step(10);
  TEST_ASSERT_TRUE(s_plant.readCoil(Plant::COIL_MAINTENANCE));
  TEST_ASSERT_EQUAL_HEX16(CODE, s_plant.readRegister(Plant::REGISTER_CODE));
}

static void test_only_opening_the_valve_is_not_enough()
{
  (void)s_plant.writeRegister(Plant::REGISTER_VALVE, 100);
  step(2000);
  TEST_ASSERT_TRUE(s_plant.pressureKpa() > Plant::MAINTENANCE_LIMIT_KPA);
}

static void test_maintenance_under_pressure_trips_and_starts_again()
{
  (void)s_plant.writeRegister(Plant::REGISTER_PUMP, 0);
  step(10);
  TEST_ASSERT_TRUE(s_plant.writeCoil(Plant::COIL_MAINTENANCE, true) == Plant::Write::DONE);
  TEST_ASSERT_FALSE(s_plant.isMaintenance());
  TEST_ASSERT_TRUE(s_plant.takeTrip());
  TEST_ASSERT_FALSE(s_plant.takeTrip()); // once
  TEST_ASSERT_EQUAL_UINT16(800, s_plant.pressureKpa());
  TEST_ASSERT_EQUAL_UINT16(80, s_plant.readRegister(Plant::REGISTER_PUMP));
}

static void test_the_pressure_has_an_upper_limit()
{
  (void)s_plant.writeRegister(Plant::REGISTER_PUMP, 100);
  (void)s_plant.writeRegister(Plant::REGISTER_VALVE, 0);
  step(5000);
  TEST_ASSERT_EQUAL_UINT16(1000, s_plant.pressureKpa());
}

static void test_modbus_reads_registers()
{
  const uint8_t request[] = {0x12, 0x34, 0, 0, 0, 6, 1, 3, 0, 20, 0, 3};
  const uint8_t answer[] = {0x12, 0x34, 0, 0, 0, 9, 1, 3, 6, 0, 80, 0, 30, 0, 100};
  expectAnswer(request, sizeof(request), answer, sizeof(answer));
}

static void test_modbus_reads_the_whole_table_at_once()
{
  const uint8_t request[] = {0, 1, 0, 0, 0, 6, 1, 4, 0, 0, 0, 64};
  TEST_ASSERT_TRUE(send(request, sizeof(request)) == Modbus::Result::RESPONSE);
  TEST_ASSERT_EQUAL_UINT16(Modbus::RESPONSE_MAX, s_modbus.responseSize());
}

static void test_modbus_writes_a_register_and_a_coil()
{
  const uint8_t pump[] = {0, 1, 0, 0, 0, 6, 1, 6, 0, 20, 0, 0};
  expectAnswer(pump, sizeof(pump), pump, sizeof(pump)); // the answer repeats the request
  TEST_ASSERT_EQUAL_UINT16(0, s_plant.readRegister(Plant::REGISTER_PUMP));
  const uint8_t coil[] = {0, 2, 0, 0, 0, 6, 1, 5, 0, 10, 0xFF, 0};
  expectAnswer(coil, sizeof(coil), coil, sizeof(coil));
  TEST_ASSERT_TRUE(s_plant.takeTrip());
  const uint8_t read[] = {0, 3, 0, 0, 0, 6, 1, 1, 0, 0, 0, 16};
  const uint8_t answer[] = {0, 3, 0, 0, 0, 5, 1, 1, 2, 0, 0};
  expectAnswer(read, sizeof(read), answer, sizeof(answer));
}

static void test_modbus_exceptions()
{
  const uint8_t beyond[] = {0, 1, 0, 0, 0, 6, 1, 3, 0, 60, 0, 5};
  const uint8_t beyondAnswer[] = {0, 1, 0, 0, 0, 3, 1, 0x83, 2};
  expectAnswer(beyond, sizeof(beyond), beyondAnswer, sizeof(beyondAnswer));
  const uint8_t pressure[] = {0, 1, 0, 0, 0, 6, 1, 6, 0, 10, 0, 0};
  const uint8_t pressureAnswer[] = {0, 1, 0, 0, 0, 3, 1, 0x86, 2};
  expectAnswer(pressure, sizeof(pressure), pressureAnswer, sizeof(pressureAnswer));
  const uint8_t tooMuch[] = {0, 1, 0, 0, 0, 6, 1, 6, 0, 20, 0, 101};
  const uint8_t tooMuchAnswer[] = {0, 1, 0, 0, 0, 3, 1, 0x86, 3};
  expectAnswer(tooMuch, sizeof(tooMuch), tooMuchAnswer, sizeof(tooMuchAnswer));
  const uint8_t function[] = {0, 1, 0, 0, 0, 5, 1, 0x2B, 0x0E, 1, 0}; // read device identification
  const uint8_t functionAnswer[] = {0, 1, 0, 0, 0, 3, 1, 0xAB, 1};
  expectAnswer(function, sizeof(function), functionAnswer, sizeof(functionAnswer));
}

static void test_modbus_survives_a_long_request_and_then_goes_on()
{
  uint8_t longest[260] = {0, 1, 0, 0, 0, 254, 1, 16};
  TEST_ASSERT_TRUE(send(longest, sizeof(longest)) == Modbus::Result::RESPONSE);
  const uint8_t request[] = {0, 1, 0, 0, 0, 6, 1, 3, 0, 22, 0, 1};
  const uint8_t answer[] = {0, 1, 0, 0, 0, 5, 1, 3, 2, 0, 100};
  expectAnswer(request, sizeof(request), answer, sizeof(answer));
}

static void test_other_protocols_are_refused()
{
  const uint8_t http[] = "GET / H";
  TEST_ASSERT_TRUE(send(http, Modbus::HEADER_SIZE) == Modbus::Result::INVALID);
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_the_plant_is_stable_at_the_start);
  RUN_TEST(test_the_safe_way_gives_the_code_in_about_a_minute);
  RUN_TEST(test_only_opening_the_valve_is_not_enough);
  RUN_TEST(test_maintenance_under_pressure_trips_and_starts_again);
  RUN_TEST(test_the_pressure_has_an_upper_limit);
  RUN_TEST(test_modbus_reads_registers);
  RUN_TEST(test_modbus_reads_the_whole_table_at_once);
  RUN_TEST(test_modbus_writes_a_register_and_a_coil);
  RUN_TEST(test_modbus_exceptions);
  RUN_TEST(test_modbus_survives_a_long_request_and_then_goes_on);
  RUN_TEST(test_other_protocols_are_refused);
  return UNITY_END();
}

/* END OF FILE */
