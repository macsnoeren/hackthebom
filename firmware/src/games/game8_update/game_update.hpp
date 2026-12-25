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
 * @file       : src/games/game8_update/game_update.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 8, the forged update: two settings files with the same key stream and an update that is guarded by
 * a checksum instead of a signature. The rules are in SettingsFile.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game8_update/settings_file.hpp>
#include <games/game_story.hpp>

/** @brief Game 8, the forged update. An accepted update opens the page with the wire code for the rest of the game. */
class GameUpdate : public GameStory {
public:
  static const GameInfo INFO; ///< What the dashboard tells about this game.

  /**
   * @brief Creates the game; nothing is touched before setup().
   * @param context What all games share.
   */
  explicit GameUpdate(const GameContext &context);

protected:
  void prepare() override;
  bool handlePage(ESP8266WebServer &server) override;

private:
  static constexpr size_t UPDATE_TEXT_MAX = 1024; ///< A longer update is refused without looking at it.

  /**
   * @brief Sends the page with the two encrypted files and the form.
   * @param server The web server that sends the page.
   * @param message A line at the top, a PROGMEM text; may be empty.
   */
  void sendUpdatePage(ESP8266WebServer &server, PGM_P message);

  /**
   * @brief Sends an encrypted file as hex.
   * @param server The web server that sends the page.
   * @param current true for the current settings, false for the standard settings.
   */
  void sendEncrypted(ESP8266WebServer &server, bool current);

  /**
   * @brief Judges the update in the request and answers it.
   * @param server The web server that holds the request and sends the answer.
   */
  void handleUpdate(ESP8266WebServer &server);

  SettingsFile settings;
  bool accepted; ///< An update with show_code=1 was accepted.
};

/* END OF FILE */
