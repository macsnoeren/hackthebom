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
 * @file       : src/games/game2_code/game_code_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The web page of game 2 (the web code) as a PROGMEM raw string literal with an inline SVG image:
 *               index_html_2, a bomb whose display is the form field that sends the `code` argument. Definitions,
 *               so include this file from one .cpp only. No external resources: the access point has no internet
 *               (.claude/rules/game-and-web.md).
 *               Also the texts of this game for the dashboard (code_info_*, see GameInfo in game.hpp).
 * @date       : 24-12-2026
 * @version    : 1.1
 * @updates    : 20-02-2024 (MS): Initial code.
 *               27-03-2026 (MS): Improved code and documentation.
 *               23-12-2026 (MS): Split off from website.hpp, page text unchanged (plan 0002 step 3, ADR 0005).
 *               23-12-2026 (MS): Picture of the bomb replaced by an SVG.
 *               23-12-2026 (MS): New animated design with a large code field on top, page text unchanged.
 *               23-12-2026 (MS): Doxygen comments.
 *               23-12-2026 (MS): Texts for the dashboard (plan 0003 step 5, ADR 0007).
 *               23-12-2026 (MS): The sparks on the wires are visible: the colour of a wire is on its group.
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <Arduino.h>

/** @brief The page / of game 2, with the form for the defuse code. */
extern const char index_html_2[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>HTB</title>
<style>
body{margin:0;background:#120c0b;color:#e9dfd6;font:17px/1.6 system-ui,sans-serif}
main{max-width:720px;margin:auto;padding:28px 20px}
h1,h2,label,button{font-family:Impact,"Arial Narrow",sans-serif;font-weight:400;text-transform:uppercase;line-height:1;margin:0}
h1{font-size:clamp(38px,10vw,78px);position:relative}
h2{font-size:28px;margin-bottom:10px}
form{position:relative;padding:0 9%;margin:0 0 34px}
form:before{content:"";position:absolute;inset:0 -20px;background:radial-gradient(closest-side,#e53935aa,#0000);animation:t 1s infinite}
form:after{content:"";position:absolute;inset:auto 0 26px;height:190px;border-radius:16px;background:linear-gradient(#e53935,#c62828 28%,#8e1b1b 78%,#5c1010 97%,#141414 0) 0 0/100% 50%}
svg{display:block;width:100%;position:relative;margin-bottom:-6px}
.s{stroke-dasharray:16 700;animation:s 2.4s linear infinite}
.s :nth-child(2n){animation:s 1.7s linear infinite}
.k{position:relative;z-index:1;padding:22px 6% 26px;text-align:center;background:linear-gradient(#d32f2f,#a31c1c);border:4px solid #141414;box-shadow:inset 0 2px #ff6659}
label{display:block;font-size:34px;color:#fff;margin-bottom:12px}
.c{position:relative;overflow:hidden;background:#0a0707;border:6px solid #2b2322}
.c:focus-within{border-color:#fdd835}
.c:after{content:"";position:absolute;inset:0;pointer-events:none;background:linear-gradient(#0000,#ff5a4d44,#0000) 0 0/100% 40% no-repeat;animation:v 2.5s linear infinite}
input{display:block;box-sizing:border-box;width:100%;padding:0 0 0 .1em;border:0;outline:0;border-radius:0;background:none;color:#ff5a4d;caret-color:#fdd835;text-align:center;font:700 clamp(52px,16vw,112px)/1.4 monospace;height:1.4em;letter-spacing:.1em;text-shadow:0 0 .25em #e53935}
button{width:100%;margin-top:18px;padding:16px;border:4px solid #141414;border-radius:0;background:#fdd835;color:#141010;font-size:34px;cursor:pointer}
button:hover,button:focus-visible{background:#fff;outline:0}
button:active{transform:translateY(3px)}
.b{position:relative;padding-left:76px}
.b:before,.b:after{content:"";position:absolute;left:8px;width:44px}
.b:before{top:0;bottom:0;background:linear-gradient(90deg,#6d4c41 4px,#0000 0 10px,#43a047 0 14px,#0000 0 20px,#fdd835 0 24px,#0000 0 30px,#fb8c00 0 34px,#0000 0 40px,#e53935 0)}
.b:after{height:90px;background:linear-gradient(#0000,#120c0b,#0000);animation:f 3s linear infinite}
section{padding:26px 0}
.w{background:#fdd835;color:#141010;margin:14px 0;padding:34px 22px 22px;position:relative}
.w:before{content:"";position:absolute;inset:0 0 auto;height:14px;background:repeating-linear-gradient(-45deg,#141010 0 14px,#fdd835 0 28px);background-size:39.6px 14px;animation:h 1s linear infinite}
footer{font-size:14px;color:#a89a90;padding:20px 0}
@keyframes t{50%{opacity:.35}}
@keyframes s{from{stroke-dashoffset:16}to{stroke-dashoffset:-700}}
@keyframes v{from{transform:translateY(-40%)}to{transform:translateY(100%)}}
@keyframes f{from{top:0}to{top:calc(100% - 90px)}}
@keyframes h{to{background-position:39.6px 0}}
@media(prefers-reduced-motion:reduce){*,:before,:after{animation:none!important}}
</style>
</head>
<body>
<main>
<h1>HACK THE BOM</h1>
<form method="GET">
<svg viewBox="0 0 560 120" fill="none" stroke-width="7" stroke-linecap="round" aria-hidden="true">
<g stroke="#6d4c41"><path id="a" d="M60 120C60 0 250 20 300 60S480 90 490 120"/></g>
<g stroke="#43a047"><path id="b" d="M90 120C80 40 200 -10 330 30S520 60 510 120"/></g>
<g stroke="#fdd835"><path id="c" d="M120 120C120 60 230 70 290 36S440 30 440 120"/></g>
<g stroke="#fb8c00"><path id="d" d="M150 120C130 20 300 0 350 50S400 90 410 120"/></g>
<g stroke="#e53935"><path id="e" d="M180 120C180 70 240 96 320 84S470 40 465 120"/></g>
<g class="s" stroke="#fff"><use href="#a"/><use href="#b"/><use href="#c"/><use href="#d"/><use href="#e"/></g>
</svg>
<div class="k">
<label for="i">CODE:</label>
<div class="c"><input id="i" type="text" name="code" autocomplete="off" autocapitalize="off" autocorrect="off" spellcheck="false" autofocus></div>
<button type="submit">Defuse!</button>
</div>
</form>
</main>
</body>
</html>
)rawliteral";

/** @brief The address of the information page on the dashboard, see GameInfo. */
static const char code_info_uri[] PROGMEM = "/games/code";

/** @brief The name of the game on the dashboard, see GameInfo. */
static const char code_info_title[] PROGMEM = "The code";

/** @brief The line on the tile of the game, see GameInfo. */
static const char code_info_summary[] PROGMEM = "First-year students, a group or a whole class, about 50 minutes";

/** @brief The information page for the workshop leader, below the title, see GameInfo. Players can read it too. */
static const char code_info_html[] PROGMEM = R"rawliteral(<dl>
<dt>For<dd>first-year students
<dt>Group<dd>one group, or a whole class with one bomb
<dt>Time<dd>about 50 minutes
<dt>Prior knowledge<dd>beginner in software development, able to read simple C# code
<dt>You need<dd>the bomb, a device with Wi-Fi and printouts of the C# code
</dl>
<h2>What it is</h2>
<p>Participants get C# code on paper. They run it by hand, without a computer, and work out together what comes out. That gives them what they need to get into the bomb and defuse it.</p>
<h2>With a whole class</h2>
<p>Show the web page of the bomb on the big screen, or open it on the device of a student, and fill in the code together.</p>
)rawliteral";

/* END OF FILE */
