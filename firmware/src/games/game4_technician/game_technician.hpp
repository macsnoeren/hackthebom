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
 * @file       : src/games/game4_technician/game_technician.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 4, the sloppy technician: a maintenance console with a default login, a report that is only left
 *               out of a list, and a role that the browser keeps. The rules are in ServiceRules.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <ESP8266WiFi.h>

#include <games/game4_technician/service_rules.hpp>
#include <games/game_story.hpp>

/**
 * @brief Game 4, the sloppy technician.
 *
 * Next to its pages it has a text console on TCP port CONSOLE_PORT, open from the start of the game. One connection at
 * a time: a new one replaces the old one.
 */
class GameTechnician : public GameStory {
public:
  static const GameInfo INFO;                    ///< What the dashboard tells about this game.
  static constexpr uint16_t CONSOLE_PORT = 2323; ///< The port of the maintenance console.

  /**
   * @brief Creates the game; nothing is touched before setup().
   * @param context What all games share.
   */
  explicit GameTechnician(const GameContext &context);

  /**
   * @brief The wires of game 1, and one step of the console.
   * @param now The current millis() value.
   */
  void run(uint32_t now) override;

protected:
  void prepare() override;
  bool handlePage(ESP8266WebServer &server) override;

private:
  static constexpr uint8_t LINE_MAX_LENGTH = 40;        ///< Longest line of the console; the rest is dropped.
  static constexpr uint32_t CONSOLE_IDLE_MS = 300000UL; ///< A silent connection is closed after this time.

  /**
   * @brief Takes a new connection, reads at most one line and answers it.
   * @param now The current millis() value.
   */
  void runConsole(uint32_t now);

  /**
   * @brief Sends the answer to a line, and the prompt that follows it.
   * @param reply What the rules made of the line.
   */
  void answer(ServiceRules::Reply reply);

  /** @brief Sends the list of reports, without the hidden one. */
  void sendReportList();

  /**
   * @brief Sends a report as a page, the hidden one as well.
   * @param server The web server that holds the request and sends the answer.
   */
  void sendReport(ESP8266WebServer &server);

  /**
   * @brief Sends the panel: the wire code for an administrator, a refusal for others.
   * @param server The web server that holds the request and sends the answer.
   */
  void sendPanel(ESP8266WebServer &server);

  ServiceRules rules;
  WiFiServer consoleServer;
  WiFiClient console;             ///< The connection to the console, if there is one.
  uint32_t consoleActiveAt;       ///< Time of the last byte on the console.
  uint8_t lineLength;             ///< Characters in `line`.
  char line[LINE_MAX_LENGTH + 1]; ///< The line that is coming in.
};

/* END OF FILE */
