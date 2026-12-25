#pragma once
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
 * @file       : src/games/game6_whisper/pin_rules.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The rules of game 6 (the bomb that talks too much), as pure logic without any hardware: the name on the
 *               display, the PIN and the time that checking it takes. Host-tested in test/test_pin_rules/.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <stdint.h>

/**
 * @brief The rules of game 6: a PIN check that compares digit by digit and takes longer for every right one.
 *
 * No allocation, no Arduino, no output, no waiting: checkMs() says how long the answer must take.
 */
class PinRules {
public:
  static constexpr uint8_t NAME_LENGTH = 4;       ///< As many letters as the display has digits.
  static constexpr uint8_t PIN_LENGTH = 6;        ///< Digits of the PIN.
  static constexpr uint16_t CHECK_BASE_MS = 40;   ///< The answer to a PIN takes at least this long.
  static constexpr uint16_t CHECK_DIGIT_MS = 120; ///< And this much longer for every right digit from the left.

  /** @brief Source of random numbers: returns a value in 0 .. upperExclusive-1. */
  using RandomFn = uint32_t (*)(uint32_t upperExclusive);

  /** @brief Creates a game; start() draws the name and the PIN. */
  PinRules();

  /**
   * @brief Starts a game: a new name and a new PIN.
   * @param randomFn Source of random numbers.
   */
  void start(RandomFn randomFn);

  /**
   * @brief The name of the user, in letters that the display can show.
   * @return NAME_LENGTH upper-case letters, NUL-terminated.
   */
  const char *name() const;

  /**
   * @brief The PIN of this game.
   * @return PIN_LENGTH digits, NUL-terminated.
   */
  const char *pin() const;

  /**
   * @brief Whether this is the name of the user; upper and lower case are the same.
   * @param text The name, NUL-terminated.
   * @return true when it is.
   */
  bool isName(const char *text) const;

  /**
   * @brief Whether a text has the shape of a PIN.
   * @param text The text, NUL-terminated.
   * @return true for exactly PIN_LENGTH digits.
   */
  static bool isPinFormat(const char *text);

  /**
   * @brief Compares from the left and stops at the first wrong digit: the weakness of this game.
   * @param text A text for which isPinFormat() is true.
   * @return The number of right digits; PIN_LENGTH for the right PIN.
   */
  uint8_t matchingDigits(const char *text) const;

  /**
   * @brief How long the answer to a PIN takes.
   * @param matching The result of matchingDigits().
   * @return The time in ms.
   */
  static uint16_t checkMs(uint8_t matching);

private:
  uint8_t nameIndex;           ///< Which name, see name().
  char digits[PIN_LENGTH + 1]; ///< The PIN.
};

/* END OF FILE */
