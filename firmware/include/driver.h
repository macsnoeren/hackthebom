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
 * @file       : include/driver.h
 * @author     : Maurice Snoeren (MS)
 * @description: The interface of every HackTheBom driver (timer, buzzer, button, wires). main.cpp holds the
 *               drivers in one table, calls setup() once and loop(now) on every iteration of the cooperative
 *               loop; a driver that one game uses is a member of that game, which calls it (ADR 0006).
 *               See .claude/rules/concurrency.md and libraries.md.
 * @date       : 23-12-2026
 * @version    : 1.2
 * @updates    : 24-10-2021: Initial code.
 *               27-03-2026 (MS): Improved code and documentation.
 *               22-12-2026 (MS): Comments: project name, parameter `now`, empty-method rule (plan 0001 step 3).
 *               22-12-2026 (MS): loop(uint32_t now): time in the width of millis() (plan 0001 step 8a, ADR 0004).
 *               22-12-2026 (MS): Formatted in the project style, comments only (plan 0001 step 11).
 *               23-12-2026 (MS): Doxygen comments.
 *               23-12-2026 (MS): Comment: a driver may be a member of a game (plan 0003 step 2, ADR 0006).
 * @todo       :
 */
#include <inttypes.h>

/**
 * @brief The interface that every driver implements.
 *
 * A driver implements all five methods. reset(), sleep() and wakeup() may be empty, but then the driver says so in a
 * comment ("intentionally empty"). Changing this interface is an architecture decision (ADR).
 */
class IDriver {

public:
  /**
   * @brief Initialises the hardware of the driver. Its owner (main.cpp or a game) calls this once, before loop().
   * @return 0 when successful, otherwise an error number documented by the driver.
   */
  virtual uint8_t setup() = 0;

  /**
   * @brief Does one bounded unit of work. Its owner calls this on every iteration while it uses the driver.
   *
   * Must not block or wait: everything that takes time is a state machine driven by `now`.
   * @param now The current millis() value: 32 bits, wraps after 49.7 days, so compare `now - start >= interval`
   *            (ADR 0004).
   * @return 0 when successful, otherwise an error number documented by the driver.
   */
  virtual uint8_t loop(uint32_t now) = 0;

  /**
   * @brief Resets the driver's state without touching the hardware set-up (for example at the start of a game).
   * @return 0 when successful, otherwise an error number.
   */
  virtual uint8_t reset() = 0;

  /**
   * @brief Puts the driver to sleep, in low power mode where possible.
   * @return 0 when successful, otherwise an error number.
   */
  virtual uint8_t sleep() = 0;

  /**
   * @brief Wakes the driver up so it runs again.
   * @return 0 when successful, otherwise an error number.
   */
  virtual uint8_t wakeup() = 0;
};
