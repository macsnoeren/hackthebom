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
 * @file       : src/countdown.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of Countdown, see include/countdown.hpp.
 * @date       : 22-12-2026
 * @version    : 1.0
 * @updates    : 22-12-2026 (MS): Initial code (plan 0001 step 8).
 *               24-12-2026 (MS): subtractMinutes(), the penalty of a game (ADR 0010).
 * @todo       :
 */
#include <countdown.hpp>

Countdown::Countdown() : minutesLeft(0), secondsLeft(0)
{
}

void Countdown::start(uint8_t minutes)
{
  minutesLeft = (minutes > MAX_MINUTES) ? MAX_MINUTES : minutes;
  secondsLeft = 0;
}

void Countdown::tick()
{
  if (secondsLeft > 0) {
    secondsLeft--;
  } else if (minutesLeft > 0) {
    minutesLeft--;
    secondsLeft = SECONDS_PER_MINUTE - 1;
  }
}

void Countdown::subtractMinutes(uint8_t minutes)
{
  if (minutes > minutesLeft) {
    minutesLeft = 0;
    secondsLeft = 0;
  } else {
    minutesLeft = static_cast<uint8_t>(minutesLeft - minutes);
  }
}

bool Countdown::isZero() const
{
  return minutesLeft == 0 && secondsLeft == 0;
}

uint8_t Countdown::minutes() const
{
  return minutesLeft;
}

uint8_t Countdown::seconds() const
{
  return secondsLeft;
}
