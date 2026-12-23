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
 * @file       : src/loop_monitor.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of LoopMonitor, see include/loop_monitor.hpp.
 * @date       : 23-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code (plan 0003 step 8).
 * @todo       :
 */
#include <loop_monitor.hpp>

LoopMonitor::LoopMonitor()
    : longestLoopMs(0), longestWebMs(0), reportedLoopMs(0), reportedWebMs(0), lastWarningAt(0), warned(false)
{
}

bool LoopMonitor::record(uint32_t start, uint32_t webStart, uint32_t end)
{
  const uint32_t duration = end - start;
  if (duration > LIMIT_MS && duration > longestLoopMs) {
    longestLoopMs = duration;
    longestWebMs = end - webStart;
  }
  if (longestLoopMs == 0 || (warned && end - lastWarningAt < REPORT_PERIOD_MS)) {
    return false;
  }

  reportedLoopMs = longestLoopMs;
  reportedWebMs = longestWebMs;
  longestLoopMs = 0;
  longestWebMs = 0;
  lastWarningAt = end;
  warned = true;
  return true;
}

uint32_t LoopMonitor::loopMs() const
{
  return reportedLoopMs;
}

uint32_t LoopMonitor::webMs() const
{
  return reportedWebMs;
}

/* END OF FILE */
