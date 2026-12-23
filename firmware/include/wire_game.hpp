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
 * @file       : include/wire_game.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The rules of game 1 (the wires), as pure logic without any hardware: the random cut order,
 *               the hex code that encodes it, the bookkeeping of which wire was cut in which position, the
 *               mistakes, and the win/lose decision. The Wires driver feeds it debounced cuts; this class never
 *               reads a pin. Host-tested in test/test_wire_game/. Behaviour is that of firmware 1.2:
 *               - the order is a random permutation of the wires 1..5;
 *               - a cut is correct when it is the wire expected at the first free position;
 *               - a wrong cut is a mistake and is recorded at the wire's own position, so the game continues
 *                 with the next expected wire;
 *               - a wire that was already recorded is ignored;
 *               - the player wins when all five wires are cut with fewer than two mistakes, and loses at
 *                 the second mistake.
 * @date       : 22-12-2026
 * @version    : 1.0
 * @updates    : 22-12-2026 (MS): Initial code, logic taken from wires.hpp of firmware 1.2 (plan 0001 step 5).
 * @todo       :
 */
#include <stdint.h>

/* Class: WireGame
 * One instance per device; start() begins a game. Before the first start() the object holds the natural order
 * 1..5, so it is always consistent. No allocation, no Arduino, no output.
 */
class WireGame {
public:
  static constexpr uint8_t WIRE_COUNT = 5;       ///< Wires are numbered 1..WIRE_COUNT.
  static constexpr uint8_t CODE_LENGTH = 4;      ///< The code is always exactly 4 hex characters (see code()).
  static constexpr uint8_t NO_WIRE = 0;          ///< "No wire": a free position, or an invalid wire number.
  static constexpr uint8_t MISTAKES_TO_LOSE = 2; ///< The second mistake loses the game.

  /* Source of random numbers: returns a value in 0 .. upperExclusive-1. Injected so the logic is testable. */
  using RandomFn = uint8_t (*)(uint8_t upperExclusive);

  /* What a cut meant for the game. */
  enum class Cut : uint8_t {
    CORRECT, ///< The expected wire.
    WRONG,   ///< Another wire: a mistake.
    IGNORED  ///< Already cut before, or not a valid wire number.
  };

  WireGame();

  /* Start a game: draw a fresh random order with `randomFn` (called four times, with 5, 4, 3 and 2), compute
     the code, clear the bookkeeping. A null `randomFn` keeps the natural order 1..5; only tests do that. */
  void start(RandomFn randomFn);

  /* Record that wire `wire` (1..WIRE_COUNT) has been cut. */
  Cut recordCut(uint8_t wire);

  bool isWin() const;  ///< All wires cut with fewer than MISTAKES_TO_LOSE mistakes.
  bool isLose() const; ///< MISTAKES_TO_LOSE or more mistakes.

  uint8_t cutCount() const;     ///< Number of cuts recorded this game (correct and wrong).
  uint8_t mistakeCount() const; ///< Number of wrong cuts this game.

  /* The wire expected at `position` (0..WIRE_COUNT-1); NO_WIRE for an invalid position. */
  uint8_t wireAt(uint8_t position) const;

  /* The code of this game: exactly CODE_LENGTH upper-case hex characters, NUL-terminated. The wire at position
     4 is at least 1, so the 15-bit value is at least 0x1000 and "%X" always prints four characters. */
  const char *code() const;

private:
  bool isValidWire(uint8_t wire) const;
  bool isRecorded(uint8_t wire) const;
  void computeCode();

  uint8_t order[WIRE_COUNT];    ///< The wires in the order they must be cut.
  uint8_t recorded[WIRE_COUNT]; ///< Per position: the wire recorded there, NO_WIRE when still free.
  char codeText[CODE_LENGTH + 1];
  uint8_t cuts;
  uint8_t mistakes;
};
