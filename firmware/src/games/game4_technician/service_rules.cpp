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
 * @file       : src/games/game4_technician/service_rules.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of ServiceRules, see src/games/game4_technician/service_rules.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game4_technician/service_rules.hpp>

#include <stdlib.h>
#include <string.h>

namespace {

constexpr uint16_t FIRST_REPORT_MIN = 100;   // three digits, also for the last report
constexpr uint16_t FIRST_REPORT_RANGE = 800; // 100..899
constexpr int DECIMAL = 10;

constexpr char COOKIE_KEY[] = "session=";
constexpr char ADMIN_FIELD[] = "role=admin";
constexpr char FIELD_END = ';';
constexpr uint8_t SESSION_MAX = 63; // characters of a decoded session; longer ones are cut off
constexpr uint8_t BASE64_BITS = 6;
constexpr uint8_t BYTE_BITS = 8;
constexpr uint8_t BYTE_MASK = 0xFF;
constexpr int NOT_BASE64 = -1;

} // namespace

constexpr char ServiceRules::LOGIN[];
constexpr char ServiceRules::PASSWORD[];
constexpr char ServiceRules::GUEST_COOKIE[];

// The value 0..63 of a base64 character, NOT_BASE64 for any other character.
static int base64Value(char character)
{
  static const char ALPHABET[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  if (character == '\0') {
    return NOT_BASE64;
  }
  const char *found = strchr(ALPHABET, character);
  return (found == nullptr) ? NOT_BASE64 : static_cast<int>(found - ALPHABET);
}

// Decodes base64 up to the first other character ('=', ';' or the end) or until `text` is full.
static void decodeBase64(const char *source, char (&text)[SESSION_MAX + 1])
{
  uint32_t bits = 0;
  uint8_t bitCount = 0;
  uint8_t length = 0;
  while (length < SESSION_MAX) { // bounded: every round reads a character, at least 3 of 4 rounds write one
    const int value = base64Value(*source);
    if (value == NOT_BASE64) {
      break;
    }
    source++;
    bits = (bits << BASE64_BITS) | static_cast<uint32_t>(value);
    bitCount = static_cast<uint8_t>(bitCount + BASE64_BITS);
    if (bitCount >= BYTE_BITS) {
      bitCount = static_cast<uint8_t>(bitCount - BYTE_BITS);
      text[length] = static_cast<char>((bits >> bitCount) & BYTE_MASK);
      length++;
    }
  }
  text[length] = '\0';
}

ServiceRules::ServiceRules()
    : firstReport(FIRST_REPORT_MIN), hiddenReport(1), console(Console::LOGIN_NAME), loginMatched(false), failedLogins(0)
{
}

void ServiceRules::start(RandomFn randomFn)
{
  firstReport = static_cast<uint16_t>(FIRST_REPORT_MIN + randomFn(FIRST_REPORT_RANGE));
  hiddenReport = static_cast<uint8_t>(1 + randomFn(REPORT_COUNT - 2)); // not the first or the last: a visible gap
  openConsole();
}

void ServiceRules::openConsole()
{
  console = Console::LOGIN_NAME;
  loginMatched = false;
  failedLogins = 0;
}

ServiceRules::Reply ServiceRules::consoleLine(const char *line)
{
  switch (console) {
  case Console::LOGIN_NAME:
    loginMatched = strcmp(line, LOGIN) == 0;
    console = Console::PASSWORD;
    return Reply::ASK_PASSWORD;
  case Console::PASSWORD:
    if (loginMatched && strcmp(line, PASSWORD) == 0) {
      console = Console::COMMANDS;
      return Reply::WELCOME;
    }
    console = Console::LOGIN_NAME;
    failedLogins++;
    return (failedLogins >= LOGINS_PER_CONNECTION) ? Reply::HANG_UP : Reply::DENIED;
  case Console::COMMANDS:
    break;
  }
  if (line[0] == '\0') {
    return Reply::PROMPT;
  }
  if (strcmp(line, "help") == 0) {
    return Reply::HELP;
  }
  if (strcmp(line, "status") == 0) {
    return Reply::STATUS;
  }
  if (strcmp(line, "reports") == 0) {
    return Reply::REPORTS;
  }
  return (strcmp(line, "exit") == 0) ? Reply::LOGOUT : Reply::UNKNOWN;
}

uint16_t ServiceRules::reportNumber(uint8_t index) const
{
  return static_cast<uint16_t>(firstReport + index);
}

bool ServiceRules::isHidden(uint8_t index) const
{
  return index == hiddenReport;
}

uint8_t ServiceRules::reportIndex(const char *text) const
{
  const long number = strtol(text, nullptr, DECIMAL);
  const long index = number - firstReport;
  return (index >= 0 && index < REPORT_COUNT) ? static_cast<uint8_t>(index) : NO_REPORT;
}

bool ServiceRules::isAdmin(const char *cookieHeader)
{
  const char *value = strstr(cookieHeader, COOKIE_KEY);
  if (value == nullptr) {
    return false;
  }
  char session[SESSION_MAX + 1];
  decodeBase64(value + strlen(COOKIE_KEY), session);

  const size_t fieldLength = strlen(ADMIN_FIELD);
  const char *field = session;
  while (field != nullptr) { // bounded: every round goes past one ';' of the session
    if (strncmp(field, ADMIN_FIELD, fieldLength) == 0 &&
        (field[fieldLength] == '\0' || field[fieldLength] == FIELD_END)) {
      return true;
    }
    field = strchr(field, FIELD_END);
    if (field != nullptr) {
      field++;
    }
  }
  return false;
}

/* END OF FILE */
