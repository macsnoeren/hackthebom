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
 * @file       : src/main.cpp
 * @author     : Maurice Snoeren (MS)
 * @description: Main of the HackTheBom firmware application. HackTheBom is an
 *               escape room game that is used within Avans Hogeschool to teach
 *               students cyber security skills and knowledge. When the firmware
 *               starts, the teacher is able to select first the game that will
 *               be played. Enter the game is done using a long button press.
 *               Then the time that the students get is selected and again with a
 *               long button press it is selected. To start the game the button
 *               is pressed again. The timer will start and the students need to
 *               solve the puzzle to defuse the (fake) bomb.
 *               This file holds the main state machine, the table of games, the Wi-Fi access point, the web
 *               dispatcher and the default access point name; the games live in src/games/, the hardware in the driver
 *               headers under include/ and the pins in board.h.
 *               The hardware:
 *               - Passive buzzer connected to D8 and GND.
 *               - 7-segment display connected to SCL (D1), SDA (D2), 5V and GND.
 *               - Button connected to D3.
 *               - 5 defuse wires connected to 1 (A0), 2 (D0), 3 (D5), 4 (D6), 5 (D7)
 *                 Wire connections: - A0 --- 3V3
 *                                   - D0 --- GND (external pull-up 100K to 3V3)
 *                                   - D5/D6/D7 --- GND (select internal pull-up)
 * @date       : 25-12-2026
 * @version    : 1.5
 * @updates    : 20-02-2024 (MS): Initial code.
 *               16-06-2024 (MS): Created the first release version.
 *               22-09-2024 (MS): Added Game 2 for the first year students including game selection.
 *               27-03-2026 (MS): Improved code and documentation.
 *               22-12-2026 (MS): Pins and bus constants taken from board.h (plan 0001 step 3).
 *               22-12-2026 (MS): Beeps are requested from the non-blocking Buzzer (plan 0001 step 4).
 *               22-12-2026 (MS): Wire cut events handled here, only in GAME_1 (plan 0001 step 6, ADR 0003).
 *               22-12-2026 (MS): Web handler only records the game 2 attempt; the loop counts and the state
 *                                machine decides; END timer set at the WIN/LOSE transition (plan 0001 step 9).
 *               22-12-2026 (MS): No heap strings and no stack buffer: SSID, password and game 2 values as fixed
 *                                data; /code and the 404 are streamed from flash (plan 0001 step 10).
 *               22-12-2026 (MS): One function per state and per setup part, static file scope, constants,
 *                                English comments, formatted (plan 0001 step 11).
 *               23-12-2026 (MS): sendPageWithTwoFields moved to web_page.hpp/.cpp (plan 0002 step 1).
 *               23-12-2026 (MS): Web pages split per game, website.hpp removed (plan 0002 step 3).
 *               23-12-2026 (MS): Pages come from the game modules in src/games/ (plan 0002 steps 4 and 5).
 *               23-12-2026 (MS): One GAME state on the table of game modules, one web dispatcher; the game code
 *                                and the game 2 values moved to src/games/ (plan 0002 step 6, ADR 0005).
 *               23-12-2026 (MS): Access point and web server start when the game is chosen, not at boot.
 *               23-12-2026 (MS): Doxygen comments, state machine documented, web section before setup (no forward
 *                                declarations), firmware version in the boot line.
 *               23-12-2026 (MS): EEPROM moved to storage.hpp/.cpp (plan 0003 step 1, ADR 0006).
 *               23-12-2026 (MS): Wires and the password moved to game 1; the access point is printed when the game
 *                                is chosen (plan 0003 step 2, ADR 0006).
 *               23-12-2026 (MS): The game is created when it is chosen, in one fixed buffer (plan 0003 step 3,
 *                                ADR 0006).
 *               23-12-2026 (MS): The 404 text is a page in dashboard.hpp/.cpp (plan 0003 step 4, ADR 0007).
 *               23-12-2026 (MS): Open access point with the dashboard from boot until the choice (plan 0003 step 6,
 *                                ADR 0007).
 *               23-12-2026 (MS): State machine: a step returns the next state, enterState() does what belongs to
 *                                entering it (plan 0003 step 7).
 *               23-12-2026 (MS): Warning on the serial port for a slow loop (plan 0003 step 8).
 *               23-12-2026 (MS): Game 3, the hashed wire code (plan 0004 step 2, ADR 0008).
 *               24-12-2026 (MS): One folder per game (ADR 0009).
 *               24-12-2026 (MS): Games 4 to 8; a game can flash a word and take off time (ADR 0010).
 *               25-12-2026 (MS): Version 1.5: games 4 to 8, the whole bomb on the dashboard, storylines per game.
 * @todo       :
 */
#include <new>
#include <type_traits>

#include <Arduino.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>

#include <board.h>
#include <button.hpp>
#include <buzzer.hpp>
#include <dashboard.hpp>
#include <driver.h>
#include <game.hpp>
#include <games/game1_wires/game_wires.hpp>
#include <games/game2_code/game_code.hpp>
#include <games/game3_hash/game_hash.hpp>
#include <games/game4_technician/game_technician.hpp>
#include <games/game5_vault/game_vault.hpp>
#include <games/game6_whisper/game_whisper.hpp>
#include <games/game7_factory/game_factory.hpp>
#include <games/game8_update/game_update.hpp>
#include <loop_monitor.hpp>
#include <timer.hpp>

// ---------------------------------------------------------------------------------------------------------------
// Fixed values
// ---------------------------------------------------------------------------------------------------------------

// Printed on the serial port at boot. Keep it equal to the version in the header of this file, which the release
// workflow reads; the workflow adds a run number that the firmware does not know.
static const char FIRMWARE_VERSION[] PROGMEM = "1.5";

// The access point has two phases (ADR 0007). Until the choice: "HTB-<chip id>-INFO", open, with the dashboard. After
// it: the name and the password of the chosen game; the default name is "HTB-<chip id>".
constexpr uint8_t SSID_MAX = 15; // "HTB-" and up to 10 decimal digits of the 32-bit chip id
constexpr char DASHBOARD_SSID_SUFFIX[] = "-INFO";
constexpr char OPEN_NETWORK[] = ""; // no password

constexpr bool ACCESS_POINT_HIDDEN = false;     // the SSID is broadcast: everybody sees the network
constexpr uint8_t ACCESS_POINT_MAX_CLIENTS = 1; // one client allowed, by design
constexpr uint8_t CHANNEL_MIN = 1;
constexpr uint8_t CHANNEL_MAX_EXCLUSIVE = 13; // random(1, 13): channel 1..12

constexpr uint16_t WEB_SERVER_PORT = 80;

// Time selection, as the teacher makes it with the button.
constexpr uint8_t DEFAULT_MINUTES = 50;
constexpr uint8_t MINUTES_STEP = 5;
constexpr uint8_t MINUTES_MODULO = 100; // 95 + 5 wraps to 0

// END state: the buzzer is muted this long after entering END.
constexpr uint32_t END_MUTE_MS = 20000;

// ---------------------------------------------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------------------------------------------

/**
 * @brief The states of the main state machine.
 *
 * loop() calls stepState(), which runs the step function of the state. A step returns the next state and never changes
 * s_state itself; what has to happen once when a state begins stands in enterState().
 *
 *     SELECT_GAME --long press--> SELECT_TIME --long press--> READY --short press--> GAME
 *     GAME --Game::check() is WON---> WIN ---> END
 *     GAME --Game::check() is LOST--> LOSE --> END
 *
 * A short press in SELECT_GAME takes the next game, in SELECT_TIME it adds 5 minutes. The long press in SELECT_GAME
 * also creates the game and switches the access point from the dashboard to the game. GAME stays as long as
 * Game::check() is RUNNING. END is final: only a power cycle starts again. A new state is a plan step
 * (.claude/rules/concurrency.md).
 */
enum class MainState : uint8_t {
  SELECT_GAME, ///< The teacher chooses the game (short press for the next one, long press confirms).
  SELECT_TIME, ///< The teacher sets the time (short press +5 minutes, long press confirms).
  READY,       ///< Waiting for the short press that starts the game.
  GAME,        ///< The selected game is running.
  WIN,         ///< The bomb was defused: show YEAH, then END.
  LOSE,        ///< The bomb went off: show LOSE, then END.
  END,         ///< Game over; the buzzer is muted after END_MUTE_MS; a restart is needed to play again.
};

static MainState s_state = MainState::SELECT_GAME;
static uint8_t s_gameSelection = 0; // index in s_games[]; the display shows index + 1
static uint8_t s_selectedMinutes = DEFAULT_MINUTES;

static uint8_t s_channel = (uint8_t)random(CHANNEL_MIN, CHANNEL_MAX_EXCLUSIVE); // drawn once at boot, as in 1.2

static char s_ssid[SSID_MAX + 1] = ""; // the default access point name, filled once in setup()

// END state: the time it was entered and whether the buzzer has been muted since.
static uint32_t s_endEnteredAt = 0;
static bool s_endMuted = false;

// The hardware drivers (.claude/rules/concurrency.md), in the order their loop() runs.
static Timer s_timer;
static Buzzer s_buzzer;
static Button s_button;
static IDriver *const s_drivers[] = {&s_timer, &s_buzzer, &s_button};

static LoopMonitor s_loopMonitor; // finds iterations of loop() that take too long

// The games (ADR 0005). A game is created when the teacher chooses it, in one fixed buffer as large as the largest
// game, so the memory does not grow with the number of games (ADR 0006). Every game type is listed twice: in the
// buffer and in s_games[].
static const GameContext s_gameContext = {s_buzzer, s_ssid};
static std::aligned_union_t<0, GameWires, GameCode, GameHash, GameTechnician, GameVault, GameWhisper, GameFactory,
                            GameUpdate>
    s_gameBuffer;
static Game *s_game = nullptr; // the chosen game in s_gameBuffer; nullptr until the choice

/**
 * @brief Creates a game in s_gameBuffer. Called once per power cycle: the game is never destroyed.
 * @tparam GameType The class of the game; it does not build when the buffer is too small for it.
 * @return The game, not set up yet.
 */
template <typename GameType> static Game *createGame()
{
  static_assert(sizeof(GameType) <= sizeof(s_gameBuffer) && alignof(GameType) <= alignof(decltype(s_gameBuffer)),
                "add the game to the types of s_gameBuffer");
  return new (&s_gameBuffer) GameType(s_gameContext); // DYN-ALLOC-OK: placement new in a static buffer (ADR 0006).
}

/**
 * @brief Makes the row of a game in s_games[], so that a game and its texts on the dashboard always belong together.
 * @tparam GameType The class of the game.
 * @return The row.
 */
template <typename GameType> static constexpr GameEntry gameEntry()
{
  return {createGame<GameType>, &GameType::INFO};
}

// In the order the button selects them; the display and the tile on the dashboard show index + 1.
static const GameEntry s_games[] = {gameEntry<GameWires>(),      gameEntry<GameCode>(),  gameEntry<GameHash>(),
                                    gameEntry<GameTechnician>(), gameEntry<GameVault>(), gameEntry<GameWhisper>(),
                                    gameEntry<GameFactory>(),    gameEntry<GameUpdate>()};
constexpr uint8_t GAME_COUNT = sizeof(s_games) / sizeof(s_games[0]); // follows from the table, nothing to configure
static_assert(GAME_COUNT <= Timer::MAX_DIGIT, "the display shows the game number as one digit");

// DYN-ALLOC-OK: the web server is a core API object, created once at boot.
static ESP8266WebServer s_server(WEB_SERVER_PORT);

// ---------------------------------------------------------------------------------------------------------------
// Web requests (DESIGN.md section 4). A game records and answers here; it acts in its run().
// ---------------------------------------------------------------------------------------------------------------

/**
 * @brief The dispatcher: gets every web request. Until the choice the dashboard answers, after it the chosen game.
 *
 * The game answers the requests for its own pages, also before the start and after the end; anything else, including
 * the dashboard and the pages of the other games, is then the "not found" page.
 */
static void handleRequest()
{
  const bool answered =
      (s_game == nullptr) ? dashboard::handleWeb(s_server, s_games, GAME_COUNT) : s_game->handleWeb(s_server);
  if (!answered) {
    dashboard::sendNotFound(s_server);
  }
}

// ---------------------------------------------------------------------------------------------------------------
// Access point: the dashboard until the choice, then the chosen game
// ---------------------------------------------------------------------------------------------------------------

/**
 * @brief Prints the name and the password of the access point: by design the teacher reads them on the serial port.
 * @param name The name (SSID).
 * @param password The password, or an empty text for an open network.
 */
static void printAccessPoint(const char *name, const char *password)
{
  if (password[0] == '\0') {
    Serial.printf_P(PSTR("%s (open network)\n"), name);
  } else {
    Serial.printf_P(PSTR("%s / %s\n"), name, password);
  }
}

/**
 * @brief Starts the access point, or gives the running one another name and password.
 *
 * The first call, in setup(), waits (at most 1 s) in the core until the radio is on. The second call, at the choice,
 * does not, unless the first one failed: the radio is on already. When the core refuses the second call, the open
 * network stays on. The web server keeps running; the client has to connect to the new network.
 * @param name The name (SSID), 1 to 32 characters; copied by the core.
 * @param password The password, 8 to 63 characters, or an empty text for an open network; copied by the core.
 */
static void setAccessPoint(const char *name, const char *password)
{
  printAccessPoint(name, password);
  if (!WiFi.softAP(name, password, s_channel, ACCESS_POINT_HIDDEN, ACCESS_POINT_MAX_CLIENTS)) {
    Serial.println(F("Access point failed!"));
  }
  // DYN-ALLOC-OK: softAPIP().toString() is a core String, twice per power cycle.
  Serial.printf_P(PSTR("AP IP address (channel %d): %s\n"), s_channel, WiFi.softAPIP().toString().c_str());
}

/** @brief Starts the open access point and the web server with the dashboard. Called once, in setup(). */
static void startDashboard()
{
  char name[SSID_MAX + sizeof(DASHBOARD_SSID_SUFFIX)]; // the size of the suffix includes the closing zero
  (void)snprintf_P(name, sizeof(name), PSTR("%s%s"), s_ssid, DASHBOARD_SSID_SUFFIX); // always fits
  setAccessPoint(name, OPEN_NETWORK);

  // Every request goes to one dispatcher (DESIGN.md section 4): the pages belong to the dashboard and the games.
  s_server.onNotFound(handleRequest); // no routes are registered, so this gets every request
  s_server.collectHeaders("Cookie");  // DYN-ALLOC-OK: the core keeps this header, for game 4; once, at boot.
  s_server.begin();                   // DYN-ALLOC-OK: the core allocates the listening socket, once per power cycle.
}

/**
 * @brief Creates the selected game, sets it up and switches the access point to it.
 *
 * Called once per power cycle, on entering SELECT_TIME; from then on s_game is valid and the dashboard is
 * gone. The first choice of any game but 2 on a bomb without a password writes the flash (storage.hpp), before the
 * countdown.
 */
static void chooseGame()
{
  s_game = s_games[s_gameSelection].create();
  s_game->setup();
  setAccessPoint(s_game->accessPointName(), s_game->accessPointPassword());
}

// ---------------------------------------------------------------------------------------------------------------
// Main state machine: the step functions, stepState() and enterState(), see MainState
// ---------------------------------------------------------------------------------------------------------------

/**
 * @brief SELECT_GAME: a short press selects the next game, a long press confirms it.
 * @return The next state: SELECT_TIME at a long press.
 */
static MainState stepSelectGame()
{
  if (s_button.isPressed()) {
    s_gameSelection = (uint8_t)((s_gameSelection + 1) % GAME_COUNT);
    s_timer.showGameSelection((uint8_t)(s_gameSelection + 1));
    Serial.printf_P(PSTR("GAME: %d\n"), s_gameSelection);
  }
  return s_button.isLongPressed() ? MainState::SELECT_TIME : MainState::SELECT_GAME;
}

/**
 * @brief SELECT_TIME: a short press adds 5 minutes (wraps at 100), a long press confirms the time.
 * @return The next state: READY at a long press.
 */
static MainState stepSelectTime()
{
  if (s_button.isPressed()) {
    s_selectedMinutes = (uint8_t)((s_selectedMinutes + MINUTES_STEP) % MINUTES_MODULO);
    s_timer.showTime(s_selectedMinutes, 0);
  }
  return s_button.isLongPressed() ? MainState::READY : MainState::SELECT_TIME;
}

/**
 * @brief READY: a short press starts the game.
 * @return The next state: GAME at a short press.
 */
static MainState stepReady()
{
  return s_button.isPressed() ? MainState::GAME : MainState::READY;
}

/**
 * @brief GAME: the selected game does its work and gives the verdict.
 * @param now The millis() value of this iteration.
 * @return The next state: WIN or LOSE when the game is decided.
 */
static MainState stepGame(uint32_t now)
{
  s_game->run(now);
  const char *flashText = s_game->takeFlashText();
  if (flashText != nullptr) {
    s_timer.flashText(flashText, now);
  }
  const uint8_t penaltyMinutes = s_game->takePenaltyMinutes();
  if (penaltyMinutes > 0) {
    s_timer.subtractMinutes(penaltyMinutes);
  }
  switch (s_game->check(s_timer.isTimerZero())) {
  case GameStatus::WON:
    return MainState::WIN;
  case GameStatus::LOST:
    return MainState::LOSE;
  case GameStatus::RUNNING:
    break;
  }
  return MainState::GAME;
}

/**
 * @brief END: mutes the buzzer once after END_MUTE_MS; nothing else, the device needs a restart to play again.
 * @param now The millis() value of this iteration.
 * @return The next state: always END.
 */
static MainState stepEnd(uint32_t now)
{
  if (!s_endMuted && now - s_endEnteredAt >= END_MUTE_MS) {
    s_buzzer.mute();
    s_endMuted = true;
  }
  return MainState::END;
}

/**
 * @brief Does one step of the current state.
 * @param now The millis() value of this iteration.
 * @return The next state; the current one when nothing changes.
 */
static MainState stepState(uint32_t now)
{
  switch (s_state) {
  case MainState::SELECT_GAME:
    return stepSelectGame();
  case MainState::SELECT_TIME:
    return stepSelectTime();
  case MainState::READY:
    return stepReady();
  case MainState::GAME:
    return stepGame(now);
  case MainState::WIN:
  case MainState::LOSE:
    return MainState::END; // the result was shown on entering
  case MainState::END:
    return stepEnd(now);
  }
  return s_state; // not reached: every state returns above
}

/**
 * @brief Does what has to happen once when a state begins: the display and the sound, creating the game and
 *        switching the access point to it (SELECT_TIME), starting the game (GAME).
 *
 * The end sounds and texts are the same for every game.
 * @param state The state that begins.
 * @param now The millis() value of this iteration.
 */
static void enterState(MainState state, uint32_t now)
{
  switch (state) {
  case MainState::SELECT_GAME:
    s_timer.blink(true);
    s_timer.showGameSelection((uint8_t)(s_gameSelection + 1));
    break;
  case MainState::SELECT_TIME:
    s_timer.showTime(s_selectedMinutes, 0);
    chooseGame();
    s_buzzer.requestBeep();
    break;
  case MainState::READY:
    s_timer.showTime(s_selectedMinutes, 0);
    s_timer.blink(false);
    s_buzzer.requestBeep();
    break;
  case MainState::GAME:
    s_timer.enterCountdown(s_selectedMinutes);
    s_buzzer.startTicking();
    s_game->start();
    printAccessPoint(s_game->accessPointName(), s_game->accessPointPassword());
    Serial.printf_P(PSTR("GAME: %d\n"), s_gameSelection + 1);
    break;
  case MainState::WIN:
    s_buzzer.startWin();
    s_timer.showYeah();
    break;
  case MainState::LOSE:
    s_buzzer.startLose();
    s_timer.showLose();
    break;
  case MainState::END:
    s_endEnteredAt = now;
    break;
  }
}

// ---------------------------------------------------------------------------------------------------------------
// Arduino: setup() and loop()
// ---------------------------------------------------------------------------------------------------------------

/**
 * @brief Arduino setup: runs once at boot. Sets up the serial port, the SSID and the drivers, shows the
 *        game selection and starts the dashboard. The game comes later, see chooseGame().
 */
void setup()
{
  Serial.begin(board::SERIAL_BAUD);
  Serial.print(F("\nStarting HackTheBom Firmware "));
  Serial.println(FPSTR(FIRMWARE_VERSION));

  // The SSID as firmware 1.2 built it: "HTB-" and the decimal chip id. Always fits (see SSID_MAX).
  (void)snprintf_P(s_ssid, sizeof(s_ssid), PSTR("HTB-%u"), (unsigned)system_get_chip_id());

  for (IDriver *driver : s_drivers) {
    if (driver->setup() != 0) {
      Serial.println(F("Driver setup failed!"));
    }
  }

  enterState(s_state, millis()); // the first state, SELECT_GAME
  startDashboard();

  // Test the buzzer!
  s_buzzer.requestBeep();

  Serial.println(F("Ready."));
}

/**
 * @brief Arduino loop, one iteration: every driver, then the step of the current state, then the web server.
 *
 * Nothing in it may block (.claude/rules/concurrency.md); an iteration that takes too long gives a warning on the
 * serial port, with the part of the web server, to tell a slow page from a slow game.
 */
void loop()
{
  const uint32_t now = millis();
  for (IDriver *driver : s_drivers) {
    (void)driver->loop(now); // the drivers report nothing but 0
  }

  const MainState next = stepState(now);
  if (next != s_state) {
    s_state = next;
    enterState(next, now);
  }

  const uint32_t webStart = millis();
  s_server.handleClient();

  if (s_loopMonitor.record(now, webStart, millis())) {
    Serial.printf_P(PSTR("WARNING: loop took %u ms, of which the web server %u ms\n"), (unsigned)s_loopMonitor.loopMs(),
                    (unsigned)s_loopMonitor.webMs());
  }
}

/* END OF FILE */
