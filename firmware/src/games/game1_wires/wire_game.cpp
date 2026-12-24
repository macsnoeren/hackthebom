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
 * @file       : src/games/game1_wires/wire_game.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of WireGame, see src/games/game1_wires/wire_game.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 22-12-2026 (MS): Initial code (plan 0001 step 5).
 *               23-12-2026 (MS): Moved to games/.
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <games/game1_wires/wire_game.hpp>

#include <stdio.h>

namespace {
constexpr uint8_t BITS_PER_WIRE = 3; ///< A wire number 1..5 fits in 3 bits; 5 wires give the 15-bit code.
}

WireGame::WireGame() : order{}, recorded{}, codeText{}, cuts(0), mistakes(0)
{
  start(nullptr); // natural order until the first real start(): the object is never in an undefined state
}

/* Fisher-Yates shuffle of 1..WIRE_COUNT: every permutation is equally likely, with a fixed number of draws
   (1.2 drew until it found an unused wire; same distribution, unbounded loop). */
void WireGame::start(RandomFn randomFn)
{
  for (uint8_t i = 0; i < WIRE_COUNT; i++) {
    order[i] = static_cast<uint8_t>(i + 1);
    recorded[i] = NO_WIRE;
  }
  if (randomFn != nullptr) {
    for (uint8_t i = WIRE_COUNT - 1; i > 0; i--) {
      uint8_t j = randomFn(static_cast<uint8_t>(i + 1));
      if (j > i) { // a misbehaving source must not index outside the array
        j = i;
      }
      const uint8_t swap = order[i];
      order[i] = order[j];
      order[j] = swap;
    }
  }
  cuts = 0;
  mistakes = 0;
  computeCode();
}

WireGame::Cut WireGame::recordCut(uint8_t wire)
{
  if (!isValidWire(wire) || isRecorded(wire)) {
    return Cut::IGNORED;
  }
  cuts++;
  for (uint8_t position = 0; position < WIRE_COUNT; position++) {
    if (recorded[position] == NO_WIRE) { // the first free position decides what was expected
      if (order[position] == wire) {
        recorded[position] = wire;
        return Cut::CORRECT;
      }
      break;
    }
  }
  // Wrong wire: record it at its own position, so the expected wire stays the one at the first free position.
  mistakes++;
  for (uint8_t position = 0; position < WIRE_COUNT; position++) {
    if (order[position] == wire) {
      recorded[position] = wire;
    }
  }
  return Cut::WRONG;
}

bool WireGame::isWin() const
{
  return cuts == WIRE_COUNT && mistakes < MISTAKES_TO_LOSE;
}

bool WireGame::isLose() const
{
  return mistakes >= MISTAKES_TO_LOSE;
}

uint8_t WireGame::cutCount() const
{
  return cuts;
}

uint8_t WireGame::mistakeCount() const
{
  return mistakes;
}

uint8_t WireGame::wireAt(uint8_t position) const
{
  return (position < WIRE_COUNT) ? order[position] : NO_WIRE;
}

const char *WireGame::code() const
{
  return codeText;
}

bool WireGame::isValidWire(uint8_t wire) const
{
  return wire >= 1 && wire <= WIRE_COUNT;
}

bool WireGame::isRecorded(uint8_t wire) const
{
  for (uint8_t position = 0; position < WIRE_COUNT; position++) {
    if (recorded[position] == wire) {
      return true;
    }
  }
  return false;
}

/* The code of 1.2: wire at position i in bits 3i..3i+2 (1.2 added the shifted values; OR is identical because
   the 3-bit fields are disjoint), printed as upper-case hex. */
void WireGame::computeCode()
{
  unsigned value = 0;
  for (uint8_t i = 0; i < WIRE_COUNT; i++) {
    value |= static_cast<unsigned>(order[i]) << (i * BITS_PER_WIRE);
  }
  (void)snprintf(codeText, sizeof(codeText), "%X", value); // at most CODE_LENGTH characters: 15 bits
}
