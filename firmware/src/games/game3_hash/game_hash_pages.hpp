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
 * @file       : src/games/game3_hash/game_hash_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The web page /code of game 3 (the hashed wire code) as a PROGMEM raw string literal; its other pages
 *               are those of game 1. Two string placeholders, for the SSID and the hash, see web_page.hpp.
 *               Definitions, so include this file from one .cpp only (src/games/game3_hash/game_hash.cpp). No external
 *               resources: the access point has no internet (.claude/rules/game-and-web.md). Without indentation:
 *               every byte is flash.
 *               Also the texts of this game for the dashboard (hash_info_*, see GameInfo in game.hpp).
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code (plan 0004 step 1, ADR 0008).
 *               23-12-2026 (MS): Texts for the dashboard (plan 0004 step 2, ADR 0008).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <Arduino.h>

/**
 * @brief The page /code of game 3; two placeholders: the SSID and the hash of the wire code.
 *
 * It tells nothing about the hash, by design (ADR 0008): how it is made is in the manual on the website.
 */
static const char code_hash_html[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>HTB</title>
<style>
body{margin:0;min-height:100vh;display:grid;place-content:center;justify-items:center;text-align:center;background:radial-gradient(#4a1512,#120c0b 70vmin);color:#e9dfd6;font:18px/1.5 system-ui,sans-serif}
p{margin:12px 20px}
.c{width:16ch;padding:.4em .6em;background:#0a0707;border:6px solid #2b2322;color:#ff5a4d;font:700 clamp(22px,6.5vw,44px)/1.4 monospace;word-break:break-all;text-shadow:0 0 .25em #e53935;animation:n .9s steps(1)}
@keyframes n{0%,30%,60%{opacity:.1}15%,45%{opacity:.8}}
@media(prefers-reduced-motion:reduce){*{animation:none!important}}
</style>
</head>
<body>
<p>The unique wire deactivation code for %s:</p>
<p class="c">%s</p>
</body>
</html>
)rawliteral";

/** @brief The address of the information page on the dashboard, see GameInfo. */
static const char hash_info_uri[] PROGMEM = "/games/hash";

/** @brief The name of the game on the dashboard, see GameInfo. */
static const char hash_info_title[] PROGMEM = "The hash";

/** @brief The line on the tile of the game, see GameInfo. */
static const char hash_info_summary[] PROGMEM = "Cyber Security minor, 4 to 6 people, about 50 minutes";

/** @brief The information page for the workshop leader, below the title, see GameInfo. Players can read it too. */
static const char hash_info_html[] PROGMEM = R"rawliteral(<dl>
<dt>For<dd>students of the Cyber Security minor
<dt>Group<dd>4 to 6 people
<dt>Time<dd>about 50 minutes
<dt>Prior knowledge<dd>as for The wires, and they know what a hash is and can write a small program or use a cracking tool
<dt>You need<dd>the bomb, and a laptop with Wi-Fi for the group. Install the tools beforehand: the network of the bomb has no internet
</dl>
<h2>What it is</h2>
<p>A harder version of The wires. To defuse the bomb participants again have to pull out the five wires in the right order, but this time they have to crack a hash first. You can give hints along the way if you like.</p>
)rawliteral";

/* END OF FILE */
