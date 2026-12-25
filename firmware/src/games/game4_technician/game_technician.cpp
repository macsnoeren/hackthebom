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
 * @file       : src/games/game4_technician/game_technician.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameTechnician, see src/games/game4_technician/game_technician.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game4_technician/game_technician.hpp>

#include <games/game4_technician/game_technician_pages.hpp>
#include <web_page.hpp>

namespace {

constexpr uint8_t NUMBER_SIZE = 6; // a report number as text, with the closing zero
constexpr uint8_t LISTED_REPORTS = sizeof(technician_reports) / sizeof(technician_reports[0]);
constexpr char FIRST_PRINTABLE = ' ';
constexpr char LAST_PRINTABLE = '~';
constexpr uint8_t BYTES_PER_RUN = 64; // so one iteration of loop() stays short

static_assert(LISTED_REPORTS == ServiceRules::REPORT_COUNT - 1, "a text for every report but the hidden one");

} // namespace

const GameInfo GameTechnician::INFO = {technician_info_uri, technician_info_title, technician_info_summary,
                                       technician_info_html};

GameTechnician::GameTechnician(const GameContext &context)
    : GameStory(context), rules(), consoleServer(CONSOLE_PORT), console(), consoleActiveAt(0), lineLength(0), line{}
{
}

void GameTechnician::prepare()
{
  rules.start(randomBelow);
  for (uint8_t i = 0; i < ServiceRules::REPORT_COUNT; i++) {
    if (rules.isHidden(i)) {
      Serial.printf_P(PSTR("Hidden report: %u\n"), rules.reportNumber(i));
    }
  }
  consoleServer.begin(); // DYN-ALLOC-OK: the core allocates the listening socket, once per power cycle.
}

void GameTechnician::run(uint32_t now)
{
  GameStory::run(now);
  runConsole(now);
}

void GameTechnician::runConsole(uint32_t now)
{
  if (consoleServer.hasClient()) {
    console = consoleServer.accept(); // DYN-ALLOC-OK: the core allocates a connection when a client makes one.
    rules.openConsole();
    lineLength = 0;
    consoleActiveAt = now;
    (void)console.write_P(console_banner, strlen_P(console_banner)); // a client that is gone is noticed below
    (void)console.write_P(console_login, strlen_P(console_login));
    return;
  }
  if (!console.connected()) {
    return;
  }
  if (now - consoleActiveAt >= CONSOLE_IDLE_MS) {
    console = WiFiClient(); // closes the connection without waiting
    return;
  }
  for (uint8_t i = 0; i < BYTES_PER_RUN && console.available() > 0; i++) {
    const char character = static_cast<char>(console.read());
    consoleActiveAt = now;
    if (character == '\n') {
      line[lineLength] = '\0';
      lineLength = 0;
      answer(rules.consoleLine(line));
      return; // one line per run
    }
    if (character >= FIRST_PRINTABLE && character <= LAST_PRINTABLE && lineLength < LINE_MAX_LENGTH) {
      line[lineLength] = character;
      lineLength++;
    }
  }
}

void GameTechnician::answer(ServiceRules::Reply reply)
{
  PGM_P text = console_unknown;
  PGM_P next = console_prompt;
  bool hangUp = false;
  switch (reply) {
  case ServiceRules::Reply::ASK_PASSWORD:
    text = nullptr;
    next = console_password;
    break;
  case ServiceRules::Reply::DENIED:
    text = console_denied;
    next = console_login;
    break;
  case ServiceRules::Reply::HANG_UP:
    text = console_hang_up;
    hangUp = true;
    break;
  case ServiceRules::Reply::WELCOME:
    text = console_welcome;
    break;
  case ServiceRules::Reply::HELP:
    text = console_help;
    break;
  case ServiceRules::Reply::STATUS:
    text = console_status;
    break;
  case ServiceRules::Reply::REPORTS:
    sendReportList();
    text = nullptr;
    break;
  case ServiceRules::Reply::LOGOUT:
    text = console_logout;
    hangUp = true;
    break;
  case ServiceRules::Reply::PROMPT:
    text = nullptr;
    break;
  case ServiceRules::Reply::UNKNOWN:
    break;
  }
  if (text != nullptr) {
    (void)console.write_P(text, strlen_P(text));
  }
  if (hangUp) {
    console = WiFiClient(); // closes the connection; what was written is still sent
  } else {
    (void)console.write_P(next, strlen_P(next));
  }
}

void GameTechnician::sendReportList()
{
  (void)console.write_P(console_reports_begin, strlen_P(console_reports_begin));
  uint8_t text = 0;
  for (uint8_t i = 0; i < ServiceRules::REPORT_COUNT; i++) {
    if (rules.isHidden(i)) {
      continue;
    }
    char number[NUMBER_SIZE + 3];
    (void)snprintf_P(number, sizeof(number), PSTR("%-8u"), rules.reportNumber(i)); // always fits: 3 digits
    (void)console.write(number, strlen(number));
    (void)console.write_P(technician_reports[text].subject, strlen_P(technician_reports[text].subject));
    (void)console.write_P(PSTR("\r\n"), 2);
    text++;
  }
  (void)console.write_P(console_reports_end, strlen_P(console_reports_end));
}

bool GameTechnician::handlePage(ESP8266WebServer &server)
{
  if (web_page::isUri(server, PSTR("/"))) {
    sendPage(server, technician_home_title, technician_home_html);
    return true;
  }
  if (web_page::isUri(server, PSTR("/report"))) {
    sendReport(server);
    return true;
  }
  if (web_page::isUri(server, PSTR("/panel"))) {
    sendPanel(server);
    return true;
  }
  return false;
}

void GameTechnician::sendReport(ESP8266WebServer &server)
{
  char number[NUMBER_SIZE];
  // DYN-ALLOC-OK: server.arg() returns a core String; copied once into the bounded buffer and dropped.
  (void)strlcpy(number, server.arg("id").c_str(), sizeof(number)); // a longer text is no report anyway
  const uint8_t index = rules.reportIndex(number);
  if (index == ServiceRules::NO_REPORT) {
    sendPage(server, report_title, report_missing);
    return;
  }

  PGM_P subject = hidden_subject;
  PGM_P text = hidden_text;
  if (!rules.isHidden(index)) {
    uint8_t listed = index; // the texts skip the hidden report, as the list does
    for (uint8_t i = 0; i < index; i++) {
      if (rules.isHidden(i)) {
        listed--;
      }
    }
    subject = technician_reports[listed].subject;
    text = technician_reports[listed].text;
  }
  (void)snprintf_P(number, sizeof(number), PSTR("%u"), rules.reportNumber(index)); // not the text of the client
  beginPage(server, report_title);
  server.sendContent_P(report_begin);
  server.sendContent(number, strlen(number));
  server.sendContent_P(report_subject_begin);
  server.sendContent_P(subject);
  server.sendContent_P(report_subject_end);
  server.sendContent_P(text);
  endPage(server);
}

void GameTechnician::sendPanel(ESP8266WebServer &server)
{
  // DYN-ALLOC-OK: the core has the header as String and takes the new one as String.
  const char *cookie = server.header("Cookie").c_str();
  if (ServiceRules::isAdmin(cookie)) {
    sendCodePage(server);
    return;
  }
  if (strstr_P(cookie, PSTR("session=")) == nullptr) {
    char header[sizeof(ServiceRules::GUEST_COOKIE) + 16];
    (void)snprintf_P(header, sizeof(header), PSTR("session=%s; Path=/"), ServiceRules::GUEST_COOKIE); // always fits
    server.sendHeader(F("Set-Cookie"), header); // DYN-ALLOC-OK: see above
  }
  sendPage(server, panel_title, panel_refused);
}

/* END OF FILE */
