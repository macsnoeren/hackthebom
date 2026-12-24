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
 * @file       : src/games/game2_code/code_rules.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The rules of game 2 (the web code), as pure logic without any hardware or web server: the fixed defuse
 *               code, the number of attempts, and the win/lose decision. The game module feeds it the codes the
 *               player sends. Host-tested in test/test_code_rules/. The attempt rule is that of firmware 1.2:
 *               - an empty code is not an attempt;
 *               - every other code counts, right or wrong; the compare is case-sensitive;
 *               - the player wins with the right code within MAX_ATTEMPTS attempts;
 *               - the attempt after that loses, even when its code is right.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, rules taken from main.cpp (plan 0002 step 2).
 *               23-12-2026 (MS): Doxygen comments.
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <stdint.h>

/**
 * @brief The rules of game 2, the web code.
 *
 * One instance per device; start() begins a game. No allocation, no Arduino, no output.
 */
class CodeRules {
public:
  /** @brief The defuse code: a fixed value, intentional game design (game-and-web.md); the manual describes it. */
  static constexpr char CODE[] = "BC84";
  static constexpr uint8_t MAX_ATTEMPTS = 3; ///< The last attempt that can still win; the next one loses.

  /** @brief Creates a game without attempts. */
  CodeRules();

  /** @brief Starts a game: no attempts made, no code entered. */
  void start();

  /**
   * @brief Records the code the player sent.
   * @param code The code, NUL-terminated. An empty code or nullptr does not count and changes nothing.
   * @return true when the code counted as an attempt, right or wrong.
   */
  bool record(const char *code);

  /**
   * @brief Whether the player has won.
   * @return true when the last attempt was the right code, within MAX_ATTEMPTS attempts.
   */
  bool isWin() const;

  /**
   * @brief Whether the player has lost.
   * @return true after more than MAX_ATTEMPTS attempts.
   */
  bool isLose() const;

  /**
   * @brief Counts the attempts.
   * @return Attempts this game; stops counting once the game is lost.
   */
  uint8_t attemptCount() const;

private:
  uint8_t attempts; ///< Attempts this game.
  bool matched;     ///< The last attempt was the right code.
};

/* END OF FILE */
