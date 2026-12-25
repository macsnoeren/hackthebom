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
 * @file       : src/games/game5_vault/game_vault.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of GameVault, see src/games/game5_vault/game_vault.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game5_vault/game_vault.hpp>

#include <bearssl/bearssl_hash.h>

#include <games/game5_vault/game_vault_pages.hpp>
#include <web_page.hpp>

namespace {

constexpr char HEX_DIGITS[] = "0123456789abcdef";
constexpr uint8_t HEX_RANGE = 16;
constexpr uint8_t HEX_DIGIT_BITS = 4;
constexpr uint8_t HEX_DIGIT_MASK = 0x0F;
constexpr uint8_t NUMBER_SIZE = 8; // a number of the vault as text, with an end of line and the closing zero
constexpr int DECIMAL = 10;
constexpr int STATUS_OK = 200;

} // namespace

const GameInfo GameVault::INFO = {vault_info_uri, vault_info_title, vault_info_summary, vault_info_html};

GameVault::GameVault(const GameContext &context) : GameStory(context), rules(), salt{}
{
}

void GameVault::prepare()
{
  rules.start(randomBelow);
  for (uint8_t i = 0; i < SALT_LENGTH; i++) {
    salt[i] = HEX_DIGITS[randomBelow(HEX_RANGE)];
  }
  salt[SALT_LENGTH] = '\0';
  Serial.printf_P(PSTR("Password: %s\n"), rules.password());
  Serial.printf_P(PSTR("Vault number: %u\n"), static_cast<unsigned>(rules.nextNumber()));
}

bool GameVault::handlePage(ESP8266WebServer &server)
{
  if (web_page::isUri(server, PSTR("/"))) {
    sendPage(server, vault_home_title, vault_login_form);
    return true;
  }
  if (web_page::isUri(server, PSTR("/robots.txt"))) {
    server.send_P(STATUS_OK, PSTR("text/plain"), vault_robots);
    return true;
  }
  if (web_page::isUri(server, PSTR("/backup/users.txt"))) {
    sendBackup(server);
    return true;
  }
  if (web_page::isUri(server, PSTR("/login"))) {
    handleLogin(server);
    return true;
  }
  if (web_page::isUri(server, PSTR("/vault"))) {
    handleVault(server);
    return true;
  }
  return false;
}

void GameVault::sendBackup(ESP8266WebServer &server)
{
  static_assert(HASH_LENGTH == 2 * br_sha256_SIZE, "two hex characters per byte");
  uint8_t digest[br_sha256_SIZE];
  br_sha256_context sha256; // from BearSSL in the core; on the stack, no heap
  br_sha256_init(&sha256);
  br_sha256_update(&sha256, salt, strlen(salt));
  br_sha256_update(&sha256, rules.password(), strlen(rules.password()));
  br_sha256_out(&sha256, digest);

  char hash[HASH_LENGTH + 1];
  for (uint8_t i = 0; i < br_sha256_SIZE; i++) {
    hash[2 * i] = HEX_DIGITS[digest[i] >> HEX_DIGIT_BITS];
    hash[2 * i + 1] = HEX_DIGITS[digest[i] & HEX_DIGIT_MASK];
  }
  hash[HASH_LENGTH] = '\0';

  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send_P(STATUS_OK, PSTR("text/plain"), PSTR(""));
  server.sendContent_P(vault_backup_begin);
  server.sendContent(salt, SALT_LENGTH);
  server.sendContent_P(vault_backup_separator);
  server.sendContent(hash, HASH_LENGTH);
  server.sendContent_P(vault_backup_end);
}

void GameVault::handleLogin(ESP8266WebServer &server)
{
  char password[VaultRules::PASSWORD_MAX + 2]; // one more, so that a password that is too long stays wrong
  // DYN-ALLOC-OK: server.arg() returns a core String; copied once into the bounded buffer and dropped.
  (void)strlcpy(password, server.arg("password").c_str(), sizeof(password)); // see above
  const VaultRules::Result result =
      (password[0] == '\0') ? VaultRules::Result::LOCKED : rules.login(password, millis());
  if (password[0] != '\0' && result == VaultRules::Result::OPEN) {
    sendVault(server, vault_no_message);
    return;
  }
  beginPage(server, vault_home_title);
  if (password[0] != '\0') {
    server.sendContent_P(result == VaultRules::Result::LOCKED ? vault_login_locked : vault_login_wrong);
  }
  server.sendContent_P(vault_login_form);
  endPage(server);
}

void GameVault::handleVault(ESP8266WebServer &server)
{
  if (!rules.isLoggedIn()) {
    sendPage(server, vault_home_title, vault_login_form);
    return;
  }
  if (rules.isOpen()) {
    sendCodePage(server);
    return;
  }
  char number[NUMBER_SIZE];
  // DYN-ALLOC-OK: server.arg() returns a core String; copied once into the bounded buffer and dropped.
  (void)strlcpy(number, server.arg("number").c_str(), sizeof(number)); // a longer number is wrong anyway
  if (isdigit(static_cast<unsigned char>(number[0])) == 0) {
    sendVault(server, vault_no_message);
    return;
  }
  switch (rules.unlock(strtoul(number, nullptr, DECIMAL), millis())) {
  case VaultRules::Result::OPEN:
    sendCodePage(server);
    break;
  case VaultRules::Result::WRONG:
    sendVault(server, vault_number_wrong);
    break;
  case VaultRules::Result::LOCKED:
    sendVault(server, vault_number_locked);
    break;
  }
}

void GameVault::sendVault(ESP8266WebServer &server, PGM_P message)
{
  beginPage(server, vault_title);
  server.sendContent_P(message);
  server.sendContent_P(vault_numbers_begin);
  for (uint8_t i = 0; i < VaultRules::HISTORY; i++) {
    char number[NUMBER_SIZE];
    (void)snprintf_P(number, sizeof(number), PSTR("%u\n"), static_cast<unsigned>(rules.usedNumber(i))); // always fits
    server.sendContent(number, strlen(number));
  }
  server.sendContent_P(vault_numbers_end);
  endPage(server);
}

/* END OF FILE */
