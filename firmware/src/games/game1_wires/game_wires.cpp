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
 * @file       : src/games/game1_wires/game_wires.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameWires, see src/games/game1_wires/game_wires.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code, taken from main.cpp (plan 0002 step 4, ADR 0005).
 *               23-12-2026 (MS): Owns the Wires driver and the password (plan 0003 step 2, ADR 0006).
 *               23-12-2026 (MS): INFO for the dashboard (plan 0003 step 5, ADR 0007).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 *               24-12-2026 (MS): startMistakeTicking(), which a derived game can override (ADR 0010).
 *               25-12-2026 (MS): The page / is sent in parts around the shared picture of the bomb.
 * @todo       :
 */
#include <games/game1_wires/game_wires.hpp>

#include <bomb_picture.hpp>
#include <games/game1_wires/game_wires_pages.hpp>
#include <web_page.hpp>

namespace {

constexpr uint8_t PASSWORD_DIGIT_RANGE = 10; // a digit 0..9

} // namespace

const GameInfo GameWires::INFO = {wires_info_uri, wires_info_title, wires_info_summary, wires_info_html};

GameWires::GameWires(const GameContext &context) : Game(context), wires(), password{}
{
}

void GameWires::setup()
{
  (void)wires.setup(); // always 0
  setupPassword();
}

void GameWires::setupPassword()
{
  if (storage::loadWiresPassword(password)) {
    return;
  }
  for (uint8_t i = 0; i < storage::WIRES_PASSWORD_DIGITS; i++) {
    password[i] = static_cast<char>('0' + random(0, PASSWORD_DIGIT_RANGE));
  }
  password[storage::WIRES_PASSWORD_DIGITS] = '\0';
  if (!storage::saveWiresPassword(password)) {
    Serial.println(F("EEPROM commit failed!"));
  }
}

void GameWires::start()
{
  (void)wires.reset(); // always 0
}

void GameWires::run(uint32_t now)
{
  (void)wires.loop(now); // always 0
  for (uint8_t i = 0; i < Wires::WIRE_COUNT; i++) {
    const Wires::CutEvent event = wires.takeCutEvent();
    if (event == Wires::CutEvent::NONE) {
      break;
    }
    if (event == Wires::CutEvent::CORRECT) {
      context.buzzer.requestBeep(Buzzer::WIRE_CORRECT_HZ, Buzzer::WIRE_BEEP_MS, Buzzer::WIRE_BEEP_MS);
    } else {
      context.buzzer.requestBeep(Buzzer::WIRE_WRONG_HZ, Buzzer::WIRE_BEEP_MS, Buzzer::WIRE_BEEP_MS);
      startMistakeTicking();
    }
  }
}

void GameWires::startMistakeTicking()
{
  context.buzzer.startTicking(Buzzer::FAST_TICK_PERIOD_MS); // double speed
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
    server.setContentLength(strlen_P(index_html_begin) + strlen_P(bomb_picture) + strlen_P(index_html_end));
    server.send_P(200, PSTR("text/html"), PSTR(""));
    server.sendContent_P(index_html_begin);
    server.sendContent_P(bomb_picture);
    server.sendContent_P(index_html_end);
    return true;
  }
  if (web_page::isUri(server, PSTR("/admin"))) {
    server.send_P(200, PSTR("text/html"), admin_html);
    return true;
  }
  if (web_page::isUri(server, PSTR("/code"))) {
    web_page::sendPageWithTwoFields(server, code_html, accessPointName(), wires.code());
    return true;
  }
  return false;
}

const char *GameWires::accessPointPassword() const
{
  return password;
}

/* END OF FILE */
