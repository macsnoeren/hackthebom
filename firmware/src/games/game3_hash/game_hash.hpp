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
 * @file       : src/games/game3_hash/game_hash.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: Game 3, the hashed wire code (minor): game 1, but the page /code shows a salted SHA-256 hash instead of
 *               the readable wire code. The players work out the code from the hash and then cut the wires. The
 *               rules, the sounds, the pages / and /admin, the password and the Wires driver are those of
 *               GameWires; this module has only the hash and its own page /code (ADR 0008).
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code (plan 0004 step 1, ADR 0008).
 *               23-12-2026 (MS): INFO for the dashboard (plan 0004 step 2, ADR 0008).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <games/game1_wires/game_wires.hpp>

/**
 * @brief Game 3, the hashed wire code: GameWires with a hash on /code.
 *
 * The hash is the SHA-256 of the text "<code><salt>": the four upper-case hex characters of the wire code, directly
 * followed by the salt, the decimal chip id behind "HTB-" in the default access point name. It is written as 64
 * lower-case hex characters. Example: code 388D on HTB-1234567 is the SHA-256 of "388D1234567". The manual on the
 * website (htdocs/) tells the players the same: a change here is a change there.
 *
 * Weak by design (ADR 0008): few possible codes, a fast hash and a salt that everybody can see.
 */
class GameHash : public GameWires {
public:
  static const GameInfo INFO; ///< What the dashboard tells about this game; without it that of game 1 would show.

  /**
   * @brief Creates the game; nothing is touched before setup().
   * @param context What all games share.
   */
  explicit GameHash(const GameContext &context);

  /** @brief Starts game 1 with a fresh code, printed on the serial port, and prints the hash of it as well. */
  void start() override;

  /**
   * @brief Answers the page /code with the hash of the current wire code; the other pages are those of GameWires.
   * @param server The web server that holds the request and sends the answer.
   * @return true when the request was answered.
   */
  bool handleWeb(ESP8266WebServer &server) override;

private:
  static constexpr uint8_t HASH_CHARACTERS = 64; ///< A SHA-256 hash in hex, without the closing zero.

  /**
   * @brief Calculates the hash of the current wire code. Not stored, so it never differs from the code.
   * @param hash Gets the hash, NUL-terminated.
   */
  void writeHash(char (&hash)[HASH_CHARACTERS + 1]) const;
};

/* END OF FILE */
