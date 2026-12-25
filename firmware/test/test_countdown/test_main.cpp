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
 * @file       : test/test_countdown/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of Countdown, the timer arithmetic as firmware 1.2 counted it.
 * @date       : 22-12-2026
 * @version    : 1.0
 * @updates    : 22-12-2026 (MS): Initial code (plan 0001 step 8).
 *               24-12-2026 (MS): The penalty (ADR 0010).
 * @todo       :
 */
#include <unity.h>
#include <countdown.hpp>

namespace {

Countdown countdown;

// Tick `count` times.
void tickTimes(uint16_t count)
{
  for (uint16_t i = 0; i < count; i++) {
    countdown.tick();
  }
}

} // namespace

void setUp(void)
{
  countdown.start(50);
}

void tearDown(void)
{
}

static void test_fresh_object_is_zero(void)
{
  Countdown fresh;
  TEST_ASSERT_TRUE(fresh.isZero());
  TEST_ASSERT_EQUAL_UINT8(0, fresh.minutes());
  TEST_ASSERT_EQUAL_UINT8(0, fresh.seconds());
}

static void test_start_sets_minutes_and_zero_seconds(void)
{
  TEST_ASSERT_EQUAL_UINT8(50, countdown.minutes());
  TEST_ASSERT_EQUAL_UINT8(0, countdown.seconds());
  TEST_ASSERT_FALSE(countdown.isZero());
}

static void test_first_tick_borrows_a_minute(void)
{
  countdown.tick(); // 50:00 -> 49:59
  TEST_ASSERT_EQUAL_UINT8(49, countdown.minutes());
  TEST_ASSERT_EQUAL_UINT8(59, countdown.seconds());
}

static void test_ticks_count_seconds_down(void)
{
  tickTimes(61); // 50:00 -> 48:59
  TEST_ASSERT_EQUAL_UINT8(48, countdown.minutes());
  TEST_ASSERT_EQUAL_UINT8(59, countdown.seconds());
}

static void test_last_second_reaches_zero(void)
{
  countdown.start(1);
  tickTimes(59); // 1:00 -> 0:01
  TEST_ASSERT_EQUAL_UINT8(0, countdown.minutes());
  TEST_ASSERT_EQUAL_UINT8(1, countdown.seconds());
  TEST_ASSERT_FALSE(countdown.isZero());
  countdown.tick(); // 0:01 -> 0:00
  TEST_ASSERT_TRUE(countdown.isZero());
}

static void test_zero_stays_zero(void)
{
  countdown.start(1);
  tickTimes(60 + 5);
  TEST_ASSERT_TRUE(countdown.isZero());
  TEST_ASSERT_EQUAL_UINT8(0, countdown.minutes());
  TEST_ASSERT_EQUAL_UINT8(0, countdown.seconds());
}

static void test_zero_minutes_is_zero_at_once(void)
{
  countdown.start(0);
  TEST_ASSERT_TRUE(countdown.isZero());
}

static void test_more_than_max_minutes_is_clamped(void)
{
  countdown.start(150);
  TEST_ASSERT_EQUAL_UINT8(Countdown::MAX_MINUTES, countdown.minutes());
  TEST_ASSERT_EQUAL_UINT8(0, countdown.seconds());
}

static void test_full_game_takes_exactly_minutes_times_60_ticks(void)
{
  countdown.start(5);
  tickTimes(5 * 60 - 1);
  TEST_ASSERT_FALSE(countdown.isZero());
  countdown.tick();
  TEST_ASSERT_TRUE(countdown.isZero());
}

static void test_start_restarts_a_finished_countdown(void)
{
  countdown.start(1);
  tickTimes(60);
  TEST_ASSERT_TRUE(countdown.isZero());
  countdown.start(30);
  TEST_ASSERT_FALSE(countdown.isZero());
  TEST_ASSERT_EQUAL_UINT8(30, countdown.minutes());
  TEST_ASSERT_EQUAL_UINT8(0, countdown.seconds());
}

static void test_a_penalty_takes_minutes_off()
{
  Countdown countdown;
  countdown.start(10);
  countdown.tick(); // 09:59
  countdown.subtractMinutes(5);
  TEST_ASSERT_EQUAL_UINT8(4, countdown.minutes());
  TEST_ASSERT_EQUAL_UINT8(59, countdown.seconds());
}

static void test_a_penalty_larger_than_the_time_left_ends_at_zero()
{
  Countdown countdown;
  countdown.start(5);
  countdown.tick(); // 04:59
  countdown.subtractMinutes(5);
  TEST_ASSERT_TRUE(countdown.isZero());
}

int main(int argc, char **argv)
{
  (void)argc; // Unity does not take command-line arguments.
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_fresh_object_is_zero);
  RUN_TEST(test_start_sets_minutes_and_zero_seconds);
  RUN_TEST(test_first_tick_borrows_a_minute);
  RUN_TEST(test_ticks_count_seconds_down);
  RUN_TEST(test_last_second_reaches_zero);
  RUN_TEST(test_zero_stays_zero);
  RUN_TEST(test_zero_minutes_is_zero_at_once);
  RUN_TEST(test_more_than_max_minutes_is_clamped);
  RUN_TEST(test_full_game_takes_exactly_minutes_times_60_ticks);
  RUN_TEST(test_start_restarts_a_finished_countdown);
  RUN_TEST(test_a_penalty_takes_minutes_off);
  RUN_TEST(test_a_penalty_larger_than_the_time_left_ends_at_zero);
  return UNITY_END();
}
