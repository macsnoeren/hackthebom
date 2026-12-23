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
 * @file       : include/board.h
 * @author     : Maurice Snoeren (MS)
 * @description: The hardware facts of the HackTheBom board in one place: which pin carries which function,
 *               the I2C address of the display and the bus speeds. Every driver takes its pins from here;
 *               docs/DESIGN.md section 1 mirrors this file. Board: WeMos D1 mini Lite (ESP8266, 1 MB flash),
 *               PlatformIO `d1_mini_lite`, pin names D0..D8 and A0 from the d1_mini variant.
 * @date       : 22-12-2026
 * @version    : 1.0
 * @updates    : 22-12-2026 (MS): Initial code (plan 0001 step 3).
 *               22-12-2026 (MS): I2C pins are passed to Wire.begin() by the Timer (plan 0001 step 8).
 * @todo       :
 */
#include <Arduino.h>

namespace board {

// Passive buzzer between this pin and GND, driven with analogWrite (PWM).
constexpr uint8_t PIN_BUZZER = D8;

// Push button between this pin and GND; internal pull-up, pressed = LOW.
constexpr uint8_t PIN_BUTTON = D3;

// The five defuse wires, numbered as the game numbers them (1..5).
// Wire 1 goes to 3V3 and is read with the ADC: intact when the reading is high.
constexpr uint8_t PIN_WIRE_1 = A0;
// Wire 2 goes to GND with an external 100 kOhm pull-up to 3V3: intact when LOW.
constexpr uint8_t PIN_WIRE_2 = D0;
// Wires 3, 4 and 5 go to GND with the internal pull-up: intact when LOW.
constexpr uint8_t PIN_WIRE_3 = D5;
constexpr uint8_t PIN_WIRE_4 = D6;
constexpr uint8_t PIN_WIRE_5 = D7;

// 7-segment display (HT16K33) on the I2C bus; the Timer driver passes these pins to Wire.begin() (they are
// also the defaults of the variant).
constexpr uint8_t PIN_I2C_SDA = D2;
constexpr uint8_t PIN_I2C_SCL = D1;
constexpr uint8_t DISPLAY_I2C_ADDRESS = 0x70;
constexpr uint32_t I2C_CLOCK_HZ = 400000;

// Serial console (USB), also platformio.ini monitor_speed.
constexpr uint32_t SERIAL_BAUD = 115200;

} // namespace board
