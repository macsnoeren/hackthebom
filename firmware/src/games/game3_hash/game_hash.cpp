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
 * @file       : src/games/game3_hash/game_hash.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameHash, see src/games/game3_hash/game_hash.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code (plan 0004 step 1, ADR 0008).
 *               23-12-2026 (MS): INFO for the dashboard (plan 0004 step 2, ADR 0008).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <games/game3_hash/game_hash.hpp>

#include <bearssl/bearssl_hash.h>

#include <games/game3_hash/game_hash_pages.hpp>
#include <web_page.hpp>

namespace {

constexpr char SALT_SEPARATOR = '-'; // the salt is what follows it in "HTB-<chip id>"
constexpr char HEX_DIGITS[] = "0123456789abcdef";
constexpr uint8_t HEX_DIGIT_BITS = 4;
constexpr uint8_t HEX_DIGIT_MASK = 0x0F;

} // namespace

// The salt in the default access point name: the text behind the first separator, empty when there is none.
static const char *saltOf(const char *name)
{
  const char *separator = strchr(name, SALT_SEPARATOR);
  return (separator == nullptr) ? "" : separator + 1;
}

const GameInfo GameHash::INFO = {hash_info_uri, hash_info_title, hash_info_summary, hash_info_html};

GameHash::GameHash(const GameContext &context) : GameWires(context)
{
}

void GameHash::start()
{
  GameWires::start();
  char hash[HASH_CHARACTERS + 1];
  writeHash(hash);
  Serial.printf_P(PSTR("Hash: %s\n"), hash); // by design: the teacher compares it with /code
}

bool GameHash::handleWeb(ESP8266WebServer &server)
{
  if (web_page::isUri(server, PSTR("/code"))) {
    char hash[HASH_CHARACTERS + 1];
    writeHash(hash);
    web_page::sendPageWithTwoFields(server, code_hash_html, accessPointName(), hash);
    return true;
  }
  return GameWires::handleWeb(server);
}

void GameHash::writeHash(char (&hash)[HASH_CHARACTERS + 1]) const
{
  static_assert(HASH_CHARACTERS == 2 * br_sha256_SIZE, "two hex characters per byte");
  const char *code = wires.code();
  const char *salt = saltOf(context.accessPointName);

  uint8_t digest[br_sha256_SIZE];
  br_sha256_context sha256; // from BearSSL in the core; on the stack, no heap
  br_sha256_init(&sha256);
  br_sha256_update(&sha256, code, strlen(code));
  br_sha256_update(&sha256, salt, strlen(salt));
  br_sha256_out(&sha256, digest);

  for (uint8_t i = 0; i < br_sha256_SIZE; i++) {
    hash[2 * i] = HEX_DIGITS[digest[i] >> HEX_DIGIT_BITS];
    hash[2 * i + 1] = HEX_DIGITS[digest[i] & HEX_DIGIT_MASK];
  }
  hash[HASH_CHARACTERS] = '\0';
}

/* END OF FILE */
