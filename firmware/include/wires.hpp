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
 *               driver knows no other driver. Game rules: see games/game1_wires/wire_game.hpp.
 * @date       : 24-12-2026
 * @version    : 2.0
 * @updates    : 20-02-2024 (MS): Initial code.
 *               16-06-2024 (MS): Created the first release version.
 *               27-03-2026 (MS): Improved code and documentation.
 *               22-12-2026 (MS): Pins and bus constants taken from board.h (plan 0001 step 3).
 *               22-12-2026 (MS): Rewritten on WireGame with an event queue, no Buzzer, split into .hpp/.cpp
 *                                (plan 0001 step 6, ADR 0003).
 *               22-12-2026 (MS): Time marks in uint32_t, the width of millis() (plan 0001 step 8a, ADR 0004).
 *               23-12-2026 (MS): Comment: the events go to the game module (plan 0002 step 6).
 *               23-12-2026 (MS): Doxygen comments.
 *               23-12-2026 (MS): Comment: a member of GameWires (plan 0003 step 2, ADR 0006).
 *               23-12-2026 (MS): Comment: game 3 uses it too (plan 0004 step 1, ADR 0008).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <board.h>
#include <driver.h>
#include <games/game1_wires/wire_game.hpp>

/**
 * @brief Driver of the five defuse wires.
 *
 * A member of GameWires, which game 3 inherits (ADR 0006, ADR 0008). Call setup() once, reset() at the start of a game,
 * loop(now) on every iteration while the game runs, then take the cut events with takeCutEvent() until it returns NONE
 * (at most WIRE_COUNT per iteration).
 */
class Wires : public IDriver {
public:
  static constexpr uint8_t WIRE_COUNT = WireGame::WIRE_COUNT; ///< Wires are numbered 1..WIRE_COUNT.
  static constexpr uint16_t SAMPLE_PERIOD_MS = 20;            ///< Debounce sampling period.
  static constexpr uint8_t CUT_THRESHOLD = 128;               ///< A wire is cut when its counter exceeds this.
  static constexpr uint16_t ADC_INTACT_LEVEL = 500;           ///< Wire 1 (ADC) reads above this while intact.

  /** @brief What a newly cut wire meant for the game (WireGame::Cut::IGNORED is never queued). */
  enum class CutEvent : uint8_t { NONE, CORRECT, WRONG };

  /** @brief Creates the driver with all wires intact; the pins are not touched before setup(). */
  Wires();

  /**
   * @brief Configures the pins of the wires and calls reset().
   * @return Always 0.
   */
  uint8_t setup() override;

  /**
   * @brief Samples the wires every SAMPLE_PERIOD_MS and queues an event for every newly cut wire.
   * @param now The current millis() value.
   * @return Always 0.
   */
  uint8_t loop(uint32_t now) override;

  /**
   * @brief Starts a game: fresh random order and code, debounce counters and event queue cleared.
   *
   * Prints the code on the serial port, as 1.2 did.
   * @return Always 0.
   */
  uint8_t reset() override;

  /**
   * @brief Intentionally empty: no low-power mode on this board.
   * @return Always 0.
   */
  uint8_t sleep() override;

  /**
   * @brief Intentionally empty: see sleep().
   * @return Always 0.
   */
  uint8_t wakeup() override;

  /**
   * @brief Takes the oldest pending cut event.
   * @return The event, NONE when there is none.
   */
  CutEvent takeCutEvent();

  /**
   * @brief Whether the player has won, see WireGame::isWin().
   * @return true when all wires are cut with few enough mistakes.
   */
  bool isWin() const;

  /**
   * @brief Whether the player has lost, see WireGame::isLose().
   * @return true at too many mistakes.
   */
  bool isLose() const;

  /**
   * @brief The code of this game, see WireGame::code().
   * @return The code, NUL-terminated.
   */
  const char *code() const;

private:
  /**
   * @brief Reads one wire.
   * @param wire Number of the wire, 1..WIRE_COUNT.
   * @return true when the wire is intact at this moment, not debounced.
   */
  bool isWireIntact(uint8_t wire) const;

  /** @brief Takes one sample of every wire into its debounce counter. */
  void sampleWires();

  /** @brief Feeds every wire whose counter exceeds CUT_THRESHOLD to the rules and queues the result. */
  void detectCuts();

  /**
   * @brief Adds an event to the queue.
   * @param event The event, CORRECT or WRONG.
   */
  void queueEvent(CutEvent event);

  uint32_t timer;               ///< Time of the last sampling step.
  WireGame game;                ///< The rules and the state of the game.
  uint8_t counters[WIRE_COUNT]; ///< Debounce counter per wire, index = wire - 1.
  CutEvent events[WIRE_COUNT];  ///< Pending events, oldest first; at most one per wire per game.
  uint8_t eventCount;           ///< Number of pending events.
};
