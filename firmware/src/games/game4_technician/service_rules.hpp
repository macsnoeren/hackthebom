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
 * @file       : src/games/game4_technician/service_rules.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The rules of game 4 (the sloppy technician), as pure logic without any hardware: the dialogue of
 *               the maintenance console, the numbers of the reports and the role in the session cookie.
 *               Host-tested in test/test_service_rules/.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <stddef.h>
#include <stdint.h>

/**
 * @brief The rules of game 4: a console with a default login, a report left out of a list and a role in a cookie.
 *
 * One instance per game; start() begins a game, openConsole() a connection to the console. No allocation, no Arduino,
 * no output: consoleLine() says which answer the module must send.
 */
class ServiceRules {
public:
  static constexpr char LOGIN[] = "service";      ///< The default login; the manual on the website has it as well.
  static constexpr char PASSWORD[] = "b00m-2017"; ///< The default password; the manual on the website has it as well.
  static constexpr uint8_t REPORT_COUNT = 6;      ///< Reports with consecutive numbers, one of them not in the list.
  static constexpr uint8_t NO_REPORT = 0xFF;      ///< reportIndex(): there is no report with this number.
  static constexpr uint8_t LOGINS_PER_CONNECTION = 3; ///< The console hangs up after this many wrong logins.

  /** @brief The session cookie of a new visitor: base64 of "login=technician;role=guest". */
  static constexpr char GUEST_COOKIE[] = "bG9naW49dGVjaG5pY2lhbjtyb2xlPWd1ZXN0";

  /** @brief Source of random numbers: returns a value in 0 .. upperExclusive-1. */
  using RandomFn = uint32_t (*)(uint32_t upperExclusive);

  /** @brief What the console answers to a line. */
  enum class Reply : uint8_t {
    ASK_PASSWORD, ///< The login is in; ask for the password.
    DENIED,       ///< Wrong login or password; ask for the login again.
    HANG_UP,      ///< Wrong for the last time on this connection.
    WELCOME,      ///< Logged in.
    HELP,
    STATUS,
    REPORTS, ///< The list of reports, without the hidden one.
    LOGOUT,
    UNKNOWN, ///< Not a command.
    PROMPT   ///< An empty line: only the prompt.
  };

  /** @brief Creates a game with the reports 100 and up. */
  ServiceRules();

  /**
   * @brief Starts a game: draws the numbers of the reports and which one is hidden.
   * @param randomFn Source of random numbers.
   */
  void start(RandomFn randomFn);

  /** @brief A new connection to the console: nobody is logged in. */
  void openConsole();

  /**
   * @brief Handles one line that came in on the console.
   * @param line The line without its end, NUL-terminated.
   * @return What to answer.
   */
  Reply consoleLine(const char *line);

  /**
   * @brief The number of a report.
   * @param index 0..REPORT_COUNT-1.
   * @return The number.
   */
  uint16_t reportNumber(uint8_t index) const;

  /**
   * @brief Whether the console leaves this report out of the list.
   * @param index 0..REPORT_COUNT-1.
   * @return true for one report, never the first or the last.
   */
  bool isHidden(uint8_t index) const;

  /**
   * @brief Looks a report up by its number, the hidden one as well: that is the weakness of this game.
   * @param text The number as text.
   * @return The index, NO_REPORT when there is no such report.
   */
  uint8_t reportIndex(const char *text) const;

  /**
   * @brief Whether a request comes from an administrator, according to its own cookie: the other weakness.
   * @param cookieHeader The Cookie header of the request, NUL-terminated.
   * @return true when "session" decodes to a text with the field "role=admin".
   */
  static bool isAdmin(const char *cookieHeader);

private:
  enum class Console : uint8_t { LOGIN_NAME, PASSWORD, COMMANDS };

  uint16_t firstReport; ///< Number of the first report.
  uint8_t hiddenReport; ///< Index of the report that is not in the list.
  Console console;      ///< Where the dialogue of this connection is.
  bool loginMatched;    ///< The last login name was the right one.
  uint8_t failedLogins; ///< Wrong logins on this connection.
};

/* END OF FILE */
