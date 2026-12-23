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
 * @file       : include/dashboard_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The texts of the pages of the bomb itself as PROGMEM literals. Every page is page_head, which holds the
 *               style they share, followed by a text of its own. Definitions, so include this file from one .cpp only
 *               (src/dashboard.cpp). No external resources: the access point has no internet
 *               (.claude/rules/game-and-web.md). Without indentation: every byte is flash.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code: the "not found" page (plan 0003 step 4, ADR 0007).
 *               23-12-2026 (MS): The dashboard and what the information pages share (plan 0003 step 5, ADR 0007).
 * @todo       :
 */
#include <Arduino.h>

/** @brief The start of every page of the bomb itself, up to and including the opening of the main element. */
static const char page_head[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>HTB</title>
<style>
body{margin:0;background:#120c0b;color:#e9dfd6;font:17px/1.6 system-ui,sans-serif}
main{max-width:720px;margin:auto;padding:28px 20px}
h1,h2,.g b{font:400 28px/1 Impact,"Arial Narrow",sans-serif;text-transform:uppercase;margin:0}
h1{font-size:clamp(38px,10vw,78px)}
h2{margin:38px 0 10px}
li{margin:8px 0}
dl{display:grid;grid-template-columns:auto 1fr;gap:8px 18px;border-left:8px solid #e53935;padding-left:18px}
dt{color:#fdd835}
dd{margin:0}
.g{counter-increment:g;display:grid;grid-template-columns:auto 1fr;gap:4px 20px;margin:14px 0;padding:18px 20px;background:linear-gradient(#d32f2f,#a31c1c);border:4px solid #141414;box-shadow:inset 0 2px #ff6659;color:#fff;text-decoration:none}
.g:before{content:counter(g);grid-row:1/3;align-self:center;padding:6px 16px;background:#0a0707;color:#ff5a4d;font:700 44px/1 monospace}
.g:hover,.g:focus-visible{border-color:#fdd835;outline:0}
svg{display:block;width:100%;margin:26px 0}
.d{animation:t 1s infinite}
.s{stroke-dasharray:16 500;animation:s 2.4s linear infinite}
.a{display:inline-block;background:#fdd835;color:#141010;font:28px/1 Impact,"Arial Narrow",sans-serif;text-transform:uppercase;text-decoration:none;padding:16px 24px;margin-top:10px}
.a:hover,.a:focus-visible{background:#fff;outline:0}
@keyframes t{50%{opacity:.35}}
@keyframes s{from{stroke-dashoffset:16}to{stroke-dashoffset:-500}}
@media(prefers-reduced-motion:reduce){*{animation:none!important}}
</style>
</head>
<body>
<main>
)rawliteral";

/** @brief The dashboard up to the tiles. The number of a tile is counted by the style, as the display counts. */
static const char dashboard_begin[] PROGMEM = R"rawliteral(<h1>Hack The Bom</h1>
<svg viewBox="0 0 560 190" role="img" aria-label="50:00">
<g fill="none" stroke-width="7" stroke-linecap="round">
<g stroke="#fdd835"><path id="a" d="M0 30C80 0 100 70 150 60"/></g>
<g stroke="#fb8c00"><path id="b" d="M410 60C460 40 470 100 560 70"/></g>
<g stroke="#e53935"><path id="c" d="M410 130C450 160 490 110 560 150"/></g>
<g stroke="#43a047"><path id="e" d="M0 150C60 170 90 110 150 130"/></g>
<g class="s" stroke="#fff"><use href="#a"/><use href="#b"/><use href="#c"/><use href="#e"/></g>
</g>
<path fill="#141414" stroke="#777" stroke-width="4" d="M150 25h260v140H150z"/>
<g fill="none" stroke="#ff5a4d" stroke-width="9" stroke-dasharray="32 4" stroke-dashoffset="-2">
<path d="M212 59H176V95H212V131H176"/>
<path id="o" d="M232 59h36v72h-36z"/>
<use href="#o" x="60"/><use href="#o" x="116"/>
</g>
<path class="d" fill="#ff5a4d" d="M275 77h10v10h-10zM275 103h10v10h-10z"/>
</svg>
<p><b>This bomb is fake and contains no explosives.</b> It is an escape room game for cyber security training.</p>
<h2>What is this?</h2>
<p>A group gets a bomb with a running clock and has to make it harmless before the time is up. They do that by investigating, sharing what they find and deciding together. Open a game below to read what it is about and who it is for.</p>
)rawliteral";

/** @brief The parts of a tile around the address, the title and the summary of a game. */
static const char tile_begin[] PROGMEM = "<a class=\"g\" href=\"";
static const char tile_title[] PROGMEM = "\"><b>";
static const char tile_summary[] PROGMEM = "</b><span>";
static const char tile_end[] PROGMEM = "</span></a>\n";

/** @brief The dashboard after the tiles: the short manual of the bomb (DESIGN.md section 3). */
static const char dashboard_end[] PROGMEM = R"rawliteral(<h2>How to start a game</h2>
<ol>
<li><b>Choose the game.</b> The display blinks and shows the number of the game. Press the big white button briefly for the next game. Hold it for two seconds to confirm.
<li><b>Set the time.</b> The clock is set to 50 minutes. Press briefly to add five minutes; after 95 it goes back to 0. Hold for two seconds to confirm.
<li><b>Start.</b> The display stops blinking. Press briefly when everyone is ready, and the clock starts.
</ol>
<h2>Good to know</h2>
<ul>
<li>This network disappears as soon as you confirm a game. Read the page of the game first.
<li>The bomb then starts the network of the game. Only one device can connect at a time, so keep yours off it while the group plays.
<li>To play again or choose another game, unplug the USB cable and plug it back in.
</ul>
</main>
</body>
</html>
)rawliteral";

/** @brief The information page of a game around its title. */
static const char info_begin[] PROGMEM = "<h1>";
static const char info_title_end[] PROGMEM = "</h1>\n";

/** @brief The end of the information page of every game: the story and the house rules, the same for all games. */
static const char info_end[] PROGMEM = R"rawliteral(<h2>The story you can tell</h2>
<p>&ldquo;A hacker has planted a bomb, and you have to save us by making it harmless. Use your hacking skills and start investigating. Think carefully, all of you together, about how you can find out more about this bomb!&rdquo;</p>
<h2>House rules</h2>
<ul>
<li>Do not take the bomb apart.
<li>Do not unplug the USB cable.
<li>Do not press the big white button.
<li>Be careful with the wires: the bomb could go off at any moment.
</ul>
<a class="a" href="/">Back to the start</a>
</main>
</body>
</html>
)rawliteral";

/**
 * @brief The "not found" page: the display shows 404 and one wire is loose.
 *
 * Seen by players: the loose wire is white, not one of the five wire colours on the page of game 1, so that it is not
 * taken for a hint.
 */
static const char not_found_html[] PROGMEM = R"rawliteral(<h1>Dead end!</h1>
<svg viewBox="0 0 560 190" role="img" aria-label="404">
<g fill="none" stroke-width="7" stroke-linecap="round">
<g stroke="#fdd835"><path id="a" d="M0 30C80 0 100 70 170 60"/></g>
<g stroke="#fb8c00"><path id="b" d="M390 60C460 40 470 100 560 70"/></g>
<g stroke="#e53935"><path id="c" d="M390 130C450 160 490 110 560 150"/></g>
<path stroke="#f5f5f5" d="M0 150C30 160 50 150 66 128M170 130C140 130 126 150 112 172"/>
<path stroke="#d98a4b" stroke-width="3" d="M66 128l4-14M66 128l12-10M112 172l-12 5M112 172l-3 13"/>
<g class="s" stroke="#fff"><use href="#a"/><use href="#b"/><use href="#c"/></g>
</g>
<path fill="#141414" stroke="#777" stroke-width="4" d="M170 25h220v140H170z"/>
<g class="d" fill="#ff5a4d" transform="translate(187 55) scale(1.8)">
<path id="f" d="M7 20H23L25 22 23 24H7L5 22zM4 4 8 7 7 19 4 21 2 19zM26 4 28 19 26 21 23 19 22 7zM26 23 28 25 26 40 22 37 23 25z"/>
<path d="M36 2H54L51 6H39zM36 42H54L51 38H39zM34 4 38 7 37 19 34 21 32 19zM56 4 58 19 56 21 53 19 52 7zM34 23 37 25 36 37 32 40V25zM56 23 58 25 56 40 52 37 53 25z" transform="translate(6)"/>
<use href="#f" x="73"/>
</g>
</svg>
<p>This page does not exist on this bomb.</p>
<a class="a" href="/">Back to the start</a>
</main>
</body>
</html>
)rawliteral";

/* END OF FILE */
