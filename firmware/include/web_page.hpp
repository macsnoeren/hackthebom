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
 * @file       : include/web_page.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Helpers for the web pages of the games: match the URI of a request, and send a PROGMEM page with
 *               two fields filled in, streamed from flash without a copy of the page in RAM.
 * @date       : 23-12-2026
 * @version    : 1.2
 * @updates    : 23-12-2026 (MS): Moved out of main.cpp (plan 0002 step 1, ADR 0005).
 *               23-12-2026 (MS): isUri() added (plan 0002 step 4).
 *               23-12-2026 (MS): Doxygen comments.
 * @todo       :
 */
#include <Arduino.h>
#include <ESP8266WebServer.h>

namespace web_page {

/**
 * @brief Whether the current request is for exactly `uri`.
 *
 * Compares in place, without the temporary string object that comparing with F("...") makes in the core.
 * @param server The web server that holds the request.
 * @param uri The URI to compare with, a PROGMEM text such as PSTR("/admin").
 * @return true when the URI of the request is equal to `uri`.
 */
bool isUri(const ESP8266WebServer &server, PGM_P uri);

/**
 * @brief Streams a PROGMEM page with two fields filled in, without a copy of the page in RAM.
 *
 * The page holds two string conversions ("%s" or "%.<digits>s"), filled in as snprintf() did in firmware 1.2. The
 * Content-Length is computed first, then the parts are sent from flash. A page without two placeholders is sent as it
 * is, with a serial line.
 * @param server The web server that sends the page.
 * @param page The page, a PROGMEM text.
 * @param first Text for the first placeholder.
 * @param second Text for the second placeholder.
 */
void sendPageWithTwoFields(ESP8266WebServer &server, PGM_P page, const char *first, const char *second);

} // namespace web_page

/* END OF FILE */
