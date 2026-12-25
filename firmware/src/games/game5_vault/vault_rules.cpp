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
 * @file       : src/games/game5_vault/vault_rules.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of VaultRules, see src/games/game5_vault/vault_rules.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <games/game5_vault/vault_rules.hpp>

#include <stddef.h>
#include <stdio.h>
#include <string.h>

namespace {

// What Erik loves and the years that matter to him. The page "service" of the website (htdocs/) tells the players the
// same, in four languages: a change here is a change there.
const char *const WORDS[] = {"Lontje", "Sofie", "Kwartel", "Ramona", "Tinus", "Merel"};
constexpr uint8_t WORD_COUNT = sizeof(WORDS) / sizeof(WORDS[0]);
constexpr uint16_t YEARS[] = {1974, 1998, 2003, 2017};
constexpr uint8_t YEAR_COUNT = sizeof(YEARS) / sizeof(YEARS[0]);

constexpr uint32_t MULTIPLIER_MIN = 1000; // small ones are easy to see
constexpr uint32_t MULTIPLIER_RANGE = 60000;

} // namespace

// Calculates every number from the one before it, starting with the first.
template <size_t COUNT> static void fillNumbers(uint32_t (&numbers)[COUNT], uint32_t multiplier, uint32_t increment)
{
  for (size_t i = 1; i < COUNT; i++) {
    const uint64_t product = static_cast<uint64_t>(multiplier) * numbers[i - 1]; // does not fit in 32 bits
    numbers[i] = static_cast<uint32_t>((product + increment) % VaultRules::MODULUS);
  }
}

VaultRules::VaultRules()
    : numbers{}, loginLockedAt(0), vaultLockedAt(0), secret{}, wrongNumbers(0), loginLocked(false), vaultLocked(false),
      loggedIn(false), opened(false)
{
}

void VaultRules::start(RandomFn randomFn)
{
  (void)snprintf(secret, sizeof(secret), "%s%u", WORDS[randomFn(WORD_COUNT)], // always fits: 7 + 4 characters
                 static_cast<unsigned>(YEARS[randomFn(YEAR_COUNT)]));

  const uint32_t multiplier = MULTIPLIER_MIN + randomFn(MULTIPLIER_RANGE);
  const uint32_t increment = randomFn(MODULUS);
  numbers[0] = randomFn(MODULUS);
  fillNumbers(numbers, multiplier, increment);
  if (numbers[1] == numbers[0]) { // the one start in MODULUS that repeats itself: take its neighbour instead
    numbers[0] = (numbers[0] + 1) % MODULUS;
    fillNumbers(numbers, multiplier, increment);
  }

  wrongNumbers = 0;
  loginLocked = false;
  vaultLocked = false;
  loggedIn = false;
  opened = false;
}

const char *VaultRules::password() const
{
  return secret;
}

uint32_t VaultRules::usedNumber(uint8_t index) const
{
  return numbers[(index < HISTORY) ? index : HISTORY - 1];
}

uint32_t VaultRules::nextNumber() const
{
  return numbers[HISTORY];
}

VaultRules::Result VaultRules::login(const char *attempt, uint32_t now)
{
  if (loginLocked && now - loginLockedAt < LOGIN_LOCK_MS) {
    return Result::LOCKED;
  }
  loginLocked = false;
  if (secret[0] != '\0' && strcmp(attempt, secret) == 0) {
    loggedIn = true;
    return Result::OPEN;
  }
  loginLocked = true;
  loginLockedAt = now;
  return Result::WRONG;
}

VaultRules::Result VaultRules::unlock(uint32_t number, uint32_t now)
{
  if (opened) {
    return Result::OPEN;
  }
  if (vaultLocked && now - vaultLockedAt < VAULT_LOCK_MS) {
    return Result::LOCKED;
  }
  vaultLocked = false;
  if (loggedIn && number == nextNumber()) {
    opened = true;
    return Result::OPEN;
  }
  wrongNumbers++;
  if (wrongNumbers >= VAULT_ATTEMPTS) {
    wrongNumbers = 0;
    vaultLocked = true;
    vaultLockedAt = now;
  }
  return Result::WRONG;
}

bool VaultRules::isLoggedIn() const
{
  return loggedIn;
}

bool VaultRules::isOpen() const
{
  return opened;
}

/* END OF FILE */
