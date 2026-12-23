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
 * @file       : include/wires.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Driver of the five defuse wires (board::PIN_WIRE_1..5). It samples the wires every 20 ms,
 *               debounces each with an up/down counter (a wire counts as cut after a net 129 "cut" samples, about
 *               2.6 s, as in firmware 1.2), feeds every newly cut wire to the WireGame rules and queues the
 *               result as an event for the game module, which decides what to do with it (sound, game state). The
 *               driver knows no other driver. Game rules: see wire_game.hpp.
 * @date       : 23-12-2026
 * @version    : 2.0
 * @updates    : 20-02-2024 (MS): Initial code.
 *               16-06-2024 (MS): Created the first release version.
 *               27-03-2026 (MS): Improved code and documentation.
 *               22-12-2026 (MS): Pins and bus constants taken from board.h (plan 0001 step 3).
 *               22-12-2026 (MS): Rewritten on WireGame with an event queue, no Buzzer, split into .hpp/.cpp
 *                                (plan 0001 step 6, ADR 0003).
 *               22-12-2026 (MS): Time marks in uint32_t, the width of millis() (plan 0001 step 8a, ADR 0004).
 *               23-12-2026 (MS): Comment: the events go to the game module (plan 0002 step 6).
 * @todo       :
 */
#include <board.h>
#include <driver.h>
#include <wire_game.hpp>

/* Class: Wires
 * Call setup() once at boot, reset() at the start of a game, loop(now) on every iteration, then take the cut
 * events with takeCutEvent() until it returns NONE (at most WIRE_COUNT per iteration). Only the main loop
 * calls this class.
 */
class Wires : public IDriver {
public:
  static constexpr uint8_t WIRE_COUNT = WireGame::WIRE_COUNT;
  static constexpr uint16_t SAMPLE_PERIOD_MS = 20;  ///< Debounce sampling period.
  static constexpr uint8_t CUT_THRESHOLD = 128;     ///< A wire is cut when its counter exceeds this.
  static constexpr uint16_t ADC_INTACT_LEVEL = 500; ///< Wire 1 (ADC) reads above this while intact.

  /* What a newly cut wire meant for the game (WireGame::Cut::IGNORED is never queued). */
  enum class CutEvent : uint8_t { NONE, CORRECT, WRONG };

  Wires();

  uint8_t setup() override;
  uint8_t loop(uint32_t now) override;
  /* Start a game: fresh random order and code, debounce counters and event queue cleared. Prints the code
     on the serial port, as 1.2 did. */
  uint8_t reset() override;
  uint8_t sleep() override;
  uint8_t wakeup() override;

  /* Take the oldest pending cut event, NONE when there is none. */
  CutEvent takeCutEvent();

  bool isWin() const;       ///< WireGame::isWin.
  bool isLose() const;      ///< WireGame::isLose.
  const char *code() const; ///< The code of this game, WireGame::code.

private:
  bool isWireIntact(uint8_t wire) const;
  void sampleWires();
  void detectCuts();
  void queueEvent(CutEvent event);

  uint32_t timer; ///< Time of the last sampling step.
  WireGame game;
  uint8_t counters[WIRE_COUNT]; ///< Debounce counter per wire, index = wire - 1.
  CutEvent events[WIRE_COUNT];  ///< Pending events, oldest first; at most one per wire per game.
  uint8_t eventCount;
};
