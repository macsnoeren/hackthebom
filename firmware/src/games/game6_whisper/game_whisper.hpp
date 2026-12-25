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
 * @file       : src/games/game6_whisper/game_whisper.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 6, the bomb that talks too much: a name that flashes on the display, a PIN check that takes longer
 *               for every right digit, and a ticking that carries the wire code. The rules are in PinRules.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <ESP8266WiFi.h>

#include <games/game6_whisper/pin_rules.hpp>
#include <games/game_story.hpp>

/**
 * @brief Game 6, the bomb that talks too much.
 *
 * The answer to a PIN is late on purpose. It does not wait: handlePage() keeps the connection and run() sends the
 * answer when it is time. One answer can be on its way; a new PIN replaces it.
 */
class GameWhisper : public GameStory {
public:
  static const GameInfo INFO; ///< What the dashboard tells about this game.

  /**
   * @brief Creates the game; nothing is touched before setup().
   * @param context What all games share.
   */
  explicit GameWhisper(const GameContext &context);

  /**
   * @brief The wires of game 1, the late answer and the time for the next flash.
   * @param now The current millis() value.
   */
  void run(uint32_t now) override;

  /**
   * @brief The name of the user, every FLASH_PERIOD_MS until somebody is logged in.
   * @return The name, or nullptr when it is not time for it.
   */
  const char *takeFlashText() override;

protected:
  void prepare() override;
  bool handlePage(ESP8266WebServer &server) override;

  /** @brief After a mistake the rhythm goes on at double speed, so the code can still be heard. */
  void startMistakeTicking() override;

private:
  static constexpr uint32_t FLASH_PERIOD_MS = 5000;     ///< Time between two flashes of the name.
  static constexpr uint16_t RHYTHM_SHORT_MS = 400;      ///< The pause of a 0 in the ticking; a 1 takes twice as long.
  static constexpr uint16_t RHYTHM_SHORT_FAST_MS = 200; ///< The same after a mistake.

  /**
   * @brief Handles the form with the name and the PIN.
   * @param server The web server that holds the request and sends the answer.
   */
  void handleLogin(ESP8266WebServer &server);

  /**
   * @brief Starts the ticking with the wire code in it.
   * @param shortMs The pause of a 0.
   */
  void startCodeRhythm(uint16_t shortMs);

  PinRules rules;
  WiFiClient lateClient; ///< The connection that waits for the answer to its PIN.
  uint32_t lateSince;    ///< Time the PIN came in.
  uint32_t flashedAt;    ///< Time of the last flash.
  uint16_t lateMs;       ///< How long the answer takes; 0 when nobody waits.
  bool lateIsRight;      ///< The PIN was right.
  bool flashDue;         ///< It is time to flash the name.
  bool loggedIn;         ///< Somebody gave the right name and PIN.
};

/* END OF FILE */
