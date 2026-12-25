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
 * @file       : src/games/game6_whisper/game_whisper_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The pages of game 6 (the bomb that talks too much) and its texts for the dashboard. Included by
 *               game_whisper.cpp only.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <Arduino.h>

/** @brief The page / of game 6, with the login. */
static const char whisper_home_title[] PROGMEM = "Watertight";
static const char whisper_home_html[] PROGMEM = R"rawliteral(<p>My maker says that nobody gets past this login. The software has been checked three times and there is not a single hole in it.</p>
<form method="post" action="/login">
<label>User<input name="user" maxlength="4" autocomplete="off" autofocus></label>
<label>PIN, six digits<input name="pin" inputmode="numeric" maxlength="6" autocomplete="off"></label>
<button>Log in</button>
</form>
<p>Between you and me: he only looked at the software. I cannot keep a secret for five seconds. And I am very honest: when you are on the right track, I need more time to think about it.</p>
)rawliteral";
static const char whisper_user_title[] PROGMEM = "Unknown user";
static const char whisper_user_html[] PROGMEM = "<p>I do not know anybody with that name.</p>\n<p><a href=\"/\">Back</a></p>\n";
static const char whisper_format_title[] PROGMEM = "That is not a PIN";
static const char whisper_format_html[] PROGMEM = "<p>A PIN has exactly six digits.</p>\n<p><a href=\"/\">Back</a></p>\n";

/** @brief The page for somebody who is logged in. */
static const char whisper_listen_title[] PROGMEM = "Listen";
static const char whisper_listen_html[] PROGMEM = R"rawliteral(<p>You are in. You will not find the code on a page, because pages can be read by anybody.</p>
<p>So stop typing, be quiet all of you, and listen carefully. Short is nothing, long is something.</p>
)rawliteral";

/**
 * @brief The two late answers, complete with their headers: the web server does not send them.
 *
 * With their length, so the client knows at once that the answer is complete: the web server can keep the connection open
 * for two more seconds, and that would hide the time that the PIN check took.
 */
static const char whisper_late_wrong[] PROGMEM =
    "HTTP/1.1 403 Forbidden\r\nContent-Type: text/html\r\nContent-Length: 168\r\nCache-Control: no-store\r\n"
    "Connection: close\r\n\r\n";
static const char whisper_late_wrong_body[] PROGMEM =
    "<!DOCTYPE html><title>HTB</title><body style=\"background:#120c0b;color:#e9dfd6;font:17px system-ui\">"
    "<h1>Wrong PIN</h1><p><a style=\"color:#fdd835\" href=\"/\">Back</a></p>\n";
static_assert(sizeof(whisper_late_wrong_body) - 1 == 168, "the Content-Length above is the length of this body");
static const char whisper_late_right[] PROGMEM =
    "HTTP/1.1 303 See Other\r\nLocation: /listen\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";

/** @brief The address, the name and the line on the tile of the game for the dashboard, see GameInfo. */
static const char whisper_info_uri[] PROGMEM = "/games/whisper";
static const char whisper_info_title[] PROGMEM = "The bomb that talks too much";
static const char whisper_info_summary[] PROGMEM = "Cyber Security minor, 4 to 6 people, about 50 minutes";

/** @brief The information page for the workshop leader, below the title, see GameInfo. Players can read it too. */
static const char whisper_info_html[] PROGMEM = R"rawliteral(<dl>
<dt>For<dd>students of the Cyber Security minor
<dt>Group<dd>4 to 6 people
<dt>Time<dd>about 50 minutes
<dt>Prior knowledge<dd>they can write a small program that sends web requests, and know binary and hexadecimal numbers
<dt>You need<dd>the bomb, a laptop with Wi-Fi for the group, and phones that can film in slow motion and record sound. The game needs a quiet room
</dl>
<h2>What it is</h2>
<p>The software of this bomb has no holes, but the bomb itself gives a lot away. Participants use their eyes, their ears and a stopwatch. In the end they have to pull out the five wires in the right order.</p>
)rawliteral";

/* END OF FILE */
