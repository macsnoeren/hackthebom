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
 *               dispatcher and the EEPROM password; the games live in src/games/, the hardware in the driver
 *               headers under include/ and the pins in board.h.
 *               The hardware:
 *               - Passive buzzer connected to D8 and GND.
 *               - 7-segment display connected to SCL (D1), SDA (D2), 5V and GND.
 *               - Button connected to D3.
 *               - 5 defuse wires connected to 1 (A0), 2 (D0), 3 (D5), 4 (D6), 5 (D7)
 *                 Wire connections: - A0 --- 3V3
 *                                   - D0 --- GND (external pull-up 100K to 3V3)
 *                                   - D5/D6/D7 --- GND (select internal pull-up)
 * @date       : 23-12-2026
 * @version    : 1.3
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
 * @todo       :
 */
#include <Arduino.h>
#include <EEPROM.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>

#include <board.h>
#include <button.hpp>
#include <buzzer.hpp>
#include <driver.h>
#include <game.hpp>
#include <games/game_code.hpp>
#include <games/game_wires.hpp>
#include <timer.hpp>
#include <wires.hpp>

// ---------------------------------------------------------------------------------------------------------------
// Fixed values
// ---------------------------------------------------------------------------------------------------------------

// Printed on the serial port at boot. Keep it equal to the version in the header of this file, which the release
// workflow reads; the workflow adds a run number that the firmware does not know.
static const char FIRMWARE_VERSION[] PROGMEM = "1.3";

// Access point identity: SSID "HTB-<chip id>" and the 20-digit game 1 password from EEPROM (docs/DESIGN.md
// section 5). Filled once in setup(); both are printed on the serial port by design (game-and-web.md).
constexpr uint8_t SSID_MAX = 15; // "HTB-" and up to 10 decimal digits of the 32-bit chip id

// FB: Het wachtwoord hoort volgens mij bij game 1 op deze manier
constexpr uint8_t PASSWORD_DIGITS = 20;
constexpr uint8_t PASSWORD_DIGIT_RANGE = 10; // a digit 0..9

constexpr bool ACCESS_POINT_HIDDEN = false;     // the SSID is broadcast: everybody sees the network
constexpr uint8_t ACCESS_POINT_MAX_CLIENTS = 1; // one client allowed, by design
constexpr uint8_t CHANNEL_MIN = 1;
constexpr uint8_t CHANNEL_MAX_EXCLUSIVE = 13; // random(1, 13): channel 1..12

// FB: Standaard is een web server goed! Bij het begin misschien goed om een landingspage/dashboard te maken. Access point zonder wachtwoord.
constexpr uint16_t WEB_SERVER_PORT = 80;

// EEPROM layout (docs/DESIGN.md section 5): marker byte, then one password digit per byte.
// FB: Graag eeprom zaken in een librarie onderbrengen waarbij in de library ook de documentatie staat en niet afhankelijk is van DESIGN
constexpr uint16_t EEPROM_SIZE = 512;
constexpr uint8_t EEPROM_MARKER = 0x55;
constexpr uint8_t EEPROM_MARKER_ADDRESS = 0;
constexpr uint8_t EEPROM_PASSWORD_ADDRESS = 1;

// Time selection, as the teacher makes it with the button.
constexpr uint8_t DEFAULT_MINUTES = 50;
constexpr uint8_t MINUTES_STEP = 5;
constexpr uint8_t MINUTES_MODULO = 100; // 95 + 5 wraps to 0

// END state: the buzzer is muted this long after the WIN/LOSE transition.
constexpr uint32_t END_MUTE_MS = 20000;

// 404 text of firmware 1.2, in parts; the request values are streamed between them (handleNotFound).
static const char NOT_FOUND_HEAD[] PROGMEM = "File Not Found\n\nURI: ";
static const char NOT_FOUND_METHOD[] PROGMEM = "\nMethod: ";
static const char NOT_FOUND_ARGUMENTS[] PROGMEM = "\nArguments: ";
static const char NOT_FOUND_ARG_INDENT[] PROGMEM = " ";
static const char NOT_FOUND_ARG_SEPARATOR[] PROGMEM = ": ";
static const char NOT_FOUND_NEWLINE[] PROGMEM = "\n";
constexpr uint8_t MAX_404_ARGUMENTS = 32; // bound of the argument listing
constexpr uint8_t DECIMAL_INT_CHARS = 12; // "-2147483648" and NUL

// ---------------------------------------------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------------------------------------------

/**
 * @brief The states of the main state machine; loop() calls one step function per state.
 *
 *     SELECT_GAME --long press--> SELECT_TIME --long press--> READY --short press--> GAME
 *     GAME --Game::check() is WON---> WIN ---> END
 *     GAME --Game::check() is LOST--> LOSE --> END
 *
 * A short press in SELECT_GAME takes the next game, in SELECT_TIME it adds 5 minutes. The long press in SELECT_GAME
 * also starts the access point and the web server. GAME stays as long as Game::check() is RUNNING. END is final: only
 * a power cycle starts again. A new state is a plan step (.claude/rules/concurrency.md).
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

// FB: Dit hieronder hoort bij het spel omdat als de bom aangaat een landingspage/dashboard getoond gaat worden default.
static char s_ssid[SSID_MAX + 1] = "";
static char s_password[PASSWORD_DIGITS + 1] = "";

// END state: time of the WIN/LOSE transition and whether the buzzer has been muted since.
static uint32_t s_endEnteredAt = 0;
static bool s_endMuted = false;

// The hardware drivers (.claude/rules/concurrency.md), in the order their loop() runs.
static Timer s_timer;
static Buzzer s_buzzer;
static Button s_button;
static Wires s_wires; // FB: Deze wordt dus gebruikt door game 1 game_wire en wordt daar gebruikt.
static IDriver *const s_drivers[] = {&s_timer, &s_buzzer, &s_button, &s_wires};

// The games (ADR 0005), in the order the button selects them. Only the selected one runs and answers web requests.
// FB: Bij het herschrijven even kijken op welke manier de games de informatie krijgen. Daarnaast wil ik hier een uitzondering maken want ik
//     wil niet dat als ik 10 games heb al het geheugen helemaal op gebruikt wordt door alle games. Dat gebeurt nu wel. Dat is erg beperkend.
//     zodoende als een game wordt gekozen, dan pas wordt deze geinstantieerd. Dit is een exceptie die we vast moeten leggen.
static GameWires s_gameWires(s_wires, s_buzzer, s_ssid);
static GameCode s_gameCode(s_buzzer);
static Game *const s_games[] = {&s_gameWires, &s_gameCode};
constexpr uint8_t GAME_COUNT = sizeof(s_games) / sizeof(s_games[0]); // follows from the table, nothing to configure
static_assert(GAME_COUNT <= Timer::MAX_DIGIT, "the display shows the game number as one digit");

// DYN-ALLOC-OK: the web server is a core API object, created once at boot.
static ESP8266WebServer s_server(WEB_SERVER_PORT);

// ---------------------------------------------------------------------------------------------------------------
// Web requests (DESIGN.md section 4). A game records and answers here; it acts in its run().
// ---------------------------------------------------------------------------------------------------------------

/**
 * @brief Answers a request for a page that does not exist: the 404 text of firmware 1.2 (URI, method, arguments).
 *
 * Streamed in parts with the length computed first, so nothing is copied into a buffer. At most MAX_404_ARGUMENTS are
 * listed. The request values come from the core as text references and are sent as they are.
 */
static void handleNotFound()
{
  const char *method = (s_server.method() == HTTP_GET) ? "GET" : "POST";
  const int argCount = (s_server.args() < MAX_404_ARGUMENTS) ? s_server.args() : MAX_404_ARGUMENTS;
  char count[DECIMAL_INT_CHARS];
  (void)snprintf_P(count, sizeof(count), PSTR("%d"), s_server.args()); // always fits

  size_t total = strlen_P(NOT_FOUND_HEAD) + s_server.uri().length() + strlen_P(NOT_FOUND_METHOD) + strlen(method) +
                 strlen_P(NOT_FOUND_ARGUMENTS) + strlen(count) + strlen_P(NOT_FOUND_NEWLINE);
  for (int i = 0; i < argCount; i++) {
    total += strlen_P(NOT_FOUND_ARG_INDENT) + s_server.argName(i).length() + strlen_P(NOT_FOUND_ARG_SEPARATOR) +
             s_server.arg(i).length() + strlen_P(NOT_FOUND_NEWLINE);
  }

  s_server.setContentLength(total);
  s_server.send_P(404, PSTR("text/plain"), PSTR(""));
  s_server.sendContent_P(NOT_FOUND_HEAD);
  s_server.sendContent(s_server.uri().c_str());
  s_server.sendContent_P(NOT_FOUND_METHOD);
  s_server.sendContent(method);
  s_server.sendContent_P(NOT_FOUND_ARGUMENTS);
  s_server.sendContent(count);
  s_server.sendContent_P(NOT_FOUND_NEWLINE);
  for (int i = 0; i < argCount; i++) {
    s_server.sendContent_P(NOT_FOUND_ARG_INDENT);
    s_server.sendContent(s_server.argName(i).c_str());
    s_server.sendContent_P(NOT_FOUND_ARG_SEPARATOR);
    s_server.sendContent(s_server.arg(i).c_str());
    s_server.sendContent_P(NOT_FOUND_NEWLINE);
  }
}

// FB: Dit is al op zich goed, echter misschien wel de default web pagina onderbrengen in een library
/**
 * @brief The dispatcher: gets every web request and lets the chosen game answer.
 *
 * The game answers the requests for its own pages, also before the start and after the end; anything else, including
 * the pages of the other games, is the 404.
 */
static void handleRequest()
{
  if (!s_games[s_gameSelection]->handleWeb(s_server)) {
    handleNotFound();
  }
}

// ---------------------------------------------------------------------------------------------------------------
// Setup
// ---------------------------------------------------------------------------------------------------------------

// FB: Dit moet dus naar game 1, waarbij de eeprom in een aparte library zit. Game 1 die slaat informatie hier
// in op, omdat dit persistent moet zijn als de bom herstart.
/** @brief Loads the game 1 password from EEPROM, or generates and stores it on the first boot (DESIGN.md section 5). */
static void setupPassword()
{
  EEPROM.begin(EEPROM_SIZE);
  if (EEPROM.read(EEPROM_MARKER_ADDRESS) != EEPROM_MARKER) {
    for (uint8_t i = 0; i < PASSWORD_DIGITS; i++) {
      const uint8_t digit = (uint8_t)random(0, PASSWORD_DIGIT_RANGE);
      s_password[i] = (char)('0' + digit);
      EEPROM.write(EEPROM_PASSWORD_ADDRESS + i, digit);
    }
    EEPROM.write(EEPROM_MARKER_ADDRESS, EEPROM_MARKER);
    if (!EEPROM.commit()) {
      Serial.println(F("EEPROM commit failed!"));
    }
  } else {
    for (uint8_t i = 0; i < PASSWORD_DIGITS; i++) {
      // One digit 0..9 per byte; anything else is folded to a digit.
      s_password[i] = (char)('0' + (EEPROM.read(EEPROM_PASSWORD_ADDRESS + i) % PASSWORD_DIGIT_RANGE));
    }
  }
  s_password[PASSWORD_DIGITS] = '\0';
}

// FB: Als password leeg is wordt er geen wachtwoord ingesteld.
/** @brief Prints the SSID and the password of the device: by design the teacher reads them on the serial port. */
static void printAccessPoint()
{
  Serial.printf_P(PSTR("%s / %s\n"), s_ssid, s_password);
}

// FB: Dit is goed en bij het begin dan geen wachtwoord.
/**
 * @brief Starts the access point and the web server for the chosen game.
 *
 * Called once per power cycle, before the countdown: the core waits (at most 1 s) for the radio to start.
 * @param game The chosen game; its password is used, or else that of the device.
 */
static void startNetwork(const Game &game)
{
  const char *gamePassword = game.accessPointPassword();
  const char *password = (gamePassword != nullptr) ? gamePassword : s_password;
  if (!WiFi.softAP(s_ssid, password, s_channel, ACCESS_POINT_HIDDEN, ACCESS_POINT_MAX_CLIENTS)) {
    Serial.println(F("Access point failed!"));
  }
  // DYN-ALLOC-OK: softAPIP().toString() is a core String, once per power cycle.
  Serial.printf_P(PSTR("AP IP address (channel %d): %s\n"), s_channel, WiFi.softAPIP().toString().c_str());

  // Every request goes to one dispatcher (DESIGN.md section 4): the pages belong to the games.
  // FB: Misschien ook een kleine leuke not found page in de stijl van de game pagina's.
  s_server.onNotFound(handleRequest); // no routes are registered, so this gets every request
  s_server.begin();                   // DYN-ALLOC-OK: the core allocates the listening socket, once per power cycle.
}

/**
 * @brief Arduino setup: runs once at boot. Sets up the serial port, the SSID and password, the drivers and the games,
 *        and shows the game selection. The access point starts later, see startNetwork().
 */
void setup()
{
  Serial.begin(board::SERIAL_BAUD);
  Serial.print(F("\nStarting HackTheBom Firmware "));
  Serial.println(FPSTR(FIRMWARE_VERSION));

  // The SSID as firmware 1.2 built it: "HTB-" and the decimal chip id. Always fits (see SSID_MAX).
  (void)snprintf_P(s_ssid, sizeof(s_ssid), PSTR("HTB-%u"), (unsigned)system_get_chip_id());

  // FB: Dit hoort dus bij game1 (wire) en zal naar de eeprom verplaatst gaan worden setupPassword.
  setupPassword();

  for (IDriver *driver : s_drivers) {
    if (driver->setup() != 0) {
      Serial.println(F("Driver setup failed!"));
    }
  }

  // FB: Na selectie zal de game worden geinitialiseerd!
  for (Game *game : s_games) {
    game->setup();
  }

  // FB: Dit is altijd goed en mogelijk moeten we dat in de game ook weer doen.
  printAccessPoint(); // the access point itself starts when the game is chosen (startNetwork)

  // First state: blinking display with the selected game.
  s_timer.blink(true);
  s_timer.showGameSelection((uint8_t)(s_gameSelection + 1));

  // Test the buzzer!
  s_buzzer.requestBeep();

  // TEMPORARY, do not commit: game 1 is chosen at boot, to test the Wi-Fi and the pages on a board without a button.
  // Does what the long press in stepSelectGame() does; the game itself does not start.
  //s_gameSelection = 0;
  //s_timer.showTime(s_selectedMinutes, 0);
  //s_state = MainState::SELECT_TIME;
  //startNetwork(*s_games[s_gameSelection]);

  Serial.println(F("Ready."));
}

// ---------------------------------------------------------------------------------------------------------------
// Main state machine: one function per state, called from loop()
// ---------------------------------------------------------------------------------------------------------------

/**
 * @brief SELECT_GAME: a short press selects the next game; a long press confirms, starts the network of the game and
 *        goes to SELECT_TIME.
 */
static void stepSelectGame()
{
  if (s_button.isPressed()) {
    s_gameSelection = (uint8_t)((s_gameSelection + 1) % GAME_COUNT);
    s_timer.showGameSelection((uint8_t)(s_gameSelection + 1));
    Serial.printf_P(PSTR("GAME: %d\n"), s_gameSelection);
  }

  if (s_button.isLongPressed()) {
    s_timer.showTime(s_selectedMinutes, 0);
    s_state = MainState::SELECT_TIME;
    startNetwork(*s_games[s_gameSelection]);
    s_buzzer.requestBeep();
  }
}

/** @brief SELECT_TIME: a short press adds 5 minutes (wraps at 100); a long press confirms and goes to READY. */
static void stepSelectTime()
{
  if (s_button.isPressed()) {
    s_selectedMinutes = (uint8_t)((s_selectedMinutes + MINUTES_STEP) % MINUTES_MODULO);
    s_timer.showTime(s_selectedMinutes, 0);
  }

  if (s_button.isLongPressed()) {
    s_timer.showTime(s_selectedMinutes, 0);
    s_state = MainState::READY;
    s_timer.blink(false);
    s_buzzer.requestBeep();
  }
}

/** @brief READY: a short press starts the countdown, the ticking and the selected game, and goes to GAME. */
static void stepReady()
{
  if (!s_button.isPressed()) {
    return;
  }

  s_timer.enterCountdown(s_selectedMinutes);
  s_buzzer.startTicking();
  s_games[s_gameSelection]->start();

  printAccessPoint();
  Serial.printf_P(PSTR("GAME: %d\n"), s_gameSelection + 1);
  s_state = MainState::GAME;
}

/**
 * @brief GAME: the selected game does its work and gives the verdict: stay (RUNNING) or go to WIN (WON) or LOSE (LOST).
 *
 * The end sounds are the same for every game.
 * @param now The millis() value of this iteration.
 */
static void stepGame(uint32_t now)
{
  Game &game = *s_games[s_gameSelection];
  game.run(now);
  switch (game.check(s_timer.isTimerZero())) {
  case GameStatus::RUNNING:
    break;
  case GameStatus::WON:
    s_state = MainState::WIN;
    s_buzzer.startWin();
    break;
  case GameStatus::LOST:
    s_state = MainState::LOSE;
    s_buzzer.startLose();
    break;
  }
}

/**
 * @brief WIN and LOSE: shows the result once, remembers the time and goes to END.
 * @param now The millis() value of this iteration.
 * @param won true for WIN, false for LOSE.
 */
static void stepResult(uint32_t now, bool won)
{
  if (won) {
    s_timer.showYeah();
  } else {
    s_timer.showLose();
  }
  s_endEnteredAt = now;
  s_state = MainState::END;
}

/**
 * @brief END: mutes the buzzer once after END_MUTE_MS; nothing else, the device needs a restart to play again.
 * @param now The millis() value of this iteration.
 */
static void stepEnd(uint32_t now)
{
  if (!s_endMuted && now - s_endEnteredAt >= END_MUTE_MS) {
    s_buzzer.mute();
    s_endMuted = true;
  }
}

/**
 * @brief Arduino loop, one iteration: every driver, then the step of the current state, then the web server.
 *
 * Nothing in it may block (.claude/rules/concurrency.md).
 */
void loop()
{
  const uint32_t now = millis();
  for (IDriver *driver : s_drivers) {
    (void)driver->loop(now); // the drivers report nothing but 0
  }

  // FB: De statemachine wat netter implementeren en bij GAME de game aanroepen en de return waarde checken.
  switch (s_state) {
  case MainState::SELECT_GAME:
    stepSelectGame();
    break;
  case MainState::SELECT_TIME:
    stepSelectTime();
    break;
  case MainState::READY:
    stepReady();
    break;
  case MainState::GAME:
    stepGame(now);
    break;
  case MainState::WIN:
    stepResult(now, true);
    break;
  case MainState::LOSE:
    stepResult(now, false);
    break;
  case MainState::END:
    stepEnd(now);
    break;
  }

  // FB: Dan mag game niet blokkerend zijn. Misschien als requirement en misschien de main loop timen en als de time te groot
  //     dan aangeven in een WARNING en bij helegrote timings problemen, misschien zelfs een state ERROR erbij maken.
  s_server.handleClient();
}

/* END OF FILE */
