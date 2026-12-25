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
 * @file       : src/games/game4_technician/game_technician_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The pages and the console texts of game 4 (the sloppy technician) and its texts for the dashboard.
 *               Included by game_technician.cpp only.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <Arduino.h>

/** @brief The page / of game 4. */
static const char technician_home_title[] PROGMEM = "Service unit";
static const char technician_home_html[] PROGMEM = R"rawliteral(<p>This bomb is under maintenance. It is serviced over the network.</p>
<p>Note from the technician: &ldquo;Took this one over from Erik last week. Everything still runs on the factory settings, and that works fine, so I left it that way. If you need me, you know how to reach the service console. Not with a browser, of course.&rdquo;</p>
<p>The manual of this model: htb.jmnl.nl</p>
)rawliteral";

/** @brief The texts of the console. */
static const char console_login[] PROGMEM = "login: ";
static const char console_password[] PROGMEM = "password: ";
static const char console_prompt[] PROGMEM = "service> ";
static const char console_banner[] PROGMEM = "\r\nHTB service console 2.3\r\nAuthorised technicians only.\r\n\r\n";
static const char console_denied[] PROGMEM = "Login incorrect.\r\n";
static const char console_hang_up[] PROGMEM = "Login incorrect. Goodbye.\r\n";
static const char console_welcome[] PROGMEM = "Welcome. Type help for the commands.\r\n";
static const char console_help[] PROGMEM = "help     this list\r\nstatus   state of the unit\r\n"
                                           "reports  maintenance reports\r\nexit     close the connection\r\n";
static const char console_status[] PROGMEM = "clock      running\r\nwires      armed\r\npassword   factory default\r\n"
                                             "web panel  on\r\n";
static const char console_reports_begin[] PROGMEM = "number  subject\r\n";
static const char console_reports_end[] PROGMEM = "5 of 6 reports shown.\r\n"
                                                  "Read a report: http://192.168.4.1/report?id=<number>\r\n";
static const char console_unknown[] PROGMEM = "Unknown command.\r\n";
static const char console_logout[] PROGMEM = "Goodbye.\r\n";

/** @brief The reports in the order of their numbers, without the hidden one: subject and text. */
struct TechnicianReport {
  PGM_P subject;
  PGM_P text;
};
static const char report_subject_1[] PROGMEM = "Takeover from Erik";
static const char report_text_1[] PROGMEM = "<p>Unit taken over from Erik. Got a box of cables, a cold cup of coffee and the advice to read the manual. Will do that later.</p>\n";
static const char report_subject_2[] PROGMEM = "Buzzer too loud";
static const char report_text_2[] PROGMEM = "<p>Complaint from the neighbours about the ticking. Checked the buzzer: it is as loud as it should be. Gave the neighbours earplugs.</p>\n";
static const char report_subject_3[] PROGMEM = "Display cleaned";
static const char report_text_3[] PROGMEM = "<p>Removed fingerprints from the display. They were all mine.</p>\n";
static const char report_subject_4[] PROGMEM = "Wires checked";
static const char report_text_4[] PROGMEM = "<p>All five wires are in place. Counted them twice. Also counted from the other side, and then the first one is suddenly the last one.</p>\n";
static const char report_subject_5[] PROGMEM = "List of reports tidied up";
static const char report_text_5[] PROGMEM = "<p>One report should not be read by everybody. Took it out of the list, so nobody can find it now.</p>\n";
static const TechnicianReport technician_reports[] = {{report_subject_1, report_text_1},
                                                      {report_subject_2, report_text_2},
                                                      {report_subject_3, report_text_3},
                                                      {report_subject_4, report_text_4},
                                                      {report_subject_5, report_text_5}};

/** @brief The report that is not in the list. */
static const char hidden_subject[] PROGMEM = "INTERNAL: web panel";
static const char hidden_text[] PROGMEM = R"rawliteral(<p>The deactivation code is on the web panel now: <a href="/panel">/panel</a>. Only an <b>admin</b> gets to see it, a guest does not.</p>
<p>The panel does not have to look up who you are: your own browser remembers your role in the cookie <code>session</code>. Saves the bomb a lot of work. It is even encoded, so nobody can read it.</p>
)rawliteral";

/** @brief The page of a report around its number, subject and text. */
static const char report_title[] PROGMEM = "Maintenance report";
static const char report_begin[] PROGMEM = "<p><code>";
static const char report_subject_begin[] PROGMEM = "</code> <b>";
static const char report_subject_end[] PROGMEM = "</b></p>\n";
static const char report_missing[] PROGMEM = "<p>There is no report with this number.</p>\n";

/** @brief The panel for somebody who is not an administrator. */
static const char panel_title[] PROGMEM = "Web panel";
static const char panel_refused[] PROGMEM = R"rawliteral(<p>You are signed in as <b>technician</b> with the role <b>guest</b>.</p>
<p>Only the role <b>admin</b> may see the deactivation code.</p>
)rawliteral";

/** @brief The address, the name and the line on the tile of the game for the dashboard, see GameInfo. */
static const char technician_info_uri[] PROGMEM = "/games/technician";
static const char technician_info_title[] PROGMEM = "The sloppy technician";
static const char technician_info_summary[] PROGMEM = "Beginners, 4 to 6 people, about 50 minutes";

/** @brief The information page for the workshop leader, below the title, see GameInfo. Players can read it too. */
static const char technician_info_html[] PROGMEM = R"rawliteral(<dl>
<dt>For<dd>students who start with ethical hacking
<dt>Group<dd>4 to 6 people
<dt>Time<dd>about 50 minutes
<dt>Prior knowledge<dd>comfortable with computers and Wi-Fi; the first steps on a command line help
<dt>You need<dd>the bomb, a laptop with Wi-Fi for the group and a second device with internet for the manual. Install the tools beforehand: the network of the bomb has no internet
</dl>
<h2>What it is</h2>
<p>A technician took over the bomb and left everything on the factory settings. Participants look around on a small network and find out what a few careless choices lead to. In the end they have to pull out the five wires in the right order.</p>
)rawliteral";

/* END OF FILE */
