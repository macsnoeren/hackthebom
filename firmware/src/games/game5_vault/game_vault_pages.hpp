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
 * @file       : src/games/game5_vault/game_vault_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The pages of game 5 (Erik's memory) and its texts for the dashboard. Included by game_vault.cpp only.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <Arduino.h>

/** @brief The page / of game 5, with the login. */
static const char vault_home_title[] PROGMEM = "Erik's vault";
static const char vault_login_form[] PROGMEM = R"rawliteral(<p>Erik is gone and nobody knows where he is. The deactivation code is in his vault.</p>
<form method="post" action="/login">
<label>User<input value="erik" disabled></label>
<label>Password<input name="password" type="password" maxlength="15" autofocus></label>
<button>Log in</button>
</form>
<p>Erik on this page: &ldquo;I can always remember my password. It is something I love and a year I will never forget.&rdquo; More about the maker of this bomb: htb.jmnl.nl</p>
<!-- to do: ask the search engines to stay out of the backup. Done, see robots.txt -->
)rawliteral";
static const char vault_login_wrong[] PROGMEM = "<p><b>Wrong password.</b> The login is closed for ten seconds.</p>\n";
static const char vault_login_locked[] PROGMEM = "<p><b>The login is closed.</b> Wait ten seconds.</p>\n";

/** @brief The file /robots.txt, which gives the backup away. */
static const char vault_robots[] PROGMEM = "User-agent: *\nDisallow: /backup/users.txt\n";

/** @brief The backup around the salt and the hash. */
static const char vault_backup_begin[] PROGMEM = "# vault users, backup\n# user:salt:sha256(salt + password)\nerik:";
static const char vault_backup_separator[] PROGMEM = ":";
static const char vault_backup_end[] PROGMEM = "\n";

/** @brief The page of the vault around the used numbers. */
static const char vault_title[] PROGMEM = "The vault";
static const char vault_numbers_begin[] PROGMEM = R"rawliteral(<p>Welcome back, Erik. The vault takes a new random number every time. It has used these, oldest first:</p>
<pre>)rawliteral";
static const char vault_numbers_end[] PROGMEM = R"rawliteral(</pre>
<p>Note to myself: the next number = (a &times; the previous number + c) mod 65537. I never write a and c down, so nobody can know what comes next.</p>
<form method="post" action="/vault">
<label>The next number<input name="number" inputmode="numeric" maxlength="5" autofocus></label>
<button>Open</button>
</form>
<p>After three wrong numbers the vault stays closed for a minute.</p>
)rawliteral";
static const char vault_no_message[] PROGMEM = "";
static const char vault_number_wrong[] PROGMEM = "<p><b>Wrong number.</b></p>\n";
static const char vault_number_locked[] PROGMEM = "<p><b>The vault is closed.</b> Wait a minute.</p>\n";

/** @brief The address, the name and the line on the tile of the game for the dashboard, see GameInfo. */
static const char vault_info_uri[] PROGMEM = "/games/vault";
static const char vault_info_title[] PROGMEM = "Erik's memory";
static const char vault_info_summary[] PROGMEM = "Cyber Security minor, 4 to 6 people, about 50 minutes";

/** @brief The information page for the workshop leader, below the title, see GameInfo. Players can read it too. */
static const char vault_info_html[] PROGMEM = R"rawliteral(<dl>
<dt>For<dd>students of the Cyber Security minor
<dt>Group<dd>4 to 6 people
<dt>Time<dd>about 50 minutes
<dt>Prior knowledge<dd>they know what a hash is and can write a small program
<dt>You need<dd>the bomb, a laptop with Wi-Fi for the group and a second device with internet for the manual. Install the tools beforehand: the network of the bomb has no internet
</dl>
<h2>What it is</h2>
<p>The maker of the bomb has disappeared and the code is in his vault. Participants find out how he thinks, and that people and computers are both easier to predict than they look. In the end they have to pull out the five wires in the right order.</p>
)rawliteral";

/* END OF FILE */
