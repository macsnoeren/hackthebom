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
 * @file       : src/games/game1_wires/game_wires_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The web pages of game 1 (the wires) as PROGMEM raw string literals with inline CSS and SVG:
 *               index_html, admin_html (links to /code) and code_html (two string placeholders, for the SSID
 *               and the wire code, see web_page.hpp). Definitions, so include this file from one .cpp only. No external
 *               resources: the access point has no internet (.claude/rules/game-and-web.md).
 *               Also the texts of this game for the dashboard (wires_info_*, see GameInfo in game.hpp).
 * @date       : 24-12-2026
 * @version    : 1.1
 * @updates    : 20-02-2024 (MS): Initial code.
 *               27-03-2026 (MS): Improved code and documentation.
 *               23-12-2026 (MS): Split off from website.hpp, page text unchanged (plan 0002 step 3, ADR 0005).
 *               23-12-2026 (MS): Picture of the bomb replaced by an SVG.
 *               23-12-2026 (MS): New animated design, page text unchanged. Without indentation: every byte is flash.
 *               23-12-2026 (MS): Text under Dismantling rewritten.
 *               23-12-2026 (MS): Doxygen comments.
 *               23-12-2026 (MS): Texts for the dashboard (plan 0003 step 5, ADR 0007).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <Arduino.h>

/** @brief The page / of game 1. */
extern const char index_html[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>HTB</title>
<style>
body{margin:0;background:#120c0b;color:#e9dfd6;font:17px/1.6 system-ui,sans-serif}
main{max-width:720px;margin:auto;padding:28px 20px}
h1,h2{font-family:Impact,"Arial Narrow",sans-serif;font-weight:400;text-transform:uppercase;line-height:1;margin:0}
h1{font-size:clamp(38px,10vw,78px)}
h2{font-size:28px;margin-bottom:10px}
header{position:relative}
header:before{content:"";position:absolute;inset:0 -20px;background:radial-gradient(closest-side,#e5393588,#0000);animation:t 1s infinite}
header *{position:relative}
svg{display:block;width:100%}
svg:hover{animation:q .12s infinite}
.d{animation:t 1s infinite}
.s{stroke-dasharray:16 500;animation:s 2.4s linear infinite}
.s :nth-child(2n){animation:s 1.7s linear infinite}
.o{transform-box:fill-box;transform-origin:center;animation:o 1s ease-out infinite}
.b{position:relative;padding-left:76px}
.b:before,.b:after{content:"";position:absolute;left:8px;width:44px}
.b:before{top:0;bottom:0;background:linear-gradient(90deg,#6d4c41 4px,#0000 0 10px,#43a047 0 14px,#0000 0 20px,#fdd835 0 24px,#0000 0 30px,#fb8c00 0 34px,#0000 0 40px,#e53935 0)}
.b:after{height:90px;background:linear-gradient(#0000,#120c0b,#0000);animation:f 3s linear infinite}
section{padding:26px 0}
.w{background:#fdd835;color:#141010;margin:14px 0;padding:34px 22px 22px;position:relative}
.w:before{content:"";position:absolute;inset:0 0 auto;height:14px;background:repeating-linear-gradient(-45deg,#141010 0 14px,#fdd835 0 28px);background-size:39.6px 14px;animation:h 1s linear infinite}
footer{font-size:14px;color:#a89a90;padding:20px 0}
@keyframes t{50%{opacity:.35}}
@keyframes q{25%{transform:translate(2px,-1px)}75%{transform:translate(-2px,1px)}}
@keyframes s{from{stroke-dashoffset:16}to{stroke-dashoffset:-500}}
@keyframes o{from{transform:scale(1);opacity:.9}to{transform:scale(2.6);opacity:0}}
@keyframes f{from{top:0}to{top:calc(100% - 90px)}}
@keyframes h{to{background-position:39.6px 0}}
@media(prefers-reduced-motion:reduce){*,:before,:after{animation:none!important}}
</style>
</head>
<body>
<main>
<header>
<h1>Do it yourself bom!</h1>
<svg viewBox="10 92 810 250" role="img" aria-label="Bomb">
<defs>
<linearGradient id="r" x2="0" y2="1"><stop stop-color="#e53935"/><stop offset=".28" stop-color="#c62828"/><stop offset=".78" stop-color="#8e1b1b"/><stop offset="1" stop-color="#5c1010"/></linearGradient>
<path id="d" d="M6 2H24L21 6H9zM7 20H23L25 22 23 24H7L5 22zM6 42H24L21 38H9zM4 4 8 7 7 19 4 21 2 19zM26 4 28 19 26 21 23 19 22 7zM4 23 7 25 6 37 2 40V25zM26 23 28 25 26 40 22 37 23 25z"/>
</defs>
<g fill="url(#r)" stroke="#141414" stroke-width="3"><rect x="325" y="162" width="475" height="72" rx="14"/><rect x="325" y="234" width="475" height="72" rx="14"/><path fill="none" d="M786 162q14 36 0 72q14 36 0 72"/></g>
<g fill="none" stroke-width="4" stroke-linecap="round">
<g stroke="#6d4c41"><path id="a" d="M382 199C215 120 155 255 328 275"/></g>
<g stroke="#43a047"><path id="b" d="M382 170C175 112 175 152 412 178"/></g>
<g stroke="#fdd835"><path id="c" d="M382 179C180 118 180 160 412 184"/></g>
<g stroke="#fb8c00"><path id="e" d="M382 188C185 124 185 168 412 190"/></g>
<g stroke="#e53935"><path id="f" d="M382 197C190 130 190 176 412 196"/></g>
<path id="g" stroke="#f5f5f5" stroke-width="7" d="M335 258C250 258 40 185 35 222 30 258 230 320 315 280"/>
<g class="s" stroke="#fff"><use href="#a"/><use href="#b"/><use href="#c"/><use href="#e"/><use href="#f"/></g>
</g>
<path fill="#1e1e1e" stroke="#111" stroke-width="2" d="M380 163h32v42h-32z"/>
<path stroke="#d0d0d0" stroke-width="7" stroke-dasharray="4 6" d="M399 167v34"/>
<g fill="#f5f5f5" stroke="#141414" stroke-width="2.5"><path d="M333 247h28v20h-28zM361 244h52v26h-52zM312 270h25v18h-25zM337 267h75v25h-75zM339 247v7m6-7v7m6-7v7m-12 6v7m6-7v7m6-7v7M318 270v6m6-6v6m6-6v6m-12 6v6m6-6v6m6-6v6"/><path stroke="#757575" d="M354 279.500h20"/></g>
<g stroke="#141414" stroke-width="3.5"><path fill="#bb2424" d="M410 114h310v206H410z"/><path fill="#222" d="M410 114h88v206h-88zM712 114h8v206h-8z"/></g>
<path stroke="#ff6659" stroke-width="2" d="M500 118h211"/>
<path fill="#141414" stroke="#777" stroke-width="2" d="M528 132h176v56H528z"/>
<g fill="#d9e2ec"><use href="#d" x="536" y="138"/><use href="#d" x="576" y="138"/><use href="#d" x="624" y="138"/><use href="#d" x="664" y="138"/><path class="d" d="M614 151h6v6h-6zM614 163h6v6h-6z"/></g>
<circle class="o" cx="616" cy="208" r="20" fill="none" stroke="#fff" stroke-width="2"/>
<circle cx="616" cy="208" r="20" fill="#222" stroke="#111" stroke-width="3"/><circle cx="616" cy="208" r="3.2"/>
<path fill="#2b2b2b" stroke="#9e9e9e" stroke-width="3" d="M688 198h20v20h-20z"/><circle cx="698" cy="208" r="6.5" stroke="#666"/>
<path transform="translate(512 268)" fill="none" stroke="#f5f5f5" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round" d="M0 0V26M11 0V26M0 13H11M18 26 23.5 0 29 26M20 18H27M46 4.500C45 1.5 43 0 40.5 0 37 0 35 3 35 7V19C35 23 37 26 40.5 26 43 26 45 24.5 46 21.500M53 0V26M64 0 53.5 13.5 64.5 26M79 0H91M85 0V26M97 0V26M108 0V26M97 13H108M125 0H115V26H125M115 12.500H123M141 12H147.500C150.5 12 152 9 152 5.500S150.5 0 147.5 0H141V26H147.500C151 26 153 23.5 153 19S151.5 12 148 12M165.7 0C162 0 160 3 160 6V20C160 23 162 26 165.7 26S171.5 23 171.5 20V6C171.5 3 169 0 165.7 0M179 26V0L186 16 193 0V26"/>
</svg>
</header>
<div class="b">
<section>
<h2>Introduction</h2>
You have purchased your own do it your self bomb. Welcome to the web page which
hosted by your own bomb. Yes, it is an IoT bomb! You have followed the manual and now ready to configuere
and setup your bom. Time for action.
</section>
<section class="w">
<h2>Be careful</h2>
Pay attention. Do handle the bomb with care. Any movement can lead to a possible explosion.
Make sure you are in a calm and non-static environment.
Remember, it's essential to remain calm. Panic only leads to sweaty hands, and that helps no one!
</section>
<section>
<h2>Dismantling</h2>
Wait, what? You want to dismantle it? You are supposed to go for your target!
Dismantling a live bomb is extremely dangerous. It can be done, but it is very difficult.
So if you really have to, go for it. Just do not wait too long: the clock is ticking.
</section>
<footer>Copyright 2017 (c) htb.jmnl.nl</footer>
</div>
</main>
</body>
</html>
)rawliteral";

/** @brief The page /admin of game 1, with the link to /code. */
extern const char admin_html[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>HTB - Admin</title>
<style>
body{max-width:1000px;margin:auto;padding:28px 20px;background:#120c0b;color:#e9dfd6;font:16px/1.5 system-ui,sans-serif}
h1{font:400 clamp(38px,8vw,64px)/1 Impact,"Arial Narrow",sans-serif;text-transform:uppercase;margin:0 0 20px}
.w{display:flex;gap:18px;align-items:center;padding:34px 20px 20px;background:linear-gradient(#b71c1c,#8e1b1b);color:#fff;font-size:20px;font-weight:700;position:relative}
.w:before{content:"";position:absolute;inset:0 0 auto;height:14px;background:repeating-linear-gradient(-45deg,#141010 0 14px,#fdd835 0 28px);background-size:39.6px 14px;animation:h 1s linear infinite}
svg{flex:none;width:64px}
.l{animation:t 1s infinite}
table{border-collapse:collapse;margin-top:26px}
th{text-align:left;color:#fdd835}
th,td{padding:11px 14px 11px 0;border-bottom:1px solid #4a3530;vertical-align:top}
td:first-child{font-weight:700}
tr:hover td{background:#2a1a17}
a{color:#fdd835}
@keyframes t{50%{opacity:.25}}
@keyframes h{to{background-position:39.6px 0}}
@media(max-width:640px){th{display:none}td{display:block;border:0;padding:2px 0}td:first-child{padding-top:16px;color:#fdd835}td:last-child{padding-bottom:16px;border-bottom:1px solid #4a3530}td:nth-child(3):before{content:"Options/Range: "}td:last-child:before{content:"Default: "}}
@media(prefers-reduced-motion:reduce){*,:before,:after{animation:none!important}}
</style>
</head>
<body>
<h1>Admin page</h1>
<div class="w">
<svg viewBox="0 0 64 58" aria-hidden="true"><path fill="#fdd835" stroke="#fdd835" stroke-width="6" stroke-linejoin="round" d="M32 4 60 54H4z"/><path class="l" stroke="#141010" stroke-width="7" stroke-linecap="round" d="M32 20v16M32 47v0"/></svg>
<div>The bomb is live! Settings cannot be changed! Disable this admin page before using the bomb in a live situation.</div>
</div>
<table>
<tr><th>Parameter<th>Description<th>Options/Range<th>Default
<tr><td>Countdown Timer<td>Sets the countdown duration before the simulated detonation.<td>1 to 90 minutes<td>30 minutes
<tr><td>Beep Frequency<td>Determines the interval at which the device emits a beeping sound.<td>1 second to 30 seconds<td>1 seconds
<tr><td>LED Light Pattern<td>Configures the flashing pattern of the LED indicators.<td>Steady, Blinking, Pulsing, Random<td>Blinking
<tr><td>Wire Colors<td>Sets the color scheme for the device's wires for easy identification.<td>Red, Blue, Green; Yellow, Purple, Orange; Black, White, Gray<td>Red, Blue, Green
<tr><td>Activation Code<td>Specifies the code required to arm the device.<td>4-digit number<td>1234
<tr><td>Deactivation Code<td>Specifies the code required to disarm the device. It determines the order of the wires to pull or cut. Make sure it is password protected before using the bomb.<td>4-digit hex number<td><a href="/code">show secret code</a>
<tr><td>Sound Effects<td>Chooses the sound effect played by the device.<td>Beep, Buzz, Click, Custom sound (upload required)<td>Beep
<tr><td>Simulated Explosive Force<td>Displays the simulated explosive force level.<td>Low, Medium, High, Maximum<td>Medium
<tr><td>Error Messages<td>Customizes the error messages displayed during malfunction.<td>"Incorrect wire!", "Try again.", "Error detected."<td>"Incorrect wire!"
<tr><td>Display Brightness<td>Adjusts the brightness of the display screen.<td>1 (dim) to 10 (bright)<td>5
<tr><td>Temperature Sensor Sensitivity<td>Simulates the sensitivity of the device to temperature changes.<td>1 (low sensitivity) to 10 (high sensitivity)<td>5
<tr><td>Voice Activation<td>Enables or disables voice command functionality for arming or disarming.<td>On, Off<td>Off
<tr><td>Simulated GPS Location<td>Sets a simulated GPS location for the device.<td>Latitude and Longitude coordinates<td>0.0000, 0.0000
<tr><td>Random Event Generator<td>Adds random events during the countdown.<td>"Wire switch challenge", "Countdown speed doubled", "Bonus time added"<td>Off
</table>
</body>
</html>
)rawliteral";

/** @brief The page /code of game 1; two placeholders: the SSID and the wire code. */
extern const char code_html[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>HTB</title>
<style>
body{margin:0;min-height:100vh;display:grid;place-content:center;justify-items:center;text-align:center;background:radial-gradient(#4a1512,#120c0b 70vmin);color:#e9dfd6;font:18px/1.5 system-ui,sans-serif}
p{margin:12px 20px}
.c{position:relative;overflow:hidden;padding:0 .2em 0 .35em;background:#0a0707;border:6px solid #2b2322;color:#ff5a4d;font:700 clamp(64px,22vw,150px)/1.3 monospace;letter-spacing:.15em;text-shadow:0 0 .25em #e53935;animation:n .9s steps(1)}
.c:after{content:"";position:absolute;inset:0;background:linear-gradient(#0000,#ff5a4d55,#0000) 0 0/100% 40% no-repeat;animation:v 2.5s linear infinite}
@keyframes n{0%,30%,60%{opacity:.1}15%,45%{opacity:.8}}
@keyframes v{from{transform:translateY(-40%)}to{transform:translateY(100%)}}
@media(prefers-reduced-motion:reduce){*,:before,:after{animation:none!important}}
</style>
</head>
<body>
<p>The unique wire deactivation code for %s:</p>
<p class="c">%.4s</p>
</body>
</html>
)rawliteral";

/** @brief The address of the information page on the dashboard, see GameInfo. */
static const char wires_info_uri[] PROGMEM = "/games/wires";

/** @brief The name of the game on the dashboard, see GameInfo. */
static const char wires_info_title[] PROGMEM = "The wires";

/** @brief The line on the tile of the game, see GameInfo. */
static const char wires_info_summary[] PROGMEM = "Cyber Security minor, 4 to 6 people, about 50 minutes";

/** @brief The information page for the workshop leader, below the title, see GameInfo. Players can read it too. */
static const char wires_info_html[] PROGMEM = R"rawliteral(<dl>
<dt>For<dd>students of the Cyber Security minor
<dt>Group<dd>4 to 6 people
<dt>Time<dd>about 50 minutes
<dt>Prior knowledge<dd>comfortable with computers and Wi-Fi, and familiar with hexadecimal and binary numbers
<dt>You need<dd>the bomb, and a device with Wi-Fi for the group
</dl>
<h2>What it is</h2>
<p>Participants experience what it means to hack something as an ethical hacker. To defuse the bomb they have to pull out the five wires in the right order. You can give hints along the way if you like.</p>
)rawliteral";

/* END OF FILE */
