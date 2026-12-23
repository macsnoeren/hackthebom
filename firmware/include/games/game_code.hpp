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
 * @file       : include/games/game_code.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 2, the web code (first year): the player gets on the access point with its fixed password
 *               and enters the defuse code on the web page. This module records the code that the page sends,
 *               sets the ticking to double speed at an attempt, and owns the page /. The rules (three attempts, the
 *               fourth loses) are in CodeRules.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0002 step 5, ADR 0005).
 * @todo       :
 */
#include <buzzer.hpp>
#include <game.hpp>
#include <games/code_rules.hpp>

/* Class: GameCode
 * One instance in main.cpp. handleWeb() only records a request; run() applies it, so an attempt counts only while
 * the game runs. Time over and the verdict follow the default Game::check().
 */
class GameCode : public Game {
public:
  static constexpr uint8_t WEB_CODE_MAX = 32; ///< Longer codes are cut off; the real code has 4 characters.

  explicit GameCode(Buzzer &buzzer);

  /* No attempts made; a code sent before the start is forgotten. */
  void start() override;

  /* Applies the request recorded since the last iteration, if any: a non-empty code is an attempt and sets the
     ticking to double speed, also when it is right. Prints the code on the serial port. */
  void run(uint32_t now) override;

  bool isWon() const override;  ///< The right code within the allowed attempts.
  bool isLost() const override; ///< One attempt too many, even with the right code.

  /* The page /; its `code` argument is the defuse attempt. */
  bool handleWeb(ESP8266WebServer &server) override;

  /* The fixed password of game 2: intentional game design (game-and-web.md), the manual describes it. */
  const char *accessPointPassword() const override;

private:
  Buzzer &buzzer;
  CodeRules rules;
  bool requestPending;            ///< A request to / was recorded and not applied yet.
  char webCode[WEB_CODE_MAX + 1]; ///< The `code` argument of the last request, possibly empty.
};

/* END OF FILE */
