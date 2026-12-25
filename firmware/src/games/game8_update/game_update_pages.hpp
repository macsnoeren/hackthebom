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
 * @file       : src/games/game8_update/game_update_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The pages of game 8 (the forged update) and its texts for the dashboard. Included by game_update.cpp
 *               only.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <Arduino.h>

/** @brief The page / of game 8. */
static const char update_home_title[] PROGMEM = "Settings";
static const char update_home_html[] PROGMEM = R"rawliteral(<table>
<tr><td>Firmware<td><code>0.9</code>
<tr><td>Sound<td><code>on</code>
<tr><td>Show code<td><code>off</code>
</table>
<p>The settings cannot be changed here. Only the manufacturer can do that, with an encrypted settings file on the update page. That page is not mentioned anywhere, so we do not have to protect it.</p>
<p>Firmware, standard settings and manual: htb.jmnl.nl</p>
)rawliteral";

/**
 * @brief The address of the hidden update page. It is also in htdocs/downloads/htb-firmware-0.9.bin, where the players
 *        find it: a change here is a change there.
 */
static const char update_uri[] PROGMEM = "/fw/7c41/update";

/** @brief The update page around the two files in hex. */
static const char update_title[] PROGMEM = "Settings update";
static const char update_standard[] PROGMEM = "<p><b>default.cfg.enc</b>, the standard settings of every bomb:</p>\n<pre>";
static const char update_current[] PROGMEM = "</pre>\n<p><b>current.cfg.enc</b>, the settings of this bomb:</p>\n<pre>";
static const char update_form[] PROGMEM = R"rawliteral(</pre>
<form method="post">
<label>New settings file, encrypted, in hex<textarea name="data" rows="6"></textarea></label>
<button>Update</button>
</form>
)rawliteral";

/** @brief The answers to an update. */
static const char update_no_message[] PROGMEM = "";
static const char update_no_change[] PROGMEM = "<p><b>Update accepted.</b> The code stays hidden: show_code=0.</p>\n";
static const char update_wrong_length[] PROGMEM = "<p><b>Update refused:</b> a settings file is 105 bytes, so 210 hex characters.</p>\n";
static const char update_unreadable[] PROGMEM = "<p><b>Update refused:</b> not a settings file after decryption.</p>\n";
static const char update_bad_checksum[] PROGMEM = "<p><b>Update refused:</b> the checksum (crc32) is not right.</p>\n";
static const char update_wrong_serial[] PROGMEM = "<p><b>Update refused:</b> this file is for a bomb with another serial number.</p>\n";

/** @brief The address, the name and the line on the tile of the game for the dashboard, see GameInfo. */
static const char update_info_uri[] PROGMEM = "/games/update";
static const char update_info_title[] PROGMEM = "The forged update";
static const char update_info_summary[] PROGMEM = "Cyber Security minor, advanced, 4 to 6 people, about 50 minutes";

/** @brief The information page for the workshop leader, below the title, see GameInfo. Players can read it too. */
static const char update_info_html[] PROGMEM = R"rawliteral(<dl>
<dt>For<dd>students of the Cyber Security minor who want a challenge
<dt>Group<dd>4 to 6 people
<dt>Time<dd>about 50 minutes
<dt>Prior knowledge<dd>they can write a small program that works with bytes, and know what encryption and a checksum are
<dt>You need<dd>the bomb, a laptop with Wi-Fi for the group and a second device with internet for the manual. Install the tools beforehand: the network of the bomb has no internet
</dl>
<h2>What it is</h2>
<p>The bomb accepts new settings, but only from its manufacturer. Participants find out how the bomb decides who that is. In the end they have to pull out the five wires in the right order.</p>
)rawliteral";

/* END OF FILE */
