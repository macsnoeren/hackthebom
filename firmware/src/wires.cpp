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
 * @file       : src/wires.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of the Wires driver, see include/wires.hpp.
 * @date       : 22-12-2026
 * @version    : 2.0
 * @updates    : 22-12-2026 (MS): Initial code, taken from the header-only wires.hpp (plan 0001 step 6).
 *               22-12-2026 (MS): Time marks in uint32_t, the width of millis() (plan 0001 step 8a, ADR 0004).
 * @todo       :
 */
#include <wires.hpp>

#include <Arduino.h>

namespace {

constexpr uint8_t COUNTER_MAX = 255;

// WireGame::RandomFn over the core's random(): 0 .. upperExclusive-1, hardware RNG (no randomSeed is called).
uint8_t randomBelow(uint8_t upperExclusive)
{
  return static_cast<uint8_t>(random(0, upperExclusive));
}

} // namespace

Wires::Wires() : timer(0), game(), counters{}, events{}, eventCount(0)
{
}

uint8_t Wires::setup()
{
  // Wires 2..5 to GND (wire 2 has an external pull-up: on GPIO16 the internal one does not exist and this call
  // is a no-op, kept as 1.2 had it), wire 1 to 3V3 via the ADC: see board.h.
  pinMode(board::PIN_WIRE_2, INPUT_PULLUP);
  pinMode(board::PIN_WIRE_3, INPUT_PULLUP);
  pinMode(board::PIN_WIRE_4, INPUT_PULLUP);
  pinMode(board::PIN_WIRE_5, INPUT_PULLUP);
  (void)reset();
  Serial.println(F("Setup Wires Ready!"));
  return 0;
}

uint8_t Wires::loop(uint32_t now)
{
  if (timer == 0) {
    timer = now;
  }
  if (now - timer > SAMPLE_PERIOD_MS) {
    sampleWires();
    timer = now;
  }
  detectCuts();
  return 0;
}

uint8_t Wires::reset()
{
  timer = 0;
  eventCount = 0;
  for (uint8_t i = 0; i < WIRE_COUNT; i++) {
    counters[i] = 0;
    events[i] = CutEvent::NONE;
  }
  game.start(randomBelow);
  Serial.printf_P(PSTR("Code: %s\n"), game.code()); // the teacher reads the code here; byte-identical to 1.2
  return 0;
}

uint8_t Wires::sleep()
{
  return 0; // intentionally empty: no low-power mode on this board
}

uint8_t Wires::wakeup()
{
  return 0; // intentionally empty
}

Wires::CutEvent Wires::takeCutEvent()
{
  if (eventCount == 0) {
    return CutEvent::NONE;
  }
  const CutEvent event = events[0];
  for (uint8_t i = 1; i < eventCount; i++) {
    events[i - 1] = events[i];
  }
  eventCount--;
  events[eventCount] = CutEvent::NONE;
  return event;
}

bool Wires::isWin() const
{
  return game.isWin();
}

bool Wires::isLose() const
{
  return game.isLose();
}

const char *Wires::code() const
{
  return game.code();
}

/* Wire 1 is intact while the ADC reads high (it goes to 3V3); wires 2..5 are intact while LOW (they go to GND). */
bool Wires::isWireIntact(uint8_t wire) const
{
  switch (wire) {
  case 1:
    return analogRead(board::PIN_WIRE_1) > ADC_INTACT_LEVEL;
  case 2:
    return digitalRead(board::PIN_WIRE_2) == LOW;
  case 3:
    return digitalRead(board::PIN_WIRE_3) == LOW;
  case 4:
    return digitalRead(board::PIN_WIRE_4) == LOW;
  case 5:
    return digitalRead(board::PIN_WIRE_5) == LOW;
  default:
    return true; // not a wire: never "cut"
  }
}

/* One debounce sample per wire: the counter goes up while the wire reads cut and down while it reads intact. */
void Wires::sampleWires()
{
  for (uint8_t i = 0; i < WIRE_COUNT; i++) {
    if (!isWireIntact(static_cast<uint8_t>(i + 1))) {
      if (counters[i] < COUNTER_MAX) {
        counters[i]++;
      }
    } else if (counters[i] > 0) {
      counters[i]--;
    }
  }
}

/* Every wire whose counter is over the threshold is offered to the game, in ascending wire number as 1.2 did;
   the game ignores wires it already knows, so each wire produces one event per game. */
void Wires::detectCuts()
{
  for (uint8_t i = 0; i < WIRE_COUNT; i++) {
    if (counters[i] > CUT_THRESHOLD) {
      const uint8_t wire = static_cast<uint8_t>(i + 1);
      const WireGame::Cut cut = game.recordCut(wire);
      if (cut == WireGame::Cut::CORRECT) {
        Serial.printf_P(PSTR("Wire cut detected: %u, correct\n"), wire);
        queueEvent(CutEvent::CORRECT);
      } else if (cut == WireGame::Cut::WRONG) {
        Serial.printf_P(PSTR("Wire cut detected: %u, wrong\n"), wire);
        queueEvent(CutEvent::WRONG);
      }
    }
  }
}

void Wires::queueEvent(CutEvent event)
{
  if (eventCount < WIRE_COUNT) { // cannot overflow: one event per wire per game, the queue holds WIRE_COUNT
    events[eventCount] = event;
    eventCount++;
  }
}
