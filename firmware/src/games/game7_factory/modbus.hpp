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
 * @file       : src/games/game7_factory/modbus.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: A small Modbus/TCP server for game 7, as pure logic without a network: it takes the bytes of a request
 *               and makes the bytes of the answer. Host-tested in test/test_plant/.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <stdint.h>

#include <games/game7_factory/plant.hpp>

/**
 * @brief Collects the bytes of one connection into requests and answers them from a Plant.
 *
 * Supported: read coils (1), read holding registers (3), read input registers (4, the same table), write one coil (5)
 * and write one register (6). Every other function gets the exception "illegal function". There is no login: that is
 * how Modbus is. No allocation, no Arduino.
 */
class Modbus {
public:
  static constexpr uint8_t HEADER_SIZE = 7;   ///< Transaction, protocol, length and unit.
  static constexpr uint8_t REQUEST_SIZE = 12; ///< Every supported request is this long.
  static constexpr uint16_t RESPONSE_MAX = HEADER_SIZE + 2 + 2 * Plant::REGISTER_COUNT; ///< All registers at once.

  /** @brief What feed() made of a byte. */
  enum class Result : uint8_t {
    MORE,     ///< The request is not complete yet.
    RESPONSE, ///< An answer is ready: response() and responseSize().
    INVALID   ///< This is not Modbus: close the connection.
  };

  /** @brief Creates an empty connection. */
  Modbus();

  /** @brief A new connection: forgets what is left of the old one. */
  void reset();

  /**
   * @brief Takes the next byte of the connection. The answer to the previous request must have been sent.
   * @param byte The byte.
   * @param plant The plant that the request reads or writes.
   * @return What it led to.
   */
  Result feed(uint8_t byte, Plant &plant);

  /**
   * @brief The answer, after feed() returned RESPONSE.
   * @return Its bytes, valid until the next feed().
   */
  const uint8_t *response() const;

  /**
   * @brief The length of the answer.
   * @return The number of bytes.
   */
  uint16_t responseSize() const;

private:
  /**
   * @brief Handles the complete request.
   * @param plant The plant that the request reads or writes.
   */
  void handle(Plant &plant);

  /**
   * @brief Answers a request to read coils or registers.
   * @param plant The plant.
   * @param function The function code.
   * @param address The first address.
   * @param count The number of coils or registers.
   */
  void read(const Plant &plant, uint8_t function, uint16_t address, uint16_t count);

  /**
   * @brief Fills in the header of the answer.
   * @param bodySize The number of bytes that follow the unit.
   */
  void finish(uint16_t bodySize);

  /**
   * @brief Makes the answer an exception.
   * @param code The Modbus exception code.
   */
  void fail(uint8_t code);

  uint16_t received; ///< Bytes of the current request so far.
  uint16_t expected; ///< Bytes of the whole request, known after the length field.
  uint16_t outSize;  ///< Bytes of the answer.
  uint8_t in[REQUEST_SIZE];
  uint8_t out[RESPONSE_MAX];
};

/* END OF FILE */
