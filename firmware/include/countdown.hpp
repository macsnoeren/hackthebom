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
 * @file       : include/countdown.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The minutes:seconds arithmetic of the bomb timer, as firmware 1.2 counted it: start at MM:00,
 *               one second per tick(), stop at 00:00. Pure logic without Arduino, host-tested in
 *               test/test_countdown/. The Timer driver decides when a second has passed and what the display
 *               shows.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 22-12-2026 (MS): Initial code, logic taken from timer.hpp of firmware 1.2 (plan 0001 step 8).
 *               23-12-2026 (MS): Doxygen comments.
 *               24-12-2026 (MS): subtractMinutes(), the penalty of a game (ADR 0010).
 * @todo       :
 */
#include <stdint.h>

/**
 * @brief The minutes:seconds arithmetic of the bomb timer.
 *
 * A fresh object stands at 00:00 (isZero() is true). start() sets the minutes, tick() counts one second down
 * and stays at 00:00 once reached. No allocation, no Arduino, no output.
 */
class Countdown {
public:
  static constexpr uint8_t MAX_MINUTES = 99;        ///< The display has two digits for the minutes.
  static constexpr uint8_t SECONDS_PER_MINUTE = 60; ///< A borrowed minute gives 59 seconds.

  /** @brief Creates a countdown that stands at 00:00. */
  Countdown();

  /**
   * @brief Starts at `minutes`:00.
   * @param minutes Minutes to count down; more than MAX_MINUTES is clamped to MAX_MINUTES.
   */
  void start(uint8_t minutes);

  /** @brief Counts one second down; at 00:00 nothing changes. */
  void tick();

  /**
   * @brief Takes whole minutes off the time left, as a penalty; with less time left it goes to 00:00.
   * @param minutes Minutes to take off.
   */
  void subtractMinutes(uint8_t minutes);

  /**
   * @brief Whether the time is over.
   * @return true at 00:00.
   */
  bool isZero() const;

  /**
   * @brief The minutes on the display.
   * @return Minutes left, 0..MAX_MINUTES.
   */
  uint8_t minutes() const;

  /**
   * @brief The seconds on the display.
   * @return Seconds left in the current minute, 0..59.
   */
  uint8_t seconds() const;

private:
  uint8_t minutesLeft; ///< Minutes left.
  uint8_t secondsLeft; ///< Seconds left in the current minute.
};
