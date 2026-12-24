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
 * @file       : src/games/game2_code/code_rules.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Implementation of CodeRules, see src/games/game2_code/code_rules.hpp.
 * @date       : 24-12-2026
 * @version    : 1.0
 * @updates    : 23-12-2026 (MS): Initial code (plan 0002 step 2).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 * @todo       :
 */
#include <games/game2_code/code_rules.hpp>

#include <string.h>

CodeRules::CodeRules() : attempts(0), matched(false)
{
}

void CodeRules::start()
{
  attempts = 0;
  matched = false;
}

bool CodeRules::record(const char *code)
{
  if (code == nullptr || code[0] == '\0') {
    return false;
  }
  if (attempts <= MAX_ATTEMPTS) { // stops at the losing attempt, so the counter never wraps back to a win
    attempts++;
  }
  matched = strcmp(code, CODE) == 0;
  return true;
}

bool CodeRules::isWin() const
{
  return matched && attempts <= MAX_ATTEMPTS;
}

bool CodeRules::isLose() const
{
  return attempts > MAX_ATTEMPTS;
}

uint8_t CodeRules::attemptCount() const
{
  return attempts;
}

/* END OF FILE */
