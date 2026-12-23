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
 * @file       : include/button.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Driver of the push button (board::PIN_BUTTON, pull-up, pressed = LOW). It samples the pin
 *               every 10 ms and accepts a changed level after 5 equal samples (about 50 ms), so the debounce no longer
 *               depends on the loop speed. A short press is reported once when the button is released, unless
 *               the press lasted 2 s or longer; a long press is reported once after 2 s while the button is
 *               still held. Both are one-shot: isPressed() and isLongPressed() clear what they report.
 * @date       : 23-12-2026
 * @version    : 2.0
 * @updates    : 20-02-2024 (MS): Initial code.
 *               16-06-2024 (MS): Created the first release version.
 *               27-03-2026 (MS): Fixed button long press bug!
 *               22-12-2026 (MS): Button pin taken from board.h (plan 0001 step 3).
 *               22-12-2026 (MS): Rewritten on millis-based sampling, split into .hpp/.cpp (plan 0001 step 7).
 *               22-12-2026 (MS): Time marks in uint32_t, the width of millis() (plan 0001 step 8a, ADR 0004).
 *               23-12-2026 (MS): Doxygen comments.
 * @todo       :
 */
#include <board.h>
#include <driver.h>

/**
 * @brief Driver of the push button: debounce, short press and long press.
 *
 * Call setup() once at boot and loop(now) on every iteration; then poll isPressed() and isLongPressed().
 * Only the main loop calls this class.
 */
class Button : public IDriver {
public:
  static constexpr uint8_t SAMPLE_PERIOD_MS = 10; ///< Debounce sampling period.
  static constexpr uint8_t STABLE_SAMPLES = 5;    ///< Equal samples before a level change is accepted (50 ms).
  static constexpr uint16_t LONG_PRESS_MS = 2000; ///< Held this long: long press instead of short press.

  /** @brief Creates the driver with the button released; the pin is not touched before setup(). */
  Button();

  /**
   * @brief Configures the button pin.
   * @return Always 0.
   */
  uint8_t setup() override;

  /**
   * @brief Takes one sample when SAMPLE_PERIOD_MS has passed, then steps the press state machine.
   * @param now The current millis() value.
   * @return Always 0.
   */
  uint8_t loop(uint32_t now) override;

  /**
   * @brief Forgets a press in progress and the presses that were not read yet.
   * @return Always 0.
   */
  uint8_t reset() override;

  /**
   * @brief Intentionally empty: nothing to power down.
   * @return Always 0.
   */
  uint8_t sleep() override;

  /**
   * @brief Intentionally empty: see sleep().
   * @return Always 0.
   */
  uint8_t wakeup() override;

  /**
   * @brief Reads and clears a short press.
   * @return true once per short press, reported at release; false while the button is held.
   */
  bool isPressed();

  /**
   * @brief Reads and clears a long press.
   * @return true once per long press, reported while the button is still held after LONG_PRESS_MS.
   */
  bool isLongPressed();

private:
  /** @brief The debounced press in progress. */
  enum class State : uint8_t { RELEASED, PRESSED, LONG_PRESSED };

  /**
   * @brief Reads the pin.
   * @return true when the button is pressed at this moment, not debounced.
   */
  bool readRaw() const;

  /** @brief Debounce: accepts a level after STABLE_SAMPLES equal samples in a row. */
  void sample();

  /**
   * @brief Steps the press state machine on the debounced level: tells short presses from long ones.
   * @param now The current millis() value.
   */
  void stepPress(uint32_t now);

  uint32_t sampleTimer; ///< Time of the last sample.
  uint32_t pressedAt;   ///< Time the debounced press started.
  State state;
  uint8_t sameSamples;    ///< Consecutive samples equal to candidateLevel.
  bool candidateLevel;    ///< Level of the last sample (true = pressed).
  bool debouncedLevel;    ///< Accepted level (true = pressed).
  bool shortPressPending; ///< A short press waits to be read by isPressed().
  bool longPressPending;  ///< A long press waits to be read by isLongPressed().
};
