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
 * @file       : src/buzzer.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of the Buzzer driver, see include/buzzer.hpp.
 * @date       : 22-12-2026
 * @version    : 2.0
 * @updates    : 22-12-2026 (MS): Initial code, taken from the header-only buzzer.hpp (plan 0001 step 4).
 *               22-12-2026 (MS): Time marks in uint32_t, the width of millis() (plan 0001 step 8a, ADR 0004).
 *               24-12-2026 (MS): startRhythm(): ticking that carries bits, for game 6 (ADR 0010).
 * @todo       :
 */
#include <buzzer.hpp>

#include <Arduino.h>

namespace {

// Note frequencies in Hz, octave 3 (https://forum.professionalcomposers.com/t/note-frequency-chart-free-guide/506).
constexpr uint16_t NOTE_C = 131;
constexpr uint16_t NOTE_D = 147;
constexpr uint16_t NOTE_E = 165;
constexpr uint16_t NOTE_F = 175;
constexpr uint16_t NOTE_G = 196;
constexpr uint16_t NOTE_A = 220;
constexpr uint16_t NOTE_B = 247;

// The lose sound: this scale, 5 ms on and 5 ms off per note, repeated.
constexpr uint16_t LOSE_NOTE_MS = 5;
const uint16_t s_loseScale[] PROGMEM = {NOTE_C, NOTE_D, NOTE_E, NOTE_F, NOTE_G, NOTE_A, NOTE_B};
constexpr uint8_t LOSE_SCALE_LENGTH = sizeof(s_loseScale) / sizeof(s_loseScale[0]);

// The win tune: one note per 200 ms, repeated. "* 2" is the note one octave up.
constexpr uint16_t WIN_NOTE_MS = 200;
const uint16_t s_winMelody[] PROGMEM = {
    NOTE_E * 2, NOTE_E * 2, NOTE_B,     NOTE_C * 2, NOTE_D * 2, NOTE_D * 2, NOTE_C * 2, NOTE_B,     NOTE_A,
    NOTE_A,     NOTE_A,     NOTE_C * 2, NOTE_E * 2, NOTE_E * 2, NOTE_D * 2, NOTE_C * 2, NOTE_B,     NOTE_B,
    NOTE_B,     NOTE_C * 2, NOTE_D * 2, NOTE_D * 2, NOTE_E * 2, NOTE_E * 2, NOTE_C * 2, NOTE_C * 2, NOTE_A,
    NOTE_A,     NOTE_A,     NOTE_D * 2, NOTE_D * 2, NOTE_F * 2, NOTE_A * 2, NOTE_A * 2, NOTE_G * 2, NOTE_F * 2,
    NOTE_E * 2, NOTE_E * 2, NOTE_E * 2, NOTE_C * 2, NOTE_E * 2, NOTE_E * 2, NOTE_D * 2, NOTE_C * 2, NOTE_B,
    NOTE_B,     NOTE_B,     NOTE_C * 2, NOTE_D * 2, NOTE_D * 2, NOTE_E * 2, NOTE_E * 2, NOTE_C * 2, NOTE_C * 2,
    NOTE_A,     NOTE_A,     NOTE_A};
constexpr uint8_t WIN_MELODY_LENGTH = sizeof(s_winMelody) / sizeof(s_winMelody[0]);
static_assert(WIN_MELODY_LENGTH == 57, "the win tune of firmware 1.2 has 57 notes");

// The tick: a 5 ms pulse, alternating between these two frequencies.
constexpr uint16_t TICK_PULSE_MS = 5;
constexpr uint32_t TICK_LOW_HZ = 100;
constexpr uint32_t TICK_HIGH_HZ = 200;

// PWM value for 50 % duty with the default 8-bit range of the ESP8266 core.
constexpr uint8_t PWM_HALF = 128;

} // namespace

Buzzer::Buzzer()
    : timer(0), beepHz(DEFAULT_BEEP_HZ), beepStart(0), tickPeriodMs(DEFAULT_TICK_PERIOD_MS), beepOnMs(DEFAULT_BEEP_MS),
      beepOffMs(DEFAULT_BEEP_MS), rhythmBits(0), rhythmShortMs(0), function(Function::MUTE), phase(Phase::WAIT),
      tickHighTone(false), noteIndex(0), rhythmIndex(0), beepActive(false), beepSounding(false)
{
}

uint8_t Buzzer::setup()
{
  pinMode(board::PIN_BUZZER, OUTPUT);
  digitalWrite(board::PIN_BUZZER, HIGH);
  Serial.println(F("Setup Buzzer Ready!"));
  return 0;
}

uint8_t Buzzer::loop(uint32_t now)
{
  if (serviceBeep(now)) {
    return 0; // a requested beep has the pin; the function continues afterwards
  }
  switch (function) {
  case Function::TICK:
    stepTick(now);
    break;
  case Function::LOSE:
    stepLose(now);
    break;
  case Function::WIN:
    stepWin(now);
    break;
  case Function::MUTE:
    break;
  }
  return 0;
}

uint8_t Buzzer::reset()
{
  return 0; // intentionally empty: the game selects a function through startTicking/startWin/startLose/mute
}

uint8_t Buzzer::sleep()
{
  return 0; // intentionally empty: no low-power mode on this board
}

uint8_t Buzzer::wakeup()
{
  return 0; // intentionally empty
}

void Buzzer::startTicking(uint16_t periodMs)
{
  off();
  tickPeriodMs = (periodMs == 0) ? DEFAULT_TICK_PERIOD_MS : periodMs;
  rhythmShortMs = 0;
  tickHighTone = false; // the sequence restarts with the low tone, as TICK_A did in 1.2
  phase = Phase::WAIT;  // `timer` is kept on purpose: the next tick is due `periodMs` after the last pulse
  function = Function::TICK;
}

void Buzzer::startRhythm(uint16_t bits, uint16_t shortMs)
{
  startTicking(static_cast<uint16_t>(shortMs * RHYTHM_LONG_FACTOR * RHYTHM_PAUSE_FACTOR)); // a pause announces it
  rhythmBits = bits;
  rhythmShortMs = shortMs;
  rhythmIndex = 0;
}

uint16_t Buzzer::nextRhythmPause()
{
  const uint16_t longMs = static_cast<uint16_t>(rhythmShortMs * RHYTHM_LONG_FACTOR);
  if (rhythmIndex >= RHYTHM_BITS) {
    rhythmIndex = 0;
    return static_cast<uint16_t>(longMs * RHYTHM_PAUSE_FACTOR);
  }
  const bool isOne = ((rhythmBits >> (RHYTHM_BITS - 1 - rhythmIndex)) & 1U) != 0;
  rhythmIndex++;
  return isOne ? longMs : rhythmShortMs;
}

void Buzzer::startWin()
{
  off();
  noteIndex = 0; // `timer` is kept on purpose: the first note follows the last tick, as in 1.2
  function = Function::WIN;
}

void Buzzer::startLose()
{
  off();
  noteIndex = 0;
  phase = Phase::WAIT; // the first note starts at the next loop() call
  function = Function::LOSE;
}

void Buzzer::mute()
{
  off();
  function = Function::MUTE;
}

void Buzzer::requestBeep(uint32_t frequencyHz, uint16_t onMs, uint16_t offMs)
{
  beepHz = (frequencyHz == 0) ? DEFAULT_BEEP_HZ : frequencyHz;
  beepOnMs = onMs;
  beepOffMs = offMs;
  beepActive = true;
  beepSounding = false;
  beepStart = 0; // started by the next loop() call
}

void Buzzer::on(uint32_t frequencyHz)
{
  analogWriteFreq(frequencyHz);
  analogWrite(board::PIN_BUZZER, PWM_HALF);
}

void Buzzer::off()
{
  analogWrite(board::PIN_BUZZER, 0);
}

/* Plays a requested beep. Returns true while a beep is active, so the caller skips the function step. */
bool Buzzer::serviceBeep(uint32_t now)
{
  if (!beepActive) {
    return false;
  }
  if (beepStart == 0) { // start the on-time
    beepStart = now;
    beepSounding = true;
    on(beepHz);
  } else if (beepSounding && now - beepStart >= beepOnMs) { // on-time over, start the off-time
    beepStart = now;
    beepSounding = false;
    off();
  } else if (!beepSounding && now - beepStart >= beepOffMs) { // off-time over
    beepActive = false;
    return false;
  }
  return true;
}

/* One 5 ms pulse every tickPeriodMs, alternating 100 Hz and 200 Hz. The period is measured from the start of
   the previous pulse. A `timer` of 0 means "not started yet": the first pulse comes one period later. */
void Buzzer::stepTick(uint32_t now)
{
  switch (phase) {
  case Phase::WAIT:
    if (timer == 0) {
      timer = now;
    } else if (now - timer > tickPeriodMs) {
      timer = now;
      if (rhythmShortMs != 0) {
        tickPeriodMs = nextRhythmPause();
      }
      on(tickHighTone ? TICK_HIGH_HZ : TICK_LOW_HZ);
      tickHighTone = !tickHighTone;
      phase = Phase::ON;
    }
    break;
  case Phase::ON:
    if (now - timer >= TICK_PULSE_MS) {
      off();
      phase = Phase::WAIT;
    }
    break;
  case Phase::OFF: // not used by the tick
    phase = Phase::WAIT;
    break;
  }
}

/* The scale C..B, each note 5 ms on and 5 ms off, repeated for as long as LOSE is selected. */
void Buzzer::stepLose(uint32_t now)
{
  switch (phase) {
  case Phase::WAIT: // start the next note at once
    timer = now;
    on(pgm_read_word(&s_loseScale[noteIndex]));
    phase = Phase::ON;
    break;
  case Phase::ON:
    if (now - timer >= LOSE_NOTE_MS) {
      timer = now;
      off();
      phase = Phase::OFF;
    }
    break;
  case Phase::OFF:
    if (now - timer >= LOSE_NOTE_MS) {
      noteIndex = static_cast<uint8_t>((noteIndex + 1) % LOSE_SCALE_LENGTH);
      phase = Phase::WAIT;
    }
    break;
  }
}

/* The win tune: the next note every 200 ms without a gap, repeated. `timer` still holds the last tick, so the
   first note comes within 200 ms of startWin(); a `timer` of 0 means "never ticked" (1.2 did the same). */
void Buzzer::stepWin(uint32_t now)
{
  if (timer == 0) {
    timer = now;
  } else if (now - timer > WIN_NOTE_MS) {
    on(pgm_read_word(&s_winMelody[noteIndex]));
    noteIndex = static_cast<uint8_t>((noteIndex + 1) % WIN_MELODY_LENGTH);
    timer = now;
  }
}
