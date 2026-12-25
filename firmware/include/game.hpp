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
 * @file       : include/game.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The base class of every HackTheBom game. A game is a module of its own, in its own folder
 *               under src/games/, with its rules, sounds and web pages; main.cpp keeps the common flow (selection,
 *               time, countdown, win/lose/end, access point) and runs only the selected game. A game overrides
 *               what it needs: only isWon() and isLost() are mandatory, the rest has a default.
 * @date       : 24-12-2026
 * @version    : 1.2
 * @updates    : 23-12-2026 (MS): Initial code (plan 0002 step 1, ADR 0005).
 *               23-12-2026 (MS): Doxygen comments.
 *               23-12-2026 (MS): GameContext; name and password of the access point come from the game
 *                                (plan 0003 step 2, ADR 0006).
 *               23-12-2026 (MS): Comments: created and set up when chosen (plan 0003 step 3, ADR 0006).
 *               23-12-2026 (MS): GameInfo: what the dashboard tells about a game (plan 0003 step 5, ADR 0007).
 *               23-12-2026 (MS): GameEntry: a row of the table of games (plan 0003 step 6, ADR 0007).
 *               23-12-2026 (MS): The requirement that a game does not block (plan 0003 step 8).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 *               24-12-2026 (MS): takeFlashText() and takePenaltyMinutes() (ADR 0010).
 * @todo       :
 */
#include <Arduino.h>
#include <ESP8266WebServer.h>

#include <buzzer.hpp>

/** @brief The verdict of a running game, see Game::check(). */
enum class GameStatus : uint8_t {
  RUNNING, ///< Not decided yet.
  WON,     ///< The bomb was defused.
  LOST,    ///< The bomb went off.
};

/** @brief What all games share. main.cpp has the one instance; it stays valid as long as the game exists. */
struct GameContext {
  Buzzer &buzzer;              ///< The driver of the buzzer.
  const char *accessPointName; ///< The default access point name, "HTB-<chip id>"; filled in before Game::setup().
};

/**
 * @brief What the dashboard tells about a game before one is chosen (ADR 0007); every member is a PROGMEM text.
 *
 * Every game class has one, `static const GameInfo INFO`, so that it can be read while the game does not exist yet.
 * Players can read these texts too: never a password, a code, a wire order or a hidden page. The owner approves them.
 */
struct GameInfo {
  PGM_P uri;     ///< The address of the information page, "/games/<name>"; no other game has the same one.
  PGM_P title;   ///< The name of the game: on its tile and above its information page.
  PGM_P summary; ///< One line for the tile: who it is for, the group and the time.
  PGM_P page;    ///< The information page, as HTML below the title; the dashboard adds the story and the house rules.
};

/**
 * @brief The base class of every game.
 *
 * One game of HackTheBom. It is created when the teacher chooses it (ADR 0006) and lives until the power goes off.
 * Order of the calls: setup() once, right after the creation, start() when the teacher starts the game, then
 * run(now) and check(timeOver) on every iteration of the cooperative loop until check() gives a verdict.
 *
 * Requirement: a game never blocks. Every method does a bounded amount of work and returns; whatever takes time is
 * spread over the calls of run(now). Guideline: one iteration of loop() stays under 10 ms. main.cpp measures it and
 * warns on the serial port when one takes more than LoopMonitor::LIMIT_MS (loop_monitor.hpp,
 * .claude/rules/concurrency.md).
 */
class Game {

public:
  /**
   * @brief Creates the game on what all games share.
   *
   * A driver that only one game uses is a member of that game. The hardware is not touched here but in setup().
   * @param context Kept as a reference.
   */
  explicit Game(const GameContext &context) : context(context)
  {
  }

  /** @brief Prepares the game once, when it is chosen, before its access point starts. Default: does nothing. */
  virtual void setup()
  {
  }

  /** @brief Begins the game: clears what is left of earlier input. Default: nothing to clear. */
  virtual void start()
  {
  }

  /**
   * @brief Does one bounded unit of the game's work. Called only while the game runs. Default: no work.
   * @param now The current millis() value: 32 bits, compare `now - start >= interval` (ADR 0004).
   */
  virtual void run(uint32_t now)
  {
    (void)now;
  }

  /**
   * @brief Decides whether the game is over; main.cpp goes to WIN or LOSE on the answer.
   *
   * Default: a loss or time over goes before a win in the same iteration. A game with other rules overrides this.
   * @param timeOver true when the countdown has reached 00:00.
   * @return RUNNING while the game is not decided, otherwise WON or LOST.
   */
  virtual GameStatus check(bool timeOver)
  {
    if (timeOver || isLost()) {
      return GameStatus::LOST;
    }
    return isWon() ? GameStatus::WON : GameStatus::RUNNING;
  }

  /**
   * @brief Asks main.cpp to show a word on the display for a moment; a game does not touch the display itself.
   *
   * Called after every run(). Default: nothing to show.
   * @return A word of four characters, once per flash; nullptr when there is nothing to show.
   */
  virtual const char *takeFlashText()
  {
    return nullptr;
  }

  /**
   * @brief Asks main.cpp to take time off the countdown; a game does not touch the countdown itself.
   *
   * Called after every run(), before check(). Default: no penalty.
   * @return The minutes to take off, once per penalty; 0 for none.
   */
  virtual uint8_t takePenaltyMinutes()
  {
    return 0;
  }

  /**
   * @brief The game's own rule for winning; the time is not considered here, see check().
   * @return true when the player has won.
   */
  virtual bool isWon() const = 0;

  /**
   * @brief The game's own rule for losing; the time is not considered here, see check().
   * @return true when the player has lost.
   */
  virtual bool isLost() const = 0;

  /**
   * @brief Answers the current web request when its URI belongs to this game. Default: the game has no pages.
   *
   * Called from the moment the game is chosen, also when it is not running: record the input here and act on it in
   * run().
   * @param server The web server that holds the request and sends the answer.
   * @return true when the request was answered; false, without an answer, when the URI is not of this game.
   */
  virtual bool handleWeb(ESP8266WebServer &server)
  {
    (void)server;
    return false;
  }

  /**
   * @brief The name of the access point (SSID) from the moment the game is chosen. Default: GameContext's.
   * @return The name, 1 to 32 characters.
   */
  virtual const char *accessPointName() const
  {
    return context.accessPointName;
  }

  /**
   * @brief The password of the access point from the moment the game is chosen. Default: none, an open network.
   * @return The password, 8 to 63 characters, or an empty text for an open network; never nullptr.
   */
  virtual const char *accessPointPassword() const
  {
    return "";
  }

protected:
  const GameContext &context; ///< What all games share.
};

/** @brief One row of the table of games in main.cpp; the button and the dashboard use the same table. */
struct GameEntry {
  Game *(*create)();    ///< Creates the game when it is chosen; not set up yet.
  const GameInfo *info; ///< What the dashboard tells about it; never nullptr.
};

/* END OF FILE */
