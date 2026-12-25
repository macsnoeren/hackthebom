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
 * @file       : src/dashboard.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of the pages of the bomb itself, see include/dashboard.hpp.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code: the "not found" page (plan 0003 step 4, ADR 0007).
 *               23-12-2026 (MS): Dashboard and information pages (plan 0003 step 5, ADR 0007).
 *               23-12-2026 (MS): Takes the table of games (plan 0003 step 6).
 *               25-12-2026 (MS): The dashboard shows the picture of the bomb.
 * @todo       :
 */
#include <dashboard.hpp>

#include <bomb_picture.hpp>
#include <dashboard_pages.hpp>
#include <web_page.hpp>

namespace dashboard {

namespace {

constexpr int STATUS_OK = 200;
constexpr int STATUS_NOT_FOUND = 404;
constexpr uint8_t TILE_PARTS = 7;

// The parts of the tile of one game.
struct Tile {
  PGM_P parts[TILE_PARTS];
  explicit Tile(const GameInfo &info)
      : parts{tile_begin, info.uri, tile_title, info.title, tile_summary, info.summary, tile_end}
  {
  }
};

} // namespace

// The number of bytes of a list of PROGMEM texts.
template <size_t COUNT> static size_t lengthOf(PGM_P const (&parts)[COUNT])
{
  size_t length = 0;
  for (PGM_P part : parts) {
    length += strlen_P(part);
  }
  return length;
}

// Sends a list of PROGMEM texts from flash, without a copy in RAM.
template <size_t COUNT> static void sendParts(ESP8266WebServer &server, PGM_P const (&parts)[COUNT])
{
  for (PGM_P part : parts) {
    server.sendContent_P(part);
  }
}

// Begins an answer: the headers and the start that all pages share. `length` is that of everything that follows.
static void beginPage(ESP8266WebServer &server, int status, size_t length)
{
  // The same address can be another page once a game is chosen, so a browser may not keep this answer.
  server.sendHeader(F("Cache-Control"), F("no-store")); // DYN-ALLOC-OK: the core takes the header as String.
  server.setContentLength(strlen_P(page_head) + length);
  server.send_P(status, PSTR("text/html"), PSTR(""));
  server.sendContent_P(page_head);
}

// The dashboard: every tile is made from the GameInfo of its game. First the length of all parts, then the parts.
static void sendDashboard(ESP8266WebServer &server, const GameEntry games[], uint8_t count)
{
  PGM_P const top[] = {dashboard_begin, bomb_picture, dashboard_intro};
  size_t length = lengthOf(top) + strlen_P(dashboard_end);
  for (uint8_t i = 0; i < count; i++) {
    length += lengthOf(Tile(*games[i].info).parts);
  }

  beginPage(server, STATUS_OK, length);
  sendParts(server, top);
  for (uint8_t i = 0; i < count; i++) {
    sendParts(server, Tile(*games[i].info).parts);
  }
  server.sendContent_P(dashboard_end);
}

// The information page of one game.
static void sendInfo(ESP8266WebServer &server, const GameInfo &info)
{
  PGM_P const parts[] = {info_begin, info.title, info_title_end, info.page, info_end};
  beginPage(server, STATUS_OK, lengthOf(parts));
  sendParts(server, parts);
}

bool handleWeb(ESP8266WebServer &server, const GameEntry games[], uint8_t count)
{
  if (web_page::isUri(server, PSTR("/"))) {
    sendDashboard(server, games, count);
    return true;
  }
  for (uint8_t i = 0; i < count; i++) {
    if (web_page::isUri(server, games[i].info->uri)) {
      sendInfo(server, *games[i].info);
      return true;
    }
  }
  return false;
}

void sendNotFound(ESP8266WebServer &server)
{
  beginPage(server, STATUS_NOT_FOUND, strlen_P(not_found_html));
  server.sendContent_P(not_found_html);
}

} // namespace dashboard

/* END OF FILE */
