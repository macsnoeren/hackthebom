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
 * @file       : src/web_page.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of the web page helper, see include/web_page.hpp.
 * @date       : 23-12-2026
 * @version    : 1.2
 * @updates    : 23-12-2026 (MS): Moved out of main.cpp (plan 0002 step 1, ADR 0005).
 *               23-12-2026 (MS): isUri() added (plan 0002 step 4).
 * @todo       :
 */
#include <web_page.hpp>

namespace web_page {

constexpr uint8_t DECIMAL_BASE = 10;

namespace {

/* A "%s" or "%.<digits>s" conversion found in a PROGMEM page: where it starts, how many bytes it spans and the
   precision (0 = whole field), as snprintf() interpreted it in firmware 1.2. */
struct Placeholder {
  size_t at;
  uint8_t size;
  uint8_t precision;
};

} // namespace

// Finds the next string conversion in the PROGMEM text `page` at or after `from`; `at == length` when none.
static Placeholder findPlaceholder(PGM_P page, size_t length, size_t from)
{
  Placeholder found = {length, 0, 0};
  for (size_t i = from; i + 1 < length; i++) {
    if (pgm_read_byte(page + i) != '%') {
      continue;
    }
    size_t j = i + 1;
    uint8_t precision = 0;
    if (pgm_read_byte(page + j) == '.') {
      for (j++; j < length && isdigit(pgm_read_byte(page + j)); j++) {
        precision = (uint8_t)(precision * DECIMAL_BASE + (pgm_read_byte(page + j) - '0'));
      }
    }
    if (j < length && pgm_read_byte(page + j) == 's') {
      found.at = i;
      found.size = (uint8_t)(j - i + 1);
      found.precision = precision;
      return found;
    }
  }
  return found;
}

// Bytes of `field` that a placeholder shows: all of it, or at most its precision.
static size_t fieldLength(const char *field, const Placeholder &placeholder)
{
  const size_t length = strlen(field);
  return (placeholder.precision > 0 && length > placeholder.precision) ? placeholder.precision : length;
}

bool isUri(const ESP8266WebServer &server, PGM_P uri)
{
  return strcmp_P(server.uri().c_str(), uri) == 0;
}

void sendPageWithTwoFields(ESP8266WebServer &server, PGM_P page, const char *first, const char *second)
{
  const size_t length = strlen_P(page);
  const Placeholder p1 = findPlaceholder(page, length, 0);
  const Placeholder p2 = findPlaceholder(page, length, p1.at + p1.size);
  if (p2.at >= length) {
    Serial.println(F("Page without two placeholders sent as it is!"));
    server.send_P(200, PSTR("text/html"), page);
    return;
  }

  const size_t firstLength = fieldLength(first, p1);
  const size_t secondLength = fieldLength(second, p2);
  server.setContentLength(length - p1.size - p2.size + firstLength + secondLength);
  server.send_P(200, PSTR("text/html"), PSTR(""));
  server.sendContent_P(page, p1.at);
  server.sendContent(first, firstLength);
  server.sendContent_P(page + p1.at + p1.size, p2.at - p1.at - p1.size);
  server.sendContent(second, secondLength);
  server.sendContent_P(page + p2.at + p2.size);
}

} // namespace web_page

/* END OF FILE */
