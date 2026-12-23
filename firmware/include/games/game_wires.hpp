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
 * @file       : include/games/game_wires.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 1, the wires (minor): the player finds the wire order on the web pages and cuts the five
 *               wires in that order. This module gives a cut its sound, doubles the ticking speed after a wrong
 *               one, and owns the pages /, /admin and /code. The rules (one mistake allowed, the second loses)
 *               are in WireGame, the debouncing of the wires in the Wires driver.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0002 step 4, ADR 0005).
 *               23-12-2026 (MS): Doxygen comments.
 * @todo       :
 */
#include <buzzer.hpp>
#include <game.hpp>
#include <wires.hpp>

/**
 * @brief Game 1, the wires.
 *
 * One instance in main.cpp. It keeps no state of its own: the state of the game is in the Wires driver. Time over
 * and the verdict follow the default Game::check().
 */
class GameWires : public Game {
public:
  /**
   * @brief Creates the game on the drivers it uses.
   * @param wires The driver of the wires, which also holds the state of this game.
   * @param buzzer The driver of the buzzer.
   * @param ssid Shown on /code; the text must stay valid, but may be filled in after construction (setup()).
   */
  GameWires(Wires &wires, Buzzer &buzzer, const char *ssid);

  /** @brief Draws a fresh wire order and code; the driver prints the code on the serial port. */
  void start() override;

  /**
   * @brief Handles the wires cut since the last iteration: a beep per cut, double-speed ticking after a wrong one.
   *
   * Bounded: at most one event per wire per game.
   * @param now The current millis() value, not used: the drivers keep the time.
   */
  void run(uint32_t now) override;

  /**
   * @brief Whether the player has won.
   * @return true when all wires are cut with fewer than two mistakes.
   */
  bool isWon() const override;

  /**
   * @brief Whether the player has lost.
   * @return true at the second mistake.
   */
  bool isLost() const override;

  /**
   * @brief Answers the pages /, /admin (links to /code) and /code (the wire code).
   *
   * No authentication, by design (game-and-web.md).
   * @param server The web server that holds the request and sends the answer.
   * @return true when the request was answered.
   */
  bool handleWeb(ESP8266WebServer &server) override;

private:
  Wires &wires;     ///< The driver of the wires, with the state of this game.
  Buzzer &buzzer;   ///< The driver of the buzzer.
  const char *ssid; ///< Shown on /code.
};

/* END OF FILE */
