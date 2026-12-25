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
 * @file       : src/games/game7_factory/plant.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The plant of game 7 (the factory under pressure), as pure logic without any hardware: a vessel with a
 *               pump and a valve, its safety system and its Modbus registers. Host-tested in test/test_plant/.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <stdint.h>

/**
 * @brief The rules of game 7: the code is in a register, but only in maintenance mode and only at a low pressure.
 *
 * Call step() every STEP_MS. The registers are one table for reading; two of them can be written. Switching the
 * maintenance mode on at too high a pressure trips the safety system: the plant goes back to its start and the players
 * lose time. No allocation, no Arduino, no output.
 */
class Plant {
public:
  static constexpr uint16_t STEP_MS = 500; ///< Time between two calls of step().

  static constexpr uint16_t REGISTER_COUNT = 64; ///< Registers 0..63 exist; the ones without a meaning read 0.
  static constexpr uint16_t COIL_COUNT = 16;     ///< Coils 0..15 exist; the ones without a meaning read 0.

  // The addresses. The page "service" of the website has an older table in which all of them are 10 lower, on purpose.
  static constexpr uint16_t REGISTER_PRESSURE = 10;    ///< Pressure in kPa.
  static constexpr uint16_t REGISTER_TEMPERATURE = 11; ///< Temperature in degrees Celsius.
  static constexpr uint16_t REGISTER_FLOW = 12;        ///< Flow in litres per minute.
  static constexpr uint16_t REGISTER_PUMP = 20;        ///< Speed of the pump in percent; can be written.
  static constexpr uint16_t REGISTER_VALVE = 21;       ///< Opening of the valve in percent; can be written.
  static constexpr uint16_t REGISTER_LIMIT = 22;       ///< Highest pressure for maintenance in kPa.
  static constexpr uint16_t REGISTER_CODE = 30;        ///< The wire code in maintenance mode, 0 otherwise.
  static constexpr uint16_t COIL_MAINTENANCE = 10;     ///< The maintenance mode; can be written.

  static constexpr uint16_t MAINTENANCE_LIMIT_KPA = 100; ///< Maintenance mode is safe below this pressure.
  static constexpr uint8_t PENALTY_MINUTES = 5;          ///< What a trip of the safety system costs.

  /** @brief What writing did. */
  enum class Write : uint8_t { DONE, NO_SUCH_ADDRESS, BAD_VALUE };

  /** @brief Creates a plant at its start values. */
  Plant();

  /**
   * @brief Starts a game: the start values, and the code for the register.
   * @param code The value of the wire code.
   */
  void start(uint16_t code);

  /** @brief Lets STEP_MS pass in the vessel. */
  void step();

  /**
   * @brief Reads a register.
   * @param address The address, below REGISTER_COUNT.
   * @return Its value; 0 for a register without a meaning.
   */
  uint16_t readRegister(uint16_t address) const;

  /**
   * @brief Reads a coil.
   * @param address The address, below COIL_COUNT.
   * @return Its value; false for a coil without a meaning.
   */
  bool readCoil(uint16_t address) const;

  /**
   * @brief Writes a register.
   * @param address The address; only the pump and the valve can be written.
   * @param value 0..100 percent.
   * @return What happened.
   */
  Write writeRegister(uint16_t address, uint16_t value);

  /**
   * @brief Writes a coil. Maintenance mode at too high a pressure trips the safety system instead.
   * @param address The address; only COIL_MAINTENANCE can be written.
   * @param value On or off.
   * @return What happened; DONE as well for a trip.
   */
  Write writeCoil(uint16_t address, bool value);

  /**
   * @brief The pressure in the vessel.
   * @return The pressure in kPa.
   */
  uint16_t pressureKpa() const;

  /**
   * @brief The temperature of the vessel.
   * @return The temperature in degrees Celsius.
   */
  uint16_t temperature() const;

  /**
   * @brief Whether the maintenance mode is on.
   * @return true when it is.
   */
  bool isMaintenance() const;

  /**
   * @brief Whether the safety system has tripped since the last call.
   * @return true once per trip.
   */
  bool takeTrip();

private:
  /** @brief Puts the vessel, the pump and the valve at their start values. */
  void resetProcess();

  uint32_t pressureMilli; ///< Pressure in thousandths of a kPa, so that small steps count.
  uint16_t codeValue;     ///< The wire code.
  uint8_t pump;           ///< Percent.
  uint8_t valve;          ///< Percent.
  bool maintenance;
  bool tripped;
};

/* END OF FILE */
