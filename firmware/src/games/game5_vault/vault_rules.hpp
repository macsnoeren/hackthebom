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
 * @file       : src/games/game5_vault/vault_rules.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The rules of game 5 (Erik's memory), as pure logic without any hardware: the password made of a word
 *               and a year, the predictable numbers of the vault and the locks. Host-tested in test/test_vault_rules/.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 24-12-2026 (MS): Initial code (plan 0005, ADR 0010).
 * @todo       :
 */
#include <stdint.h>

/**
 * @brief The rules of game 5: a password from facts about its owner and a vault with a predictable number.
 *
 * The number follows from the one before: next = (a * previous + c) mod MODULUS, with a and c secret and new for every
 * game. Three numbers in a row are enough to find a and c. No allocation, no Arduino, no output.
 */
class VaultRules {
public:
  static constexpr uint32_t MODULUS = 65537;       ///< A prime; the page of the vault gives it.
  static constexpr uint8_t HISTORY = 5;            ///< Earlier numbers on the page of the vault.
  static constexpr uint8_t PASSWORD_MAX = 15;      ///< Longest password, without the closing zero.
  static constexpr uint8_t VAULT_ATTEMPTS = 3;     ///< Wrong numbers before the vault locks.
  static constexpr uint32_t LOGIN_LOCK_MS = 10000; ///< The login is closed this long after a wrong password.
  static constexpr uint32_t VAULT_LOCK_MS = 60000; ///< The vault is closed this long after VAULT_ATTEMPTS.

  /** @brief Source of random numbers: returns a value in 0 .. upperExclusive-1. */
  using RandomFn = uint32_t (*)(uint32_t upperExclusive);

  /** @brief What a login or an attempt on the vault gave. */
  enum class Result : uint8_t {
    OPEN,  ///< Right, now or before.
    WRONG, ///< Wrong; it may have started a lock.
    LOCKED ///< Not looked at: a lock is running.
  };

  /** @brief Creates a game with a password and numbers; start() draws the real ones. */
  VaultRules();

  /**
   * @brief Starts a game: a new password, new numbers, nobody logged in.
   * @param randomFn Source of random numbers.
   */
  void start(RandomFn randomFn);

  /**
   * @brief The password of this game: a word and a year from the story of Erik on the website.
   * @return The password, NUL-terminated.
   */
  const char *password() const;

  /**
   * @brief One of the numbers that the vault used before.
   * @param index 0 for the oldest .. HISTORY-1 for the last one.
   * @return The number, below MODULUS.
   */
  uint32_t usedNumber(uint8_t index) const;

  /**
   * @brief The number that opens the vault: the one that follows the last used number.
   * @return The number, below MODULUS.
   */
  uint32_t nextNumber() const;

  /**
   * @brief Tries to log in.
   * @param attempt The password, NUL-terminated.
   * @param now The current millis() value.
   * @return The result; after OPEN isLoggedIn() stays true.
   */
  Result login(const char *attempt, uint32_t now);

  /**
   * @brief Tries to open the vault. Only for somebody who is logged in.
   * @param number The number.
   * @param now The current millis() value.
   * @return The result; after OPEN isOpen() stays true.
   */
  Result unlock(uint32_t number, uint32_t now);

  /**
   * @brief Whether the right password was given in this game.
   * @return true from then on.
   */
  bool isLoggedIn() const;

  /**
   * @brief Whether the right number was given in this game.
   * @return true from then on.
   */
  bool isOpen() const;

private:
  uint32_t numbers[HISTORY + 1]; ///< The used numbers, oldest first, and then the next one.
  uint32_t loginLockedAt;        ///< Start of the lock of the login.
  uint32_t vaultLockedAt;        ///< Start of the lock of the vault.
  char secret[PASSWORD_MAX + 1]; ///< The password.
  uint8_t wrongNumbers;          ///< Wrong numbers since the last lock.
  bool loginLocked;
  bool vaultLocked;
  bool loggedIn;
  bool opened;
};

/* END OF FILE */
