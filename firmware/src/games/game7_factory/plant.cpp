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
 * @file       : src/games/game7_factory/plant.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of Plant, see src/games/game7_factory/plant.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game7_factory/plant.hpp>

namespace {

constexpr uint32_t MILLI = 1000;
constexpr uint16_t START_PRESSURE_KPA = 800;
constexpr uint16_t MAX_PRESSURE_KPA = 1000; // a relief valve keeps it there
constexpr uint8_t START_PUMP = 80;
constexpr uint8_t START_VALVE = 30;
constexpr uint8_t PERCENT = 100;

// One step: the pump adds PUMP_MILLI per percent, the valve lets out 1/60 of the pressure when it is fully open. The
// start values are in balance: 80 * 50 = 800000 * 30 / 6000. Pump off and valve open goes from 800 to 100 kPa in
// about a minute.
constexpr uint32_t PUMP_MILLI = 50;
constexpr uint32_t VALVE_DIVISOR = 60UL * PERCENT;

constexpr uint16_t BASE_TEMPERATURE = 40;
constexpr uint16_t KPA_PER_DEGREE = 20;

} // namespace

Plant::Plant() : pressureMilli(0), codeValue(0), pump(0), valve(0), maintenance(false), tripped(false)
{
  resetProcess();
}

void Plant::start(uint16_t code)
{
  codeValue = code;
  tripped = false;
  resetProcess();
}

void Plant::resetProcess()
{
  pressureMilli = START_PRESSURE_KPA * MILLI;
  pump = START_PUMP;
  valve = START_VALVE;
  maintenance = false;
}

void Plant::step()
{
  const uint32_t out = pressureMilli * valve / VALVE_DIVISOR; // at most 1/60 of the pressure
  pressureMilli = pressureMilli - out + pump * PUMP_MILLI;
  if (pressureMilli > MAX_PRESSURE_KPA * MILLI) {
    pressureMilli = MAX_PRESSURE_KPA * MILLI;
  }
  if (pressureKpa() >= MAINTENANCE_LIMIT_KPA) {
    maintenance = false; // the pressure came back: the mode ends, without a trip
  }
}

uint16_t Plant::readRegister(uint16_t address) const
{
  switch (address) {
  case REGISTER_PRESSURE:
    return pressureKpa();
  case REGISTER_TEMPERATURE:
    return temperature();
  case REGISTER_FLOW:
    return static_cast<uint16_t>(pump * valve / PERCENT);
  case REGISTER_PUMP:
    return pump;
  case REGISTER_VALVE:
    return valve;
  case REGISTER_LIMIT:
    return MAINTENANCE_LIMIT_KPA;
  case REGISTER_CODE:
    return maintenance ? codeValue : 0;
  default:
    return 0;
  }
}

bool Plant::readCoil(uint16_t address) const
{
  return address == COIL_MAINTENANCE && maintenance;
}

Plant::Write Plant::writeRegister(uint16_t address, uint16_t value)
{
  if (address != REGISTER_PUMP && address != REGISTER_VALVE) {
    return Write::NO_SUCH_ADDRESS;
  }
  if (value > PERCENT) {
    return Write::BAD_VALUE;
  }
  if (address == REGISTER_PUMP) {
    pump = static_cast<uint8_t>(value);
  } else {
    valve = static_cast<uint8_t>(value);
  }
  return Write::DONE;
}

Plant::Write Plant::writeCoil(uint16_t address, bool value)
{
  if (address != COIL_MAINTENANCE) {
    return Write::NO_SUCH_ADDRESS;
  }
  if (!value) {
    maintenance = false;
  } else if (pressureKpa() < MAINTENANCE_LIMIT_KPA) {
    maintenance = true;
  } else {
    resetProcess();
    tripped = true;
  }
  return Write::DONE;
}

uint16_t Plant::pressureKpa() const
{
  return static_cast<uint16_t>(pressureMilli / MILLI);
}

uint16_t Plant::temperature() const
{
  return static_cast<uint16_t>(BASE_TEMPERATURE + pressureKpa() / KPA_PER_DEGREE);
}

bool Plant::isMaintenance() const
{
  return maintenance;
}

bool Plant::takeTrip()
{
  const bool result = tripped;
  tripped = false;
  return result;
}

/* END OF FILE */
