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
 * @file       : include/timer.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Driver of the HT16K33 7-segment display (I2C on board::PIN_I2C_SDA/SCL, address
 *               board::DISPLAY_I2C_ADDRESS) and the bomb countdown. The display texts (dashes, game number,
 *               time, YEAH, LOSE) are requested by main.cpp; while counting down, loop() steps the Countdown
 *               every second on a fixed 1000 ms grid (no drift) and redraws MM:SS with a blinking colon. The
 *               driver takes no game decision: main.cpp reads isTimerZero() and chooses what to show.
 * @date       : 23-12-2026
 * @version    : 2.0
 * @updates    : 20-02-2024 (MS): Initial code.
 *               16-06-2024 (MS): Created the first release version.
 *               27-03-2026 (MS): Improved code and documentation.
 *               22-12-2026 (MS): Pins and bus constants taken from board.h (plan 0001 step 3).
 *               22-12-2026 (MS): Countdown arithmetic moved to Countdown, exact seconds, no LOSE from loop(),
 *                                types and constants, English (plan 0001 step 8).
 *               22-12-2026 (MS): Time marks in uint32_t, the width of millis() (plan 0001 step 8a, ADR 0004).
 *               23-12-2026 (MS): Doxygen comments.
 *               24-12-2026 (MS): flashText() and subtractMinutes() for games 6 and 7 (ADR 0010).
 * @todo       :
 */
#include <board.h>
#include <countdown.hpp>
#include <driver.h>

#include <HT16K33.h>

/**
 * @brief Driver of the 7-segment display and the countdown.
 *
 * Call setup() once at boot and loop(now) on every iteration. The show*() methods and blink() draw at once;
 * enterCountdown() starts the countdown that loop() keeps running until 00:00. Only the main loop calls this
 * class. Header-only, as in firmware 1.2 (plan 0001).
 */
class Timer : public IDriver {
public:
  static constexpr uint16_t TICK_MS = 1000;  ///< One countdown step.
  static constexpr uint8_t BRIGHTNESS = 4;   ///< HT16K33 brightness, 0..15.
  static constexpr uint8_t DIGITS = 4;       ///< Always draw 4 digits: no leading-zero suppression.
  static constexpr uint8_t BLINK_RATE = 2;   ///< HT16K33 blink setting while a choice is pending (1 Hz).
  static constexpr uint8_t BLINK_OFF = 0;    ///< HT16K33 blink setting: steady.
  static constexpr uint8_t MAX_SECONDS = 59; ///< Largest seconds value showTime() accepts.
  static constexpr uint8_t MAX_DIGIT = 9;    ///< Largest single digit showGameSelection() accepts.
  static constexpr uint16_t FLASH_MS = 30;   ///< How long flashText() shows a word: too short to read by eye.

  /** @brief Creates an idle driver at 00:00; the display is not touched before setup(). */
  Timer()
      : timer(0), flashStart(0), seg(board::DISPLAY_I2C_ADDRESS), countdown(), state(State::IDLE), colon(true),
        flashing(false)
  {
  }

  /**
   * @brief Starts I2C on the board pins, switches the display on at BRIGHTNESS and shows dashes.
   * @return Always 0.
   */
  uint8_t setup() override
  {
    Wire.begin(board::PIN_I2C_SDA, board::PIN_I2C_SCL);
    Wire.setClock(board::I2C_CLOCK_HZ);

    (void)seg.begin(); // false when the display does not answer: nothing to do, as in 1.2
    seg.displayOn();
    seg.setBrightness(BRIGHTNESS);
    seg.setDigits(DIGITS);

    showDashes();

    Serial.println(F("Setup Timer Ready!"));

    return 0;
  }

  /**
   * @brief While counting down: one Countdown step and one redraw per TICK_MS, on a grid from enterCountdown().
   *
   * A late iteration catches up on the next ones. Stops at 00:00; the display then keeps showing 00:00 until main.cpp
   * shows something else.
   * @param now The current millis() value.
   * @return Always 0.
   */
  uint8_t loop(uint32_t now) override
  {
    if (state != State::COUNTDOWN) {
      return 0;
    }

    if (now - timer >= TICK_MS) {
      timer += TICK_MS;
      countdown.tick();
      colon = !colon;
      showCountdown(); // also ends a flash
    } else if (flashing && now - flashStart >= FLASH_MS) {
      showCountdown();
    }

    return 0;
  }

  /**
   * @brief Intentionally empty: the display shows what main.cpp last asked for.
   * @return Always 0.
   */
  uint8_t reset() override
  {
    return 0;
  }

  /**
   * @brief Intentionally empty: nothing to power down.
   * @return Always 0.
   */
  uint8_t sleep() override
  {
    return 0;
  }

  /**
   * @brief Intentionally empty: see sleep().
   * @return Always 0.
   */
  uint8_t wakeup() override
  {
    return 0;
  }

  /**
   * @brief Whether the time is over.
   * @return true when the countdown stands at 00:00, also before the first enterCountdown().
   */
  bool isTimerZero() const
  {
    return countdown.isZero();
  }

  /** @brief Shows "LOSE"; stops a running countdown. */
  void showLose()
  {
    uint8_t text[DIGITS] = {SEG_D | SEG_E | SEG_F, SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,
                            SEG_A | SEG_C | SEG_D | SEG_F | SEG_G, SEG_A | SEG_D | SEG_E | SEG_F | SEG_G};
    seg.displayRaw(text, false);
    state = State::FINISHED;
  }

  /** @brief Shows "YEAH"; stops a running countdown. */
  void showYeah()
  {
    uint8_t text[DIGITS] = {SEG_B | SEG_C | SEG_D | SEG_F | SEG_G, SEG_A | SEG_D | SEG_E | SEG_F | SEG_G,
                            SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G, SEG_B | SEG_C | SEG_E | SEG_F | SEG_G};
    seg.displayRaw(text, false);
    state = State::FINISHED;
  }

  /** @brief Shows "--:--"; stops a running countdown. */
  void showDashes()
  {
    uint8_t text[DIGITS] = {SEG_G, SEG_G, SEG_G, SEG_G};
    seg.displayRaw(text, true);
    state = State::IDLE;
  }

  /**
   * @brief Blinks the whole display or shows it steady.
   * @param on true to blink, false for steady.
   */
  void blink(bool on)
  {
    seg.setBlink(on ? BLINK_RATE : BLINK_OFF);
  }

  /**
   * @brief Shows MM:SS with colon and leading zero; stops a running countdown.
   * @param minutes Minutes; more than 99 is clamped to 99.
   * @param seconds Seconds; more than 59 is clamped to 59.
   */
  void showTime(uint8_t minutes, uint8_t seconds)
  {
    if (minutes > Countdown::MAX_MINUTES) {
      minutes = Countdown::MAX_MINUTES;
    }
    if (seconds > MAX_SECONDS) {
      seconds = MAX_SECONDS;
    }

    (void)seg.displayTime(minutes, seconds, true, true); // bool: range checked above
    state = State::IDLE;
  }

  /**
   * @brief Shows "9A <game>": the game selection as firmware 1.2 draws it; stops a running countdown.
   * @param game Number of the game, one digit; more than MAX_DIGIT is clamped to MAX_DIGIT.
   */
  void showGameSelection(uint8_t game)
  {
    if (game > MAX_DIGIT) {
      game = MAX_DIGIT;
    }

    uint8_t text[DIGITS] = {HT16K33_9, HT16K33_A, HT16K33_SPACE, game};
    seg.display(text);
    state = State::IDLE;
  }

  /**
   * @brief Starts counting down from `minutes`:00, shown at once; loop() takes it from here.
   * @param minutes Minutes to count down; more than 99 is clamped to 99 (Countdown::start).
   */
  void enterCountdown(uint8_t minutes)
  {
    countdown.start(minutes);
    colon = true;
    (void)seg.displayTime(countdown.minutes(), countdown.seconds(), colon, true); // bool: range checked
    timer = millis();
    flashing = false;
    state = State::COUNTDOWN;
  }

  /**
   * @brief Shows a word for FLASH_MS during the countdown; the time then comes back and keeps running meanwhile.
   *
   * Nothing happens when no countdown runs. The next countdown step also ends the flash.
   * @param text At least DIGITS characters; a letter that this display cannot show stays dark.
   * @param now The current millis() value.
   */
  void flashText(const char *text, uint32_t now)
  {
    if (state != State::COUNTDOWN) {
      return;
    }
    uint8_t segments[DIGITS];
    for (uint8_t i = 0; i < DIGITS; i++) {
      segments[i] = segmentsOf(text[i]);
    }
    seg.displayRaw(segments, false);
    flashStart = now;
    flashing = true;
  }

  /**
   * @brief Takes minutes off a running countdown, as a penalty, and shows the new time at once.
   * @param minutes Minutes to take off; with less time left the countdown goes to 00:00.
   */
  void subtractMinutes(uint8_t minutes)
  {
    if (state != State::COUNTDOWN) {
      return;
    }
    countdown.subtractMinutes(minutes);
    showCountdown();
  }

private:
  /** @brief What loop() does. */
  enum class State : uint8_t { IDLE, COUNTDOWN, FINISHED };

  /** @brief Draws the time of the running countdown; at 00:00 the countdown is finished. */
  void showCountdown()
  {
    flashing = false;
    (void)seg.displayTime(countdown.minutes(), countdown.seconds(), colon, true); // bool: range checked
    if (countdown.isZero()) {
      state = State::FINISHED;
    }
  }

  /**
   * @brief The segments of the letters that flashText() can show.
   * @param letter An upper-case letter.
   * @return The segments, SEG_NONE for any other character.
   */
  static uint8_t segmentsOf(char letter)
  {
    switch (letter) {
    case 'A':
      return SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G;
    case 'B':
      return SEG_C | SEG_D | SEG_E | SEG_F | SEG_G;
    case 'C':
      return SEG_A | SEG_D | SEG_E | SEG_F;
    case 'E':
      return SEG_A | SEG_D | SEG_E | SEG_F | SEG_G;
    case 'G':
      return SEG_A | SEG_C | SEG_D | SEG_E | SEG_F;
    case 'H':
      return SEG_B | SEG_C | SEG_E | SEG_F | SEG_G;
    case 'J':
      return SEG_B | SEG_C | SEG_D | SEG_E;
    case 'L':
      return SEG_D | SEG_E | SEG_F;
    case 'O':
      return SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F;
    case 'P':
      return SEG_A | SEG_B | SEG_E | SEG_F | SEG_G;
    case 'U':
      return SEG_B | SEG_C | SEG_D | SEG_E | SEG_F;
    default:
      return SEG_NONE;
    }
  }

  uint32_t timer;      ///< Time of the last countdown step (grid).
  uint32_t flashStart; ///< Time flashText() drew its word.
  HT16K33 seg;         ///< The display chip.
  Countdown countdown;
  State state;
  bool colon;    ///< Colon shown on the current countdown frame; toggles every second.
  bool flashing; ///< The display shows a word of flashText() instead of the time.
};
