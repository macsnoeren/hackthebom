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
 * @file       : src/games/game2_code/game_code.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 2, the web code (first year): the player gets on the access point with its fixed password
 *               and enters the defuse code on the web page. This module records the code that the page sends,
 *               sets the ticking to double speed at an attempt, and owns the page /. The rules (three attempts, the
 *               fourth loses) are in CodeRules.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0002 step 5, ADR 0005).
 *               23-12-2026 (MS): Doxygen comments.
 *               23-12-2026 (MS): Gets the GameContext (plan 0003 step 2, ADR 0006).
 *               23-12-2026 (MS): Comment: created when chosen (plan 0003 step 3, ADR 0006).
 *               23-12-2026 (MS): INFO for the dashboard (plan 0003 step 5, ADR 0007).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <game.hpp>
#include <games/game2_code/code_rules.hpp>

/**
 * @brief Game 2, the web code.
 *
 * Created by main.cpp when it is chosen. handleWeb() only records a request; run() applies it, so an attempt
 * counts only while the game runs. Time over and the verdict follow the default Game::check().
 */
class GameCode : public Game {
public:
  static const GameInfo INFO; ///< What the dashboard tells about this game.

  static constexpr uint8_t WEB_CODE_MAX = 32; ///< Longer codes are cut off; the real code has 4 characters.

  /**
   * @brief Creates the game.
   * @param context What all games share.
   */
  explicit GameCode(const GameContext &context);

  /** @brief Begins without attempts; a code sent before the start is forgotten. */
  void start() override;

  /**
   * @brief Applies the request recorded since the last iteration, if any, and prints its code on the serial port.
   *
   * A non-empty code is an attempt and sets the ticking to double speed, also when it is right.
   * @param now The current millis() value, not used: the drivers keep the time.
   */
  void run(uint32_t now) override;

  /**
   * @brief Whether the player has won.
   * @return true at the right code within the allowed attempts.
   */
  bool isWon() const override;

  /**
   * @brief Whether the player has lost.
   * @return true at one attempt too many, even with the right code.
   */
  bool isLost() const override;

  /**
   * @brief Answers the page / and records its `code` argument, the defuse attempt, for run().
   * @param server The web server that holds the request and sends the answer.
   * @return true when the request was answered.
   */
  bool handleWeb(ESP8266WebServer &server) override;

  /**
   * @brief The fixed password of game 2: intentional game design (game-and-web.md), the manual describes it.
   * @return The password.
   */
  const char *accessPointPassword() const override;

private:
  CodeRules rules;                ///< The rules and the state of the game.
  bool requestPending;            ///< A request to / was recorded and not applied yet.
  char webCode[WEB_CODE_MAX + 1]; ///< The `code` argument of the last request, possibly empty.
};

/* END OF FILE */
