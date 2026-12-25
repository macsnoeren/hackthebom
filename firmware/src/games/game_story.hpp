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
 * @file       : src/games/game_story.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The base of the games with a story (4 to 8): the wires, the sounds and the password of game 1, and
 *               own pages in one shared style. The pages open when the clock starts (ADR 0010).
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game1_wires/game_wires.hpp>

/**
 * @brief A game that ends with the wires of game 1 and hides the wire code behind its own puzzle.
 *
 * Before the start every page says that the clock is not running yet: the secrets of a game are drawn at the start. A
 * derived game overrides prepare(), handlePage() and, if it has work to do, run(); its run() calls GameWires::run().
 */
class GameStory : public GameWires {
public:
  /**
   * @brief Creates the game; nothing is touched before setup().
   * @param context What all games share.
   */
  explicit GameStory(const GameContext &context);

  /** @brief Starts game 1 with a fresh wire code, then prepare(), and opens the pages. */
  void start() final;

  /**
   * @brief Answers the requests: the waiting page before the start, handlePage() after it.
   * @param server The web server that holds the request and sends the answer.
   * @return true when the request was answered.
   */
  bool handleWeb(ESP8266WebServer &server) final;

protected:
  /** @brief Draws the secrets of this game and prints them on the serial port. The wire code is known already. */
  virtual void prepare() = 0;

  /**
   * @brief Answers a request while the pages are open. The pages / of game 1, /admin and /code do not exist here.
   * @param server The web server that holds the request and sends the answer.
   * @return true when the request was answered.
   */
  virtual bool handlePage(ESP8266WebServer &server) = 0;

  /**
   * @brief Source of random numbers for the rules: the hardware generator of the chip.
   * @param upperExclusive One more than the largest result.
   * @return A value in 0 .. upperExclusive-1.
   */
  static uint32_t randomBelow(uint32_t upperExclusive);

  /**
   * @brief Begins a page in the style of these games; the parts follow with server.sendContent() and endPage().
   * @param server The web server that sends the page.
   * @param title The title and heading, a PROGMEM text.
   */
  static void beginPage(ESP8266WebServer &server, PGM_P title);

  /**
   * @brief Ends a page of beginPage().
   * @param server The web server that sends the page.
   */
  static void endPage(ESP8266WebServer &server);

  /**
   * @brief Sends a whole page: a title and a fixed text.
   * @param server The web server that sends the page.
   * @param title The title and heading, a PROGMEM text.
   * @param body The HTML below it, a PROGMEM text.
   */
  static void sendPage(ESP8266WebServer &server, PGM_P title, PGM_P body);

  /**
   * @brief Sends the page with the wire code: the end of the puzzle.
   * @param server The web server that sends the page.
   */
  void sendCodePage(ESP8266WebServer &server);

private:
  bool started; ///< The clock has started, so the pages are open.
};

/* END OF FILE */
