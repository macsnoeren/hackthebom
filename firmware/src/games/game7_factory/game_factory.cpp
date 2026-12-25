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
 * @file       : src/games/game7_factory/game_factory.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameFactory, see src/games/game7_factory/game_factory.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game7_factory/game_factory.hpp>

#include <games/game7_factory/game_factory_pages.hpp>
#include <web_page.hpp>

namespace {

constexpr int HEX_BASE = 16;
constexpr uint8_t ROW_SIZE = 64;      // one row of the table with its number
constexpr uint8_t BYTES_PER_RUN = 64; // so one iteration of loop() stays short

} // namespace

const GameInfo GameFactory::INFO = {factory_info_uri, factory_info_title, factory_info_summary, factory_info_html};

GameFactory::GameFactory(const GameContext &context)
    : GameStory(context), plant(), modbus(), modbusServer(MODBUS_PORT), modbusClient(), steppedAt(0), trips(0)
{
}

void GameFactory::prepare()
{
  plant.start(static_cast<uint16_t>(strtoul(wires.code(), nullptr, HEX_BASE)));
  steppedAt = millis();
  trips = 0;
  modbusServer.begin(); // DYN-ALLOC-OK: the core allocates the listening socket, once per power cycle.
}

void GameFactory::run(uint32_t now)
{
  GameStory::run(now);
  if (now - steppedAt >= Plant::STEP_MS) {
    steppedAt += Plant::STEP_MS; // a fixed grid: a late step is made up for
    plant.step();
  }
  runModbus();
}

void GameFactory::runModbus()
{
  if (modbusServer.hasClient()) {
    modbusClient = modbusServer.accept(); // DYN-ALLOC-OK: the core allocates a connection when a client makes one.
    modbus.reset();
  }
  for (uint8_t i = 0; i < BYTES_PER_RUN && modbusClient.available() > 0; i++) {
    switch (modbus.feed(static_cast<uint8_t>(modbusClient.read()), plant)) {
    case Modbus::Result::MORE:
      break;
    case Modbus::Result::RESPONSE:
      (void)modbusClient.write(modbus.response(), modbus.responseSize()); // a client that is gone needs no answer
      return;                                                             // one request per run
    case Modbus::Result::INVALID:
      modbusClient = WiFiClient(); // closes the connection without waiting
      return;
    }
  }
}

uint8_t GameFactory::takePenaltyMinutes()
{
  if (!plant.takeTrip()) {
    return 0;
  }
  trips++;
  context.buzzer.requestBeep(Buzzer::WIRE_WRONG_HZ, Buzzer::WIRE_BEEP_MS, Buzzer::WIRE_BEEP_MS);
  Serial.println(F("Safety trip: 5 minutes lost"));
  return Plant::PENALTY_MINUTES;
}

bool GameFactory::handlePage(ESP8266WebServer &server)
{
  if (!web_page::isUri(server, PSTR("/"))) {
    return false;
  }
  char row[ROW_SIZE];
  beginPage(server, factory_title);
  server.sendContent_P(factory_begin);
  (void)snprintf_P(row, sizeof(row), factory_pressure, plant.pressureKpa()); // the rows always fit
  server.sendContent(row, strlen(row));
  (void)snprintf_P(row, sizeof(row), factory_temperature, plant.temperature());
  server.sendContent(row, strlen(row));
  server.sendContent_P(plant.isMaintenance() ? factory_maintenance_on : factory_maintenance_off);
  (void)snprintf_P(row, sizeof(row), factory_trips, trips);
  server.sendContent(row, strlen(row));
  server.sendContent_P(factory_end);
  endPage(server);
  return true;
}

/* END OF FILE */
