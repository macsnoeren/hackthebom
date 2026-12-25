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
 * @file       : src/games/game_story.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameStory, see src/games/game_story.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game_story.hpp>

namespace {

const char page_begin[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>HTB</title>
<style>
body{margin:0;background:#120c0b;color:#e9dfd6;font:17px/1.6 system-ui,sans-serif}
main{max-width:720px;margin:auto;padding:28px 20px;border-left:8px solid #e53935}
h1{font:400 clamp(34px,9vw,64px)/1 Impact,"Arial Narrow",sans-serif;text-transform:uppercase;margin:0 0 22px}
a{color:#fdd835}
code,pre,input,textarea{font:16px/1.5 monospace;background:#0a0707;color:#ff5a4d}
code{padding:2px 6px}
pre{padding:14px;white-space:pre-wrap;word-break:break-all}
input,textarea{box-sizing:border-box;width:100%;border:2px solid #4a3530;padding:10px;margin:4px 0 14px}
button{background:#fdd835;color:#141010;border:0;padding:12px 24px;font:700 17px system-ui,sans-serif}
table{border-collapse:collapse}
td{padding:6px 24px 6px 0;border-bottom:1px solid #4a3530}
.c{color:#ff5a4d;font:700 clamp(64px,20vw,130px)/1.3 monospace;letter-spacing:.12em;margin:0}
</style>
</head>
<body>
<main>
<h1>)rawliteral";
const char page_title_end[] PROGMEM = "</h1>\n";
const char page_end[] PROGMEM = "</main>\n</body>\n</html>\n";

const char waiting_title[] PROGMEM = "Not yet";
const char waiting_body[] PROGMEM = "<p>The clock is not running yet. Reload this page after the start.</p>\n";

const char code_title[] PROGMEM = "Deactivation code";
const char code_begin[] PROGMEM = "<p>The wire deactivation code of this bomb:</p>\n<p class=\"c\">";
const char code_end[] PROGMEM = "</p>\n<p>The manual tells which wires it stands for: htb.jmnl.nl</p>\n";

constexpr int STATUS_OK = 200;

} // namespace

GameStory::GameStory(const GameContext &context) : GameWires(context), started(false)
{
}

void GameStory::start()
{
  GameWires::start();
  prepare();
  started = true;
}

bool GameStory::handleWeb(ESP8266WebServer &server)
{
  if (!started) {
    sendPage(server, waiting_title, waiting_body);
    return true;
  }
  return handlePage(server);
}

uint32_t GameStory::randomBelow(uint32_t upperExclusive)
{
  return static_cast<uint32_t>(random(static_cast<long>(upperExclusive)));
}

void GameStory::beginPage(ESP8266WebServer &server, PGM_P title)
{
  server.sendHeader(F("Cache-Control"), F("no-store")); // DYN-ALLOC-OK: the core takes the header as String.
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);      // sent in parts, so there is no copy of a page in RAM
  server.send_P(STATUS_OK, PSTR("text/html"), PSTR(""));
  server.sendContent_P(page_begin);
  server.sendContent_P(title);
  server.sendContent_P(page_title_end);
}

void GameStory::endPage(ESP8266WebServer &server)
{
  server.sendContent_P(page_end); // the core ends the answer when the handler returns
}

void GameStory::sendPage(ESP8266WebServer &server, PGM_P title, PGM_P body)
{
  beginPage(server, title);
  server.sendContent_P(body);
  endPage(server);
}

void GameStory::sendCodePage(ESP8266WebServer &server)
{
  beginPage(server, code_title);
  server.sendContent_P(code_begin);
  server.sendContent(wires.code(), strlen(wires.code()));
  server.sendContent_P(code_end);
  endPage(server);
}

/* END OF FILE */
