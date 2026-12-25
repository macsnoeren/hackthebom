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
 * @file       : src/games/game7_factory/game_factory_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The page of game 7 (the factory under pressure) and its texts for the dashboard. Included by
 *               game_factory.cpp only.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <Arduino.h>

/** @brief The page / of game 7 around the values of the plant. */
static const char factory_title[] PROGMEM = "Reactor 3";
static const char factory_begin[] PROGMEM = R"rawliteral(<meta http-equiv="refresh" content="3">
<p>This bomb is part of the control system of a chemical plant. The operators use Modbus/TCP; this page is only for looking.</p>
<table>
)rawliteral";
static const char factory_pressure[] PROGMEM = "<tr><td>Pressure<td><code>%u kPa</code>\n";
static const char factory_temperature[] PROGMEM = "<tr><td>Temperature<td><code>%u &deg;C</code>\n";
static const char factory_maintenance_off[] PROGMEM = "<tr><td>Maintenance mode<td><code>off</code>\n";
static const char factory_maintenance_on[] PROGMEM = "<tr><td>Maintenance mode<td><code>on</code>\n";
static const char factory_trips[] PROGMEM = "<tr><td>Safety trips<td><code>%u</code>\n";
static const char factory_end[] PROGMEM = R"rawliteral(</table>
<p><b>The controller only gives the deactivation code in maintenance mode.</b></p>
<p>Warning: maintenance mode is allowed below 100 kPa. Whoever switches it on at a higher pressure trips the safety system. The plant then starts again and that costs you <b>five minutes</b>.</p>
<p>The register table of this controller is in the manual: htb.jmnl.nl</p>
)rawliteral";

/** @brief The address, the name and the line on the tile of the game for the dashboard, see GameInfo. */
static const char factory_info_uri[] PROGMEM = "/games/factory";
static const char factory_info_title[] PROGMEM = "The factory under pressure";
static const char factory_info_summary[] PROGMEM = "Cyber Security minor, 4 to 6 people, about 50 minutes";

/** @brief The information page for the workshop leader, below the title, see GameInfo. Players can read it too. */
static const char factory_info_html[] PROGMEM = R"rawliteral(<dl>
<dt>For<dd>students of the Cyber Security minor, or of a course with industrial automation
<dt>Group<dd>4 to 6 people
<dt>Time<dd>about 50 minutes
<dt>Prior knowledge<dd>they can use a command line or write a small program, and know binary and hexadecimal numbers
<dt>You need<dd>the bomb, a laptop with Wi-Fi for the group and a second device with internet for the manual. Install the tools beforehand: the network of the bomb has no internet. For this game: a Modbus tool or library
</dl>
<h2>What it is</h2>
<p>The bomb is connected to a chemical plant. Participants take over an industrial controller, and learn that in a factory you have to think before you switch something. In the end they have to pull out the five wires in the right order.</p>
)rawliteral";

/* END OF FILE */
