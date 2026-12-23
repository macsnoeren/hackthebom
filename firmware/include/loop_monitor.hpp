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
 * @file       : include/loop_monitor.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Decides when the serial port warns about a slow loop(): one iteration took too long for the Wi-Fi, the
 *               button and the display. Pure logic without Arduino, host-tested in test/test_loop_monitor/; main.cpp
 *               measures the time and prints.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code (plan 0003 step 8).
 * @todo       :
 */
#include <stdint.h>

/**
 * @brief Finds iterations of loop() that take more than LIMIT_MS and limits the warnings about them.
 *
 * The first slow iteration gives a warning at once. Slow iterations in the REPORT_PERIOD_MS after a warning are not
 * lost: the longest one gives the next warning when that period is over. No allocation, no Arduino, no output.
 */
class LoopMonitor {
public:
  static constexpr uint32_t LIMIT_MS = 50;            ///< An iteration that takes longer is slow (guideline: 10 ms).
  static constexpr uint32_t REPORT_PERIOD_MS = 10000; ///< At most one warning in this time.

  /** @brief Creates a monitor that has not seen a slow iteration. */
  LoopMonitor();

  /**
   * @brief Records one iteration of loop(). All times are millis() values and may wrap (ADR 0004).
   * @param start The begin of the iteration.
   * @param webStart The moment the web server got its turn, the last part of the iteration.
   * @param end The end of the iteration.
   * @return true when a warning is due; loopMs() and webMs() then belong to it.
   */
  bool record(uint32_t start, uint32_t webStart, uint32_t end);

  /**
   * @brief The time of the slow iteration of the last warning.
   * @return Milliseconds; 0 before the first warning.
   */
  uint32_t loopMs() const;

  /**
   * @brief The part of loopMs() that the web server took; the rest is of the drivers, the state machine and the game.
   * @return Milliseconds; 0 before the first warning.
   */
  uint32_t webMs() const;

private:
  uint32_t longestLoopMs;  ///< The longest slow iteration that was not reported yet; 0 = none.
  uint32_t longestWebMs;   ///< The part of the web server in it.
  uint32_t reportedLoopMs; ///< The iteration of the last warning.
  uint32_t reportedWebMs;  ///< The part of the web server in it.
  uint32_t lastWarningAt;  ///< The time of the last warning; only valid when `warned`.
  bool warned;             ///< There was a warning before.
};

/* END OF FILE */
