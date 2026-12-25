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
 * @file       : src/games/game7_factory/modbus.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of Modbus, see src/games/game7_factory/modbus.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game7_factory/modbus.hpp>

namespace {

// Places in a request and in an answer.
constexpr uint8_t AT_PROTOCOL = 2;
constexpr uint8_t AT_LENGTH = 4;
constexpr uint8_t AT_FUNCTION = 7;
constexpr uint8_t AT_ADDRESS = 8;
constexpr uint8_t AT_VALUE = 10;
constexpr uint8_t AT_COUNT = 8; // answer to a read: the number of data bytes
constexpr uint8_t AT_DATA = 9;

constexpr uint8_t LENGTH_OFFSET = 6; // the length field counts the bytes after itself
constexpr uint16_t LENGTH_MIN = 2;   // unit and function
constexpr uint16_t LENGTH_MAX = 254;

constexpr uint8_t READ_COILS = 1;
constexpr uint8_t READ_HOLDING_REGISTERS = 3;
constexpr uint8_t READ_INPUT_REGISTERS = 4;
constexpr uint8_t WRITE_COIL = 5;
constexpr uint8_t WRITE_REGISTER = 6;

constexpr uint8_t EXCEPTION_FLAG = 0x80;
constexpr uint8_t ILLEGAL_FUNCTION = 1;
constexpr uint8_t ILLEGAL_ADDRESS = 2;
constexpr uint8_t ILLEGAL_VALUE = 3;

constexpr uint16_t COIL_ON = 0xFF00;
constexpr uint16_t COIL_OFF = 0x0000;

constexpr uint8_t BYTE_BITS = 8;
constexpr uint8_t BYTE_MASK = 0xFF;

} // namespace

static uint16_t readWord(const uint8_t *bytes)
{
  return static_cast<uint16_t>((bytes[0] << BYTE_BITS) | bytes[1]);
}

static void writeWord(uint8_t *bytes, uint16_t value)
{
  bytes[0] = static_cast<uint8_t>(value >> BYTE_BITS);
  bytes[1] = static_cast<uint8_t>(value & BYTE_MASK);
}

Modbus::Modbus() : received(0), expected(HEADER_SIZE), outSize(0), in{}, out{}
{
}

void Modbus::reset()
{
  received = 0;
  expected = HEADER_SIZE;
  outSize = 0;
}

Modbus::Result Modbus::feed(uint8_t byte, Plant &plant)
{
  if (received < REQUEST_SIZE) {
    in[received] = byte; // what does not fit belongs to a function that is not supported anyway
  }
  received++;
  if (received < HEADER_SIZE) {
    return Result::MORE;
  }
  if (received == HEADER_SIZE) {
    const uint16_t length = readWord(&in[AT_LENGTH]);
    if (readWord(&in[AT_PROTOCOL]) != 0 || length < LENGTH_MIN || length > LENGTH_MAX) {
      return Result::INVALID;
    }
    expected = static_cast<uint16_t>(LENGTH_OFFSET + length);
  }
  if (received < expected) {
    return Result::MORE;
  }
  handle(plant);
  received = 0;
  expected = HEADER_SIZE;
  return Result::RESPONSE;
}

const uint8_t *Modbus::response() const
{
  return out;
}

uint16_t Modbus::responseSize() const
{
  return outSize;
}

void Modbus::handle(Plant &plant)
{
  for (uint8_t i = 0; i < HEADER_SIZE; i++) {
    out[i] = in[i]; // the transaction, the protocol and the unit come back; finish() sets the length
  }
  const uint8_t function = in[AT_FUNCTION];
  out[AT_FUNCTION] = function;
  if (function != READ_COILS && function != READ_HOLDING_REGISTERS && function != READ_INPUT_REGISTERS &&
      function != WRITE_COIL && function != WRITE_REGISTER) {
    fail(ILLEGAL_FUNCTION);
    return;
  }
  if (expected != REQUEST_SIZE) {
    fail(ILLEGAL_VALUE);
    return;
  }

  const uint16_t address = readWord(&in[AT_ADDRESS]);
  const uint16_t value = readWord(&in[AT_VALUE]);
  if (function != WRITE_COIL && function != WRITE_REGISTER) {
    read(plant, function, address, value);
    return;
  }
  if (function == WRITE_COIL && value != COIL_ON && value != COIL_OFF) {
    fail(ILLEGAL_VALUE);
    return;
  }
  const Plant::Write result =
      (function == WRITE_COIL) ? plant.writeCoil(address, value == COIL_ON) : plant.writeRegister(address, value);
  if (result != Plant::Write::DONE) {
    fail(result == Plant::Write::BAD_VALUE ? ILLEGAL_VALUE : ILLEGAL_ADDRESS);
    return;
  }
  writeWord(&out[AT_ADDRESS], address); // the answer to a write repeats the request
  writeWord(&out[AT_VALUE], value);
  finish(REQUEST_SIZE - HEADER_SIZE);
}

void Modbus::read(const Plant &plant, uint8_t function, uint16_t address, uint16_t count)
{
  const bool coils = function == READ_COILS;
  const uint16_t available = coils ? Plant::COIL_COUNT : Plant::REGISTER_COUNT;
  if (count == 0) {
    fail(ILLEGAL_VALUE);
    return;
  }
  if (address >= available || count > available - address) {
    fail(ILLEGAL_ADDRESS);
    return;
  }
  const uint8_t dataBytes = static_cast<uint8_t>(coils ? (count + BYTE_BITS - 1) / BYTE_BITS : 2 * count);
  out[AT_COUNT] = dataBytes;
  for (uint8_t i = 0; i < dataBytes; i++) {
    out[AT_DATA + i] = 0;
  }
  for (uint16_t i = 0; i < count; i++) {
    const uint16_t at = static_cast<uint16_t>(address + i);
    if (!coils) {
      writeWord(&out[AT_DATA + 2 * i], plant.readRegister(at));
    } else if (plant.readCoil(at)) {
      out[AT_DATA + i / BYTE_BITS] = static_cast<uint8_t>(out[AT_DATA + i / BYTE_BITS] | (1U << (i % BYTE_BITS)));
    }
  }
  finish(static_cast<uint16_t>(2 + dataBytes)); // function, count, data
}

void Modbus::finish(uint16_t bodySize)
{
  writeWord(&out[AT_LENGTH], static_cast<uint16_t>(bodySize + 1)); // and the unit
  outSize = static_cast<uint16_t>(HEADER_SIZE + bodySize);
}

void Modbus::fail(uint8_t code)
{
  out[AT_FUNCTION] = static_cast<uint8_t>(in[AT_FUNCTION] | EXCEPTION_FLAG);
  out[AT_FUNCTION + 1] = code;
  finish(2); // function and code
}

/* END OF FILE */
