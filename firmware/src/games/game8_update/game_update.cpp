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
 * @file       : src/games/game8_update/game_update.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameUpdate, see src/games/game8_update/game_update.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game8_update/game_update.hpp>

#include <games/game8_update/game_update_pages.hpp>
#include <web_page.hpp>

namespace {

constexpr char HEX_DIGITS[] = "0123456789abcdef";
constexpr uint8_t HEX_DIGIT_BITS = 4;
constexpr uint8_t HEX_DIGIT_MASK = 0x0F;
constexpr uint8_t BYTES_PER_PART = 32; // a file is sent in parts of this many bytes

} // namespace

const GameInfo GameUpdate::INFO = {update_info_uri, update_info_title, update_info_summary, update_info_html};

GameUpdate::GameUpdate(const GameContext &context) : GameStory(context), settings(), accepted(false)
{
}

void GameUpdate::prepare()
{
  settings.start(randomBelow);
  accepted = false;
  Serial.printf_P(PSTR("Serial number: %08x\n"), static_cast<unsigned>(settings.serialNumber()));
}

bool GameUpdate::handlePage(ESP8266WebServer &server)
{
  if (web_page::isUri(server, PSTR("/"))) {
    if (accepted) {
      sendCodePage(server);
    } else {
      sendPage(server, update_home_title, update_home_html);
    }
    return true;
  }
  if (web_page::isUri(server, update_uri)) {
    if (server.hasArg("data")) { // DYN-ALLOC-OK: the core takes the name as String.
      handleUpdate(server);
    } else {
      sendUpdatePage(server, update_no_message);
    }
    return true;
  }
  return false;
}

void GameUpdate::handleUpdate(ESP8266WebServer &server)
{
  const String &data = server.arg("data"); // DYN-ALLOC-OK: a reference to the text that the core holds; no copy.
  PGM_P message = update_no_message;
  switch (data.length() > UPDATE_TEXT_MAX ? SettingsFile::Update::WRONG_LENGTH : settings.judge(data.c_str())) {
  case SettingsFile::Update::ACCEPTED:
    accepted = true;
    sendCodePage(server);
    return;
  case SettingsFile::Update::NO_CHANGE:
    message = update_no_change;
    break;
  case SettingsFile::Update::WRONG_LENGTH:
    message = update_wrong_length;
    break;
  case SettingsFile::Update::UNREADABLE:
    message = update_unreadable;
    break;
  case SettingsFile::Update::BAD_CHECKSUM:
    message = update_bad_checksum;
    break;
  case SettingsFile::Update::WRONG_SERIAL:
    message = update_wrong_serial;
    break;
  }
  sendUpdatePage(server, message);
}

void GameUpdate::sendUpdatePage(ESP8266WebServer &server, PGM_P message)
{
  beginPage(server, update_title);
  server.sendContent_P(message);
  server.sendContent_P(update_standard);
  sendEncrypted(server, false);
  server.sendContent_P(update_current);
  sendEncrypted(server, true);
  server.sendContent_P(update_form);
  endPage(server);
}

void GameUpdate::sendEncrypted(ESP8266WebServer &server, bool current)
{
  char part[2 * BYTES_PER_PART];
  uint8_t length = 0;
  for (uint8_t i = 0; i < SettingsFile::LENGTH; i++) {
    const uint8_t value = settings.encryptedByte(current, i);
    part[length] = HEX_DIGITS[value >> HEX_DIGIT_BITS];
    part[length + 1] = HEX_DIGITS[value & HEX_DIGIT_MASK];
    length = static_cast<uint8_t>(length + 2);
    if (length == sizeof(part) || i + 1 == SettingsFile::LENGTH) {
      server.sendContent(part, length);
      length = 0;
    }
  }
}

/* END OF FILE */
