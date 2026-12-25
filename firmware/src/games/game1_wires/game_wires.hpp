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
 * @file       : src/games/game1_wires/game_wires.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 1, the wires (minor): the player finds the wire order on the web pages and cuts the five
 *               wires in that order. This module gives a cut its sound, doubles the ticking speed after a wrong
 *               one, and owns the pages /, /admin and /code. The rules (one mistake allowed, the second loses)
 *               are in WireGame, the debouncing of the wires in the Wires driver, a member of this class.
 *               The access point has the password of the bomb, stored in EEPROM (storage.hpp).
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0002 step 4, ADR 0005).
 *               23-12-2026 (MS): Doxygen comments.
 *               23-12-2026 (MS): Owns the Wires driver and the password (plan 0003 step 2, ADR 0006).
 *               23-12-2026 (MS): Comment: created when chosen (plan 0003 step 3, ADR 0006).
 *               23-12-2026 (MS): INFO for the dashboard (plan 0003 step 5, ADR 0007).
 *               23-12-2026 (MS): The Wires driver is protected, for game 3 (plan 0004 step 1, ADR 0008).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 *               24-12-2026 (MS): startMistakeTicking(), which a derived game can override (ADR 0010).
 * @todo       :
 */
#include <game.hpp>
#include <storage.hpp>
#include <wires.hpp>

/**
 * @brief Game 1, the wires.
 *
 * Created by main.cpp when it is chosen. The state of the game is in its Wires driver, which works only while
 * the game runs. Time over and the verdict follow the default Game::check(). Game 3 (GameHash) derives from this class:
 * a change here changes that game too.
 */
class GameWires : public Game {
public:
  static const GameInfo INFO; ///< What the dashboard tells about this game.

  /**
   * @brief Creates the game; nothing is touched before setup().
   * @param context What all games share.
   */
  explicit GameWires(const GameContext &context);

  /** @brief Sets up the wires and loads the password of the bomb, or generates and stores it when there is none. */
  void setup() override;

  /** @brief Draws a fresh wire order and code; the driver prints the code on the serial port. */
  void start() override;

  /**
   * @brief Samples the wires and handles new cuts: a beep per cut, double-speed ticking after a wrong one.
   *
   * Bounded: at most one event per wire per game.
   * @param now The current millis() value.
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

  /**
   * @brief The password of the bomb: 20 digits, its own for every bomb.
   * @return The password.
   */
  const char *accessPointPassword() const override;

protected:
  /** @brief The ticking after a mistake: double speed. A game that uses the ticking for its puzzle overrides it. */
  virtual void startMistakeTicking();

  Wires wires; ///< The driver of the wires, with the state of this game; GameHash reads the code from it.

private:
  /** @brief Loads the stored password, or generates and stores one when there is none. */
  void setupPassword();

  char password[storage::WIRES_PASSWORD_DIGITS + 1]; ///< The password of the bomb, filled in by setup().
};

/* END OF FILE */
