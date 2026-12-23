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
 * @file       : src/button.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of the Button driver, see include/button.hpp.
 * @date       : 22-12-2026
 * @version    : 2.0
 * @updates    : 22-12-2026 (MS): Initial code, taken from the header-only button.hpp (plan 0001 step 7).
 *               22-12-2026 (MS): Time marks in uint32_t, the width of millis() (plan 0001 step 8a, ADR 0004).
 * @todo       :
 */
#include <button.hpp>

#include <Arduino.h>

Button::Button()
    : sampleTimer(0), pressedAt(0), state(State::RELEASED), sameSamples(0), candidateLevel(false),
      debouncedLevel(false), shortPressPending(false), longPressPending(false)
{
}

uint8_t Button::setup()
{
  pinMode(board::PIN_BUTTON, INPUT_PULLUP);

  Serial.println(F("Setup Button Ready!"));

  return 0;
}

// Per iteration: one sample when SAMPLE_PERIOD_MS has passed, then the press state machine.
uint8_t Button::loop(uint32_t now)
{
  if (now - sampleTimer >= SAMPLE_PERIOD_MS) {
    sampleTimer = now;
    sample();
  }

  stepPress(now);

  return 0;
}

// Forget a press in progress and unread presses; the debounce restarts from the next samples. Nobody
// calls this today (as in 1.2), so it changes no behaviour.
uint8_t Button::reset()
{
  state = State::RELEASED;
  sameSamples = 0;
  shortPressPending = false;
  longPressPending = false;
  return 0;
}

// Intentionally empty: nothing to power down.
uint8_t Button::sleep()
{
  return 0;
}

// Intentionally empty: see sleep().
uint8_t Button::wakeup()
{
  return 0;
}

bool Button::isPressed()
{
  if (shortPressPending) {
    shortPressPending = false;
    return true;
  }
  return false;
}

bool Button::isLongPressed()
{
  if (longPressPending) {
    longPressPending = false;
    return true;
  }
  return false;
}

bool Button::readRaw() const
{
  return digitalRead(board::PIN_BUTTON) == LOW;
}

// Debounce: a level becomes the accepted level after STABLE_SAMPLES equal samples in a row.
void Button::sample()
{
  bool level = readRaw();
  if (level != candidateLevel) {
    candidateLevel = level;
    sameSamples = 0;
  }
  if (sameSamples < STABLE_SAMPLES) {
    sameSamples++;
  }
  if (sameSamples >= STABLE_SAMPLES) {
    debouncedLevel = candidateLevel;
  }
}

// Press state machine on the debounced level, same semantics as firmware 1.2: a release before
// LONG_PRESS_MS is a short press; a hold of LONG_PRESS_MS is a long press and the release then reports nothing.
void Button::stepPress(uint32_t now)
{
  switch (state) {
  case State::RELEASED:
    if (debouncedLevel) {
      state = State::PRESSED;
      pressedAt = now;
    }
    break;
  case State::PRESSED:
    if (!debouncedLevel) {
      state = State::RELEASED;
      shortPressPending = true;
    } else if (now - pressedAt > LONG_PRESS_MS) {
      state = State::LONG_PRESSED;
      longPressPending = true;
    }
    break;
  case State::LONG_PRESSED:
    if (!debouncedLevel) {
      state = State::RELEASED;
    }
    break;
  }
}
