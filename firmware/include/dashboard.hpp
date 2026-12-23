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
 * @file       : include/dashboard.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The web pages of the bomb itself, which belong to no game: the dashboard with a tile per game, the
 *               information page of every game and the "not found" page. For reading only: nothing is chosen or
 *               changed here (ADR 0007). The texts are in dashboard_pages.hpp and in the GameInfo of every game.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code: the "not found" page (plan 0003 step 4, ADR 0007).
 *               23-12-2026 (MS): Dashboard and information pages (plan 0003 step 5, ADR 0007).
 *               23-12-2026 (MS): Takes the table of games (plan 0003 step 6).
 * @todo       :
 */
#include <Arduino.h>
#include <ESP8266WebServer.h>

#include <game.hpp>

namespace dashboard {

/**
 * @brief Answers the current request when it is for the dashboard ("/") or for the information page of a game.
 *
 * The address of the request is only compared with the fixed addresses of the games. Arguments are ignored.
 * @param server The web server that holds the request and sends the answer.
 * @param games The table of games, in the order in which the button selects them; only the texts are used.
 * @param count The number of games.
 * @return true when the request was answered; false, without an answer, for any other address.
 */
bool handleWeb(ESP8266WebServer &server, const GameEntry games[], uint8_t count);

/**
 * @brief Answers the current request with status 404 and the "not found" page.
 *
 * The page shows nothing of the request: its URI and arguments are input of the client that nobody checked.
 * @param server The web server that holds the request and sends the answer.
 */
void sendNotFound(ESP8266WebServer &server);

} // namespace dashboard

/* END OF FILE */
