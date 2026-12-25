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
 * @file       : src/games/game7_factory/game_factory.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 7, the factory under pressure: a plant that is read and controlled over Modbus/TCP. The plant with
 *               its registers is Plant, the protocol is Modbus.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <ESP8266WiFi.h>

#include <games/game7_factory/modbus.hpp>
#include <games/game7_factory/plant.hpp>
#include <games/game_story.hpp>

/**
 * @brief Game 7, the factory under pressure.
 *
 * The Modbus server is open from the start of the game. One connection at a time: a new one replaces the old one.
 */
class GameFactory : public GameStory {
public:
  static const GameInfo INFO;                  ///< What the dashboard tells about this game.
  static constexpr uint16_t MODBUS_PORT = 502; ///< The standard port of Modbus/TCP.

  /**
   * @brief Creates the game; nothing is touched before setup().
   * @param context What all games share.
   */
  explicit GameFactory(const GameContext &context);

  /**
   * @brief The wires of game 1, the plant and at most one Modbus request.
   * @param now The current millis() value.
   */
  void run(uint32_t now) override;

  /**
   * @brief The price of maintenance under pressure.
   * @return Plant::PENALTY_MINUTES once per trip of the safety system, otherwise 0.
   */
  uint8_t takePenaltyMinutes() override;

protected:
  void prepare() override;
  bool handlePage(ESP8266WebServer &server) override;

private:
  /** @brief Takes a new connection and answers at most one request. */
  void runModbus();

  Plant plant;
  Modbus modbus;
  WiFiServer modbusServer;
  WiFiClient modbusClient; ///< The Modbus connection, if there is one.
  uint32_t steppedAt;      ///< Time of the last step of the plant.
  uint8_t trips;           ///< Trips in this game, for the page.
};

/* END OF FILE */
