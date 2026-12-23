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
 * @file       : src/games/game_wires.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameWires, see include/games/game_wires.hpp.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0002 step 4, ADR 0005).
 * @todo       :
 */
#include <games/game_wires.hpp>

#include <games/game_wires_pages.hpp>
#include <web_page.hpp>

GameWires::GameWires(Wires &wires, Buzzer &buzzer, const char *ssid) : wires(wires), buzzer(buzzer), ssid(ssid)
{
}

void GameWires::start()
{
  (void)wires.reset(); // always 0
}

void GameWires::run(uint32_t now)
{
  (void)now; // the drivers keep the time
  for (uint8_t i = 0; i < Wires::WIRE_COUNT; i++) {
    const Wires::CutEvent event = wires.takeCutEvent();
    if (event == Wires::CutEvent::NONE) {
      break;
    }
    if (event == Wires::CutEvent::CORRECT) {
      buzzer.requestBeep(Buzzer::WIRE_CORRECT_HZ, Buzzer::WIRE_BEEP_MS, Buzzer::WIRE_BEEP_MS);
    } else {
      buzzer.requestBeep(Buzzer::WIRE_WRONG_HZ, Buzzer::WIRE_BEEP_MS, Buzzer::WIRE_BEEP_MS);
      buzzer.startTicking(Buzzer::FAST_TICK_PERIOD_MS); // double speed
    }
  }
}

bool GameWires::isWon() const
{
  return wires.isWin();
}

bool GameWires::isLost() const
{
  return wires.isLose();
}

bool GameWires::handleWeb(ESP8266WebServer &server)
{
  if (web_page::isUri(server, PSTR("/"))) {
    server.send_P(200, PSTR("text/html"), index_html);
    return true;
  }
  if (web_page::isUri(server, PSTR("/admin"))) {
    server.send_P(200, PSTR("text/html"), admin_html);
    return true;
  }
  if (web_page::isUri(server, PSTR("/code"))) {
    web_page::sendPageWithTwoFields(server, code_html, ssid, wires.code());
    return true;
  }
  return false;
}

/* END OF FILE */
