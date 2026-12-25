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
 * @file       : src/games/game6_whisper/game_whisper.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameWhisper, see src/games/game6_whisper/game_whisper.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game6_whisper/game_whisper.hpp>

#include <games/game6_whisper/game_whisper_pages.hpp>
#include <web_page.hpp>

namespace {

constexpr int HEX_BASE = 16;

} // namespace

const GameInfo GameWhisper::INFO = {whisper_info_uri, whisper_info_title, whisper_info_summary, whisper_info_html};

GameWhisper::GameWhisper(const GameContext &context)
    : GameStory(context), rules(), lateClient(), lateSince(0), flashedAt(0), lateMs(0), lateIsRight(false),
      flashDue(false), loggedIn(false)
{
}

void GameWhisper::prepare()
{
  rules.start(randomBelow);
  lateMs = 0;
  flashedAt = millis();
  flashDue = false;
  loggedIn = false;
  Serial.printf_P(PSTR("User: %s\nPIN: %s\n"), rules.name(), rules.pin());
}

void GameWhisper::run(uint32_t now)
{
  GameStory::run(now);

  if (lateMs != 0 && now - lateSince >= lateMs) {
    if (lateIsRight) { // when the client is gone there is nobody to tell
      (void)lateClient.write_P(whisper_late_right, strlen_P(whisper_late_right));
    } else {
      (void)lateClient.write_P(whisper_late_wrong, strlen_P(whisper_late_wrong));
      (void)lateClient.write_P(whisper_late_wrong_body, strlen_P(whisper_late_wrong_body));
    }
    lateClient = WiFiClient(); // closes the connection without waiting
    lateMs = 0;
    if (lateIsRight && !loggedIn) {
      loggedIn = true;
      startCodeRhythm(RHYTHM_SHORT_MS);
    }
  }
  if (!loggedIn && now - flashedAt >= FLASH_PERIOD_MS) {
    flashedAt = now;
    flashDue = true;
  }
}

const char *GameWhisper::takeFlashText()
{
  if (!flashDue) {
    return nullptr;
  }
  flashDue = false;
  return rules.name();
}

void GameWhisper::startMistakeTicking()
{
  if (loggedIn) {
    startCodeRhythm(RHYTHM_SHORT_FAST_MS);
  } else {
    GameStory::startMistakeTicking();
  }
}

void GameWhisper::startCodeRhythm(uint16_t shortMs)
{
  context.buzzer.startRhythm(static_cast<uint16_t>(strtoul(wires.code(), nullptr, HEX_BASE)), shortMs);
}

bool GameWhisper::handlePage(ESP8266WebServer &server)
{
  if (web_page::isUri(server, PSTR("/"))) {
    sendPage(server, whisper_home_title, whisper_home_html);
    return true;
  }
  if (web_page::isUri(server, PSTR("/login"))) {
    handleLogin(server);
    return true;
  }
  if (loggedIn && web_page::isUri(server, PSTR("/listen"))) {
    sendPage(server, whisper_listen_title, whisper_listen_html);
    return true;
  }
  return false;
}

void GameWhisper::handleLogin(ESP8266WebServer &server)
{
  char user[PinRules::NAME_LENGTH + 2]; // one more, so that a text that is too long stays wrong
  char pin[PinRules::PIN_LENGTH + 2];
  // DYN-ALLOC-OK: server.arg() returns a core String; copied once into the bounded buffers and dropped.
  (void)strlcpy(user, server.arg("user").c_str(), sizeof(user)); // see above
  (void)strlcpy(pin, server.arg("pin").c_str(), sizeof(pin));    // DYN-ALLOC-OK: as the line above
  if (!rules.isName(user)) {
    sendPage(server, whisper_user_title, whisper_user_html);
    return;
  }
  if (!PinRules::isPinFormat(pin)) {
    sendPage(server, whisper_format_title, whisper_format_html);
    return;
  }
  const uint8_t matching = rules.matchingDigits(pin);
  lateClient = server.client(); // a second owner: the connection stays open when the web server lets it go
  lateClient.setNoDelay(true);  // the time the players measure must be that of the check
  lateSince = millis();
  lateMs = PinRules::checkMs(matching);
  lateIsRight = matching == PinRules::PIN_LENGTH;
}

/* END OF FILE */
