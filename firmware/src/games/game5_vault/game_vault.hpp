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
 * @file       : src/games/game5_vault/game_vault.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 5, Erik's memory: a leaked salted hash of a password that is made of facts about its owner, and a
 *               vault with a number that follows from the ones before. The rules are in VaultRules.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game5_vault/vault_rules.hpp>
#include <games/game_story.hpp>

/** @brief Game 5, Erik's memory. The login is one for the whole bomb: only one device can connect, by design. */
class GameVault : public GameStory {
public:
  static const GameInfo INFO; ///< What the dashboard tells about this game.

  /**
   * @brief Creates the game; nothing is touched before setup().
   * @param context What all games share.
   */
  explicit GameVault(const GameContext &context);

protected:
  void prepare() override;
  bool handlePage(ESP8266WebServer &server) override;

private:
  static constexpr uint8_t SALT_LENGTH = 8;  ///< Hex characters of the salt.
  static constexpr uint8_t HASH_LENGTH = 64; ///< A SHA-256 hash in hex.

  /**
   * @brief Sends the forgotten backup with the hash of the password.
   * @param server The web server that sends the answer.
   */
  void sendBackup(ESP8266WebServer &server);

  /**
   * @brief Handles the form with the password.
   * @param server The web server that holds the request and sends the answer.
   */
  void handleLogin(ESP8266WebServer &server);

  /**
   * @brief Handles the page of the vault, with or without a number.
   * @param server The web server that holds the request and sends the answer.
   */
  void handleVault(ESP8266WebServer &server);

  /**
   * @brief Sends the page of the vault with the used numbers.
   * @param server The web server that sends the page.
   * @param message A line above the form, a PROGMEM text; may be empty.
   */
  void sendVault(ESP8266WebServer &server, PGM_P message);

  VaultRules rules;
  char salt[SALT_LENGTH + 1]; ///< The salt of the hash, new for every game.
};

/* END OF FILE */
