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
 * @file       : src/games/game2_code/game_code.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameCode, see src/games/game2_code/game_code.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0002 step 5, ADR 0005).
 *               23-12-2026 (MS): Gets the GameContext (plan 0003 step 2, ADR 0006).
 *               23-12-2026 (MS): INFO for the dashboard (plan 0003 step 5, ADR 0007).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <games/game2_code/game_code.hpp>

#include <games/game2_code/game_code_pages.hpp>
#include <web_page.hpp>

namespace {

const char WIFI_PASSWORD[] = "h4cKTh!5"; ///< Intentional game design (game-and-web.md).

} // namespace

const GameInfo GameCode::INFO = {code_info_uri, code_info_title, code_info_summary, code_info_html};

GameCode::GameCode(const GameContext &context) : Game(context), rules(), requestPending(false), webCode{}
{
}

void GameCode::start()
{
  rules.start();
  requestPending = false;
  webCode[0] = '\0';
}

void GameCode::run(uint32_t now)
{
  (void)now; // the drivers keep the time
  if (!requestPending) {
    return;
  }
  requestPending = false;

  if (rules.record(webCode)) {
    context.buzzer.startTicking(Buzzer::FAST_TICK_PERIOD_MS); // double speed
  }
  Serial.printf_P(PSTR("webDefusingCode: %s\n"), webCode);
}

bool GameCode::isWon() const
{
  return rules.isWin();
}

bool GameCode::isLost() const
{
  return rules.isLose();
}

bool GameCode::handleWeb(ESP8266WebServer &server)
{
  if (!web_page::isUri(server, PSTR("/"))) {
    return false;
  }
  server.send_P(200, PSTR("text/html"), index_html_2);
  // DYN-ALLOC-OK: server.arg() returns a core String; copied once into the bounded buffer and dropped.
  (void)strlcpy(webCode, server.arg("code").c_str(), sizeof(webCode)); // longer codes are cut off
  requestPending = true;
  return true;
}

const char *GameCode::accessPointPassword() const
{
  return WIFI_PASSWORD;
}

/* END OF FILE */
