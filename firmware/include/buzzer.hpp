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
 * @file       : include/buzzer.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Driver of the passive buzzer (board::PIN_BUZZER). It plays one "function" at a time, the
 *               ticking of the bomb, the win tune or the lose scale, and short beeps on request. Everything
 *               is a state machine driven by the loop time: nothing in this driver blocks. The sounds are
 *               those of firmware 1.2: a 5 ms pulse at 100 Hz / 200 Hz alternating every tick period, the
 *               rising scale C..B with 5 ms on / 5 ms off per note when the bomb went off, and a 57-note tune
 *               with one note per 200 ms when it was defused.
 * @date       : 23-12-2026
 * @version    : 2.0
 * @updates    : 20-02-2024 (MS): Initial code.
 *               16-06-2024 (MS): Created the first release version.
 *               27-03-2026 (MS): Improved code and documentation.
 *               22-12-2026 (MS): Pins and bus constants taken from board.h (plan 0001 step 3).
 *               22-12-2026 (MS): Rewritten non-blocking, split into .hpp/.cpp, melody in flash (plan 0001 step 4).
 *               22-12-2026 (MS): Wire beeps are requested by main.cpp with the WIRE_* constants (plan 0001 step 6).
 *               22-12-2026 (MS): Time marks in uint32_t, the width of millis() (plan 0001 step 8a, ADR 0004).
 *               23-12-2026 (MS): Comment: wire beeps are requested by GameWires (plan 0002 step 6).
 *               23-12-2026 (MS): Doxygen comments.
 *               24-12-2026 (MS): startRhythm(): ticking that carries bits, for game 6 (ADR 0010).
 * @todo       :
 */
#include <board.h>
#include <driver.h>

/**
 * @brief Driver of the passive buzzer: ticking, win tune, lose scale and requested beeps.
 *
 * Owns the buzzer pin. Call setup() once, loop(now) on every iteration; the other methods only record what to
 * play, loop() produces the sound. Only the main loop calls this class (no ISR use).
 */
class Buzzer : public IDriver {
public:
  static constexpr uint32_t DEFAULT_BEEP_HZ = 1000;       ///< Frequency of a plain beep.
  static constexpr uint16_t DEFAULT_BEEP_MS = 5;          ///< On and off time of a plain beep.
  static constexpr uint16_t DEFAULT_TICK_PERIOD_MS = 600; ///< Tick period at normal speed.
  static constexpr uint16_t FAST_TICK_PERIOD_MS = 300;    ///< Tick period after a mistake ("double speed").
  static constexpr uint8_t RHYTHM_BITS = 16;              ///< Bits in one round of startRhythm().
  static constexpr uint8_t RHYTHM_LONG_FACTOR = 2;        ///< The pause of a 1, in pauses of a 0.
  static constexpr uint8_t RHYTHM_PAUSE_FACTOR = 3;       ///< The pause between two rounds, in pauses of a 1.
  static constexpr uint32_t WIRE_CORRECT_HZ = 4000;       ///< Beep for a correctly cut wire (GameWires).
  static constexpr uint32_t WIRE_WRONG_HZ = 500;          ///< Beep for a wrongly cut wire.
  static constexpr uint16_t WIRE_BEEP_MS = 100;           ///< On and off time of a wire beep.

  /** @brief Creates a silent driver; the pin is not touched before setup(). */
  Buzzer();

  /**
   * @brief Configures the buzzer pin.
   * @return Always 0.
   */
  uint8_t setup() override;

  /**
   * @brief Plays: one step of the requested beep or else of the current function.
   * @param now The current millis() value.
   * @return Always 0.
   */
  uint8_t loop(uint32_t now) override;

  /**
   * @brief Intentionally empty: the game selects a function through startTicking(), startWin(), startLose() or mute().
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
   * @brief Starts the ticking of the bomb.
   *
   * The running tick timer is kept, so a change of period takes effect at the next tick; the pulses restart with the
   * low tone.
   * @param periodMs Time between two ticks in ms; 0 selects the default.
   */
  void startTicking(uint16_t periodMs = DEFAULT_TICK_PERIOD_MS);

  /**
   * @brief Starts a ticking that carries 16 bits: the pause after a tick is short for a 0 and long for a 1.
   *
   * The highest bit comes first. After the last bit comes one more tick and then a pause of RHYTHM_PAUSE_FACTOR long
   * pauses, and it starts again. startTicking() ends it.
   * @param bits The bits.
   * @param shortMs Time between two ticks for a 0; the time for a 1 is twice as long.
   */
  void startRhythm(uint16_t bits, uint16_t shortMs);

  /** @brief Plays the win tune, repeating; the first note follows the last tick by at most 200 ms. */
  void startWin();

  /** @brief Plays the lose scale, repeating. */
  void startLose();

  /** @brief Stops every sound. */
  void mute();

  /**
   * @brief Requests one beep, played by loop() from the next iteration on.
   *
   * The current function pauses meanwhile and continues afterwards. A later request replaces a beep that is still
   * playing.
   * @param frequencyHz Frequency of the beep in Hz; 0 selects the default.
   * @param onMs Time with sound in ms.
   * @param offMs Silence after it in ms.
   */
  void requestBeep(uint32_t frequencyHz = DEFAULT_BEEP_HZ, uint16_t onMs = DEFAULT_BEEP_MS,
                   uint16_t offMs = DEFAULT_BEEP_MS);

private:
  /** @brief What is being played. */
  enum class Function : uint8_t { MUTE, TICK, LOSE, WIN };

  /** @brief The part of a tick or note. */
  enum class Phase : uint8_t { WAIT, ON, OFF };

  /**
   * @brief Switches the sound on until off() (PWM, 50 % duty).
   * @param frequencyHz Frequency in Hz.
   */
  void on(uint32_t frequencyHz);

  /** @brief Switches the sound off. */
  void off();

  /**
   * @brief Plays the requested beep, if there is one.
   * @param now The current millis() value.
   * @return true while the beep has the buzzer, so the current function must wait.
   */
  bool serviceBeep(uint32_t now);

  /**
   * @brief One step of the ticking.
   * @param now The current millis() value.
   */
  void stepTick(uint32_t now);

  /**
   * @brief The pause that follows the tick of the rhythm that starts now; goes one place on.
   * @return Time until the next tick in ms.
   */
  uint16_t nextRhythmPause();

  /**
   * @brief One step of the lose scale.
   * @param now The current millis() value.
   */
  void stepLose(uint32_t now);

  /**
   * @brief One step of the win tune.
   * @param now The current millis() value.
   */
  void stepWin(uint32_t now);

  // Ordered by size against padding (memory.md).
  uint32_t timer;        ///< Start of the current phase (tick: start of the last pulse; win: last note).
  uint32_t beepHz;       ///< Frequency of the requested beep.
  uint32_t beepStart;    ///< Start of the current beep part.
  uint16_t tickPeriodMs; ///< Current tick period.
  uint16_t beepOnMs;
  uint16_t beepOffMs;
  uint16_t rhythmBits;    ///< The bits of startRhythm().
  uint16_t rhythmShortMs; ///< The pause of a 0; 0 when the ticking is regular.
  Function function;      ///< What is being played.
  Phase phase;            ///< Sub-state of the tick or lose sequence.
  bool tickHighTone;      ///< Alternates the 100 Hz and 200 Hz tick pulses.
  uint8_t noteIndex;      ///< Position in the lose scale or the win tune.
  uint8_t rhythmIndex;    ///< Position in the rhythm: 0..RHYTHM_BITS, the last one is the pause between two rounds.
  bool beepActive;        ///< A requested beep is playing.
  bool beepSounding;      ///< The beep is in its on-time.
};
