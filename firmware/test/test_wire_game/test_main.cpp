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
 * @file       : test/test_wire_game/test_main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Unity tests of WireGame, the rules of game 1 as firmware 1.2 plays them.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 22-12-2026 (MS): Initial code (plan 0001 step 5).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <unity.h>
#include <games/game1_wires/wire_game.hpp>

#include <stdio.h>
#include <string.h>

namespace {

// Random source that always returns 0: the shuffle then yields a fixed, known permutation.
uint8_t alwaysZero(uint8_t upperExclusive)
{
  (void)upperExclusive;
  return 0;
}

// Random source that always returns the largest value: every swap is with itself, order stays 1..5.
uint8_t alwaysMax(uint8_t upperExclusive)
{
  return static_cast<uint8_t>(upperExclusive - 1);
}

// Random source that misbehaves (out of range): the shuffle must stay inside the array.
uint8_t outOfRange(uint8_t upperExclusive)
{
  return static_cast<uint8_t>(upperExclusive + 7);
}

// Random source that records the upper bounds it is asked for, so the shuffle's draws can be checked.
uint8_t s_askedCount = 0;
uint8_t s_asked[8] = {0};
uint8_t recording(uint8_t upperExclusive)
{
  if (s_askedCount < sizeof(s_asked)) {
    s_asked[s_askedCount] = upperExclusive;
  }
  s_askedCount++;
  return 0;
}

// A small deterministic sequence, different from the ones above.
uint8_t s_sequenceStep = 0;
uint8_t sequence(uint8_t upperExclusive)
{
  const uint8_t values[] = {3, 1, 2, 0, 1, 0};
  const uint8_t v = values[s_sequenceStep % (sizeof(values) / sizeof(values[0]))];
  s_sequenceStep++;
  return static_cast<uint8_t>(v % upperExclusive);
}

WireGame game;

bool isPermutation(const WireGame &g)
{
  bool seen[WireGame::WIRE_COUNT + 1] = {false};
  for (uint8_t i = 0; i < WireGame::WIRE_COUNT; i++) {
    const uint8_t w = g.wireAt(i);
    if (w < 1 || w > WireGame::WIRE_COUNT || seen[w]) {
      return false;
    }
    seen[w] = true;
  }
  return true;
}

// The code formula of firmware 1.2 (Wires::createCode): wire at position i shifted by 3*i, printed with %X.
// 1.2 adds the shifted values; OR is identical because the 3-bit fields are disjoint (wires are 1..5 < 8).
unsigned codeValueOf(const WireGame &g)
{
  unsigned v = 0;
  for (uint8_t i = 0; i < WireGame::WIRE_COUNT; i++) {
    v |= static_cast<unsigned>(g.wireAt(i)) << (3 * i);
  }
  return v;
}

} // namespace

void setUp(void)
{
  s_sequenceStep = 0;
  game.start(sequence);
}

void tearDown(void)
{
}

static void test_order_is_a_permutation_for_every_source(void)
{
  TEST_ASSERT_TRUE(isPermutation(game));
  game.start(alwaysZero);
  TEST_ASSERT_TRUE(isPermutation(game));
  game.start(alwaysMax);
  TEST_ASSERT_TRUE(isPermutation(game));
  game.start(outOfRange);
  TEST_ASSERT_TRUE(isPermutation(game));
  game.start(nullptr);
  TEST_ASSERT_TRUE(isPermutation(game));
}

static void test_shuffle_draws_four_times_with_decreasing_bounds(void)
{
  s_askedCount = 0;
  game.start(recording);
  TEST_ASSERT_EQUAL_UINT8(4, s_askedCount);
  TEST_ASSERT_EQUAL_UINT8(5, s_asked[0]);
  TEST_ASSERT_EQUAL_UINT8(4, s_asked[1]);
  TEST_ASSERT_EQUAL_UINT8(3, s_asked[2]);
  TEST_ASSERT_EQUAL_UINT8(2, s_asked[3]);
}

static void test_always_zero_gives_the_known_permutation(void)
{
  // Start 1 2 3 4 5; swaps (4,0), (3,0), (2,0), (1,0) give 2 3 4 5 1.
  game.start(alwaysZero);
  const uint8_t expected[WireGame::WIRE_COUNT] = {2, 3, 4, 5, 1};
  for (uint8_t i = 0; i < WireGame::WIRE_COUNT; i++) {
    TEST_ASSERT_EQUAL_UINT8(expected[i], game.wireAt(i));
  }
  // 2 + (3<<3) + (4<<6) + (5<<9) + (1<<12) = 6938 = 0x1B1A
  TEST_ASSERT_EQUAL_STRING("1B1A", game.code());
}

static void test_fresh_object_holds_the_natural_order(void)
{
  WireGame fresh;
  for (uint8_t i = 0; i < WireGame::WIRE_COUNT; i++) {
    TEST_ASSERT_EQUAL_UINT8(i + 1, fresh.wireAt(i));
  }
  TEST_ASSERT_EQUAL_STRING("58D1", fresh.code());
  TEST_ASSERT_EQUAL(WireGame::Cut::CORRECT, fresh.recordCut(1));
}

static void test_always_max_keeps_natural_order(void)
{
  game.start(alwaysMax);
  for (uint8_t i = 0; i < WireGame::WIRE_COUNT; i++) {
    TEST_ASSERT_EQUAL_UINT8(i + 1, game.wireAt(i));
  }
  // 1 + (2<<3) + (3<<6) + (4<<9) + (5<<12) = 22737 = 0x58D1
  TEST_ASSERT_EQUAL_STRING("58D1", game.code());
}

static void test_code_matches_the_formula_of_1_2(void)
{
  char expected[8];
  (void)snprintf(expected, sizeof(expected), "%X", codeValueOf(game));
  TEST_ASSERT_EQUAL_STRING(expected, game.code());
  TEST_ASSERT_EQUAL_UINT(WireGame::CODE_LENGTH, strlen(game.code())); // always four characters, see code()
}

static void test_fresh_game_has_no_cuts(void)
{
  TEST_ASSERT_EQUAL_UINT8(0, game.cutCount());
  TEST_ASSERT_EQUAL_UINT8(0, game.mistakeCount());
  TEST_ASSERT_FALSE(game.isWin());
  TEST_ASSERT_FALSE(game.isLose());
}

static void test_cutting_in_the_right_order_wins_without_mistakes(void)
{
  for (uint8_t i = 0; i < WireGame::WIRE_COUNT; i++) {
    TEST_ASSERT_FALSE(game.isWin());
    TEST_ASSERT_EQUAL(WireGame::Cut::CORRECT, game.recordCut(game.wireAt(i)));
  }
  TEST_ASSERT_TRUE(game.isWin());
  TEST_ASSERT_FALSE(game.isLose());
  TEST_ASSERT_EQUAL_UINT8(5, game.cutCount());
  TEST_ASSERT_EQUAL_UINT8(0, game.mistakeCount());
}

static void test_one_mistake_is_allowed_and_still_wins(void)
{
  // Cut the wire of position 2 first: wrong, recorded at its own position.
  TEST_ASSERT_EQUAL(WireGame::Cut::WRONG, game.recordCut(game.wireAt(2)));
  TEST_ASSERT_EQUAL_UINT8(1, game.mistakeCount());
  TEST_ASSERT_FALSE(game.isLose());
  // The expected wire is still the one at position 0, then 1, then 3, then 4.
  TEST_ASSERT_EQUAL(WireGame::Cut::CORRECT, game.recordCut(game.wireAt(0)));
  TEST_ASSERT_EQUAL(WireGame::Cut::CORRECT, game.recordCut(game.wireAt(1)));
  TEST_ASSERT_EQUAL(WireGame::Cut::CORRECT, game.recordCut(game.wireAt(3)));
  TEST_ASSERT_FALSE(game.isWin());
  TEST_ASSERT_EQUAL(WireGame::Cut::CORRECT, game.recordCut(game.wireAt(4)));
  TEST_ASSERT_TRUE(game.isWin());
  TEST_ASSERT_EQUAL_UINT8(5, game.cutCount());
  TEST_ASSERT_EQUAL_UINT8(1, game.mistakeCount());
}

static void test_second_mistake_loses(void)
{
  TEST_ASSERT_EQUAL(WireGame::Cut::WRONG, game.recordCut(game.wireAt(4)));
  TEST_ASSERT_FALSE(game.isLose());
  TEST_ASSERT_EQUAL(WireGame::Cut::WRONG, game.recordCut(game.wireAt(3)));
  TEST_ASSERT_TRUE(game.isLose());
  TEST_ASSERT_FALSE(game.isWin());
  TEST_ASSERT_EQUAL_UINT8(2, game.mistakeCount());
  TEST_ASSERT_EQUAL_UINT8(2, game.cutCount());
}

static void test_all_cut_with_two_mistakes_is_not_a_win(void)
{
  (void)game.recordCut(game.wireAt(4));
  (void)game.recordCut(game.wireAt(3));
  (void)game.recordCut(game.wireAt(0));
  (void)game.recordCut(game.wireAt(1));
  (void)game.recordCut(game.wireAt(2));
  TEST_ASSERT_EQUAL_UINT8(5, game.cutCount());
  TEST_ASSERT_TRUE(game.isLose());
  TEST_ASSERT_FALSE(game.isWin());
}

static void test_repeated_cut_of_the_same_wire_is_ignored(void)
{
  TEST_ASSERT_EQUAL(WireGame::Cut::CORRECT, game.recordCut(game.wireAt(0)));
  TEST_ASSERT_EQUAL(WireGame::Cut::IGNORED, game.recordCut(game.wireAt(0)));
  TEST_ASSERT_EQUAL(WireGame::Cut::WRONG, game.recordCut(game.wireAt(2)));
  TEST_ASSERT_EQUAL(WireGame::Cut::IGNORED, game.recordCut(game.wireAt(2)));
  TEST_ASSERT_EQUAL_UINT8(2, game.cutCount());
  TEST_ASSERT_EQUAL_UINT8(1, game.mistakeCount());
}

static void test_invalid_wire_numbers_are_ignored(void)
{
  TEST_ASSERT_EQUAL(WireGame::Cut::IGNORED, game.recordCut(0));
  TEST_ASSERT_EQUAL(WireGame::Cut::IGNORED, game.recordCut(WireGame::WIRE_COUNT + 1));
  TEST_ASSERT_EQUAL(WireGame::Cut::IGNORED, game.recordCut(255));
  TEST_ASSERT_EQUAL_UINT8(0, game.cutCount());
  TEST_ASSERT_EQUAL_UINT8(0, game.wireAt(WireGame::WIRE_COUNT));
}

static void test_start_resets_a_finished_game(void)
{
  (void)game.recordCut(game.wireAt(4));
  (void)game.recordCut(game.wireAt(3));
  TEST_ASSERT_TRUE(game.isLose());
  game.start(alwaysZero);
  TEST_ASSERT_FALSE(game.isLose());
  TEST_ASSERT_EQUAL_UINT8(0, game.cutCount());
  TEST_ASSERT_EQUAL_UINT8(0, game.mistakeCount());
  TEST_ASSERT_EQUAL(WireGame::Cut::CORRECT, game.recordCut(game.wireAt(0)));
}

int main(int argc, char **argv)
{
  (void)argc; // Unity does not take command-line arguments.
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_order_is_a_permutation_for_every_source);
  RUN_TEST(test_shuffle_draws_four_times_with_decreasing_bounds);
  RUN_TEST(test_always_zero_gives_the_known_permutation);
  RUN_TEST(test_fresh_object_holds_the_natural_order);
  RUN_TEST(test_always_max_keeps_natural_order);
  RUN_TEST(test_code_matches_the_formula_of_1_2);
  RUN_TEST(test_fresh_game_has_no_cuts);
  RUN_TEST(test_cutting_in_the_right_order_wins_without_mistakes);
  RUN_TEST(test_one_mistake_is_allowed_and_still_wins);
  RUN_TEST(test_second_mistake_loses);
  RUN_TEST(test_all_cut_with_two_mistakes_is_not_a_win);
  RUN_TEST(test_repeated_cut_of_the_same_wire_is_ignored);
  RUN_TEST(test_invalid_wire_numbers_are_ignored);
  RUN_TEST(test_start_resets_a_finished_game);
  return UNITY_END();
}
