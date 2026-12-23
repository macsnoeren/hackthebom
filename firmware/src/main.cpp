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
 *               This file holds the main state machine, the Wi-Fi access point, the web routes and the EEPROM
 *               password; the hardware lives in the driver headers under include/ and the pins in board.h.
 *               The hardware:
 *               - Passive buzzer connected to D8 and GND.
 *               - 7-segment display connected to SCL (D1), SDA (D2), 5V and GND.
 *               - Button connected to D3.
 *               - 5 defuse wires connected to 1 (A0), 2 (D0), 3 (D5), 4 (D6), 5 (D7)
 *                 Wire connections: - A0 --- 3V3
 *                                   - D0 --- GND (external pull-up 100K to 3V3)
 *                                   - D5/D6/D7 --- GND (select internal pull-up)
 * @date       : 22-12-2026
 * @version    : 1.2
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
#include <timer.hpp>
#include <website.hpp>
#include <wires.hpp>

// ---------------------------------------------------------------------------------------------------------------
// Fixed values
// ---------------------------------------------------------------------------------------------------------------

// Access point identity: SSID "HTB-<chip id>" and the 20-digit game 1 password from EEPROM (docs/DESIGN.md
// section 5). Filled once in setup(); both are printed on the serial port by design (game-and-web.md).
constexpr uint8_t SSID_MAX = 15; // "HTB-" and up to 10 decimal digits of the 32-bit chip id
constexpr uint8_t PASSWORD_DIGITS = 20;
constexpr uint8_t PASSWORD_DIGIT_RANGE = 10; // a digit 0..9
constexpr uint8_t ACCESS_POINT_HIDDEN = 0;
constexpr uint8_t ACCESS_POINT_MAX_CLIENTS = 1; // one client allowed, by design
constexpr uint8_t CHANNEL_MIN = 1;
constexpr uint8_t CHANNEL_MAX_EXCLUSIVE = 13; // random(1, 13): channel 1..12
constexpr uint16_t WEB_SERVER_PORT = 80;

// EEPROM layout (docs/DESIGN.md section 5): marker byte, then one password digit per byte.
constexpr uint16_t EEPROM_SIZE = 512;
constexpr uint8_t EEPROM_MARKER = 0x55;
constexpr uint8_t EEPROM_MARKER_ADDRESS = 0;
constexpr uint8_t EEPROM_PASSWORD_ADDRESS = 1;

// Game 2 fixed values: intentional game design (game-and-web.md), the manual describes them.
static const char GAME2_WIFI_PASSWORD[] = "h4cKTh!5";
static const char GAME2_DEFUSE_CODE[] = "BC84";
constexpr uint8_t MAX_WEB_ATTEMPTS = 3; // the fourth non-empty attempt loses, even when correct

// Game selection and time selection, as the teacher makes them with the button.
constexpr uint8_t GAME_1_SELECTED = 0; // wires (minor); the serial line "GAME: n" prints this index
constexpr uint8_t GAME_2_SELECTED = 1; // web code (first year)
constexpr uint8_t GAME_COUNT = 2;
constexpr uint8_t DEFAULT_MINUTES = 50;
constexpr uint8_t MINUTES_STEP = 5;
constexpr uint8_t MINUTES_MODULO = 100; // 95 + 5 wraps to 0

// END state: the buzzer is muted this long after the WIN/LOSE transition.
constexpr uint32_t END_MUTE_MS = 20000;

// Game 2 web attempts: longer codes are cut off; the real code has 4 characters.
constexpr uint8_t WEB_CODE_MAX = 32;

// 404 text of firmware 1.2, in parts; the request values are streamed between them (handleNotFound).
static const char NOT_FOUND_HEAD[] PROGMEM = "File Not Found\n\nURI: ";
static const char NOT_FOUND_METHOD[] PROGMEM = "\nMethod: ";
static const char NOT_FOUND_ARGUMENTS[] PROGMEM = "\nArguments: ";
static const char NOT_FOUND_ARG_INDENT[] PROGMEM = " ";
static const char NOT_FOUND_ARG_SEPARATOR[] PROGMEM = ": ";
static const char NOT_FOUND_NEWLINE[] PROGMEM = "\n";
constexpr uint8_t MAX_404_ARGUMENTS = 32; // bound of the argument listing
constexpr uint8_t DECIMAL_INT_CHARS = 12; // "-2147483648" and NUL
constexpr uint8_t DECIMAL_BASE = 10;

// ---------------------------------------------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------------------------------------------

/* The main state machine. The teacher selects the game and the time, starts the game, and the device ends in
   END until it is power cycled (docs/DESIGN.md section 3). */
enum class MainState : uint8_t {
  SELECT_GAME, ///< The teacher chooses the game (short press toggles, long press confirms).
  SELECT_TIME, ///< The teacher sets the time (short press +5 minutes, long press confirms).
  READY,       ///< Waiting for the short press that starts the game.
  GAME_1,      ///< Game 1, the wires, is running.
  GAME_2,      ///< Game 2, the web code, is running.
  WIN,         ///< The bomb was defused: show YEAH, then END.
  LOSE,        ///< The bomb went off: show LOSE, then END.
  END,         ///< Game over; the buzzer is muted after END_MUTE_MS; a restart is needed to play again.
};

static MainState s_state = MainState::SELECT_GAME;
static uint8_t s_gameSelection = GAME_1_SELECTED;
static uint8_t s_selectedMinutes = DEFAULT_MINUTES;
static uint8_t s_channel = (uint8_t)random(CHANNEL_MIN, CHANNEL_MAX_EXCLUSIVE); // drawn once at boot, as in 1.2

static char s_ssid[SSID_MAX + 1] = "";
static char s_password[PASSWORD_DIGITS + 1] = "";

// Game 2 defuse attempts: handleRoot() records, handleWebAttempt() (every iteration, before the state machine)
// counts and acts, the state machine decides. The last code stays until the next request, as in 1.2.
static char s_webCode[WEB_CODE_MAX + 1] = ""; // last `code` argument sent to /, possibly empty
static bool s_webAttemptPending = false;      // a request to / arrived while game 2 is selected
static uint8_t s_webAttempts = 0;             // non-empty attempts so far

// END state: time of the WIN/LOSE transition and whether the buzzer has been muted since.
static uint32_t s_endEnteredAt = 0;
static bool s_endMuted = false;

// The hardware drivers (.claude/rules/concurrency.md), in the order their loop() runs.
static Timer s_timer;
static Buzzer s_buzzer;
static Button s_button;
static Wires s_wires;
static IDriver *const s_drivers[] = {&s_timer, &s_buzzer, &s_button, &s_wires};

// DYN-ALLOC-OK: the web server is a core API object, created once at boot.
static ESP8266WebServer s_server(WEB_SERVER_PORT);

// ---------------------------------------------------------------------------------------------------------------
// Setup
// ---------------------------------------------------------------------------------------------------------------

// Loads the game 1 password from EEPROM, or generates and stores it on the first boot (DESIGN.md section 5).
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

// Prints the SSID and the password: by design the teacher reads them on the serial port.
static void printAccessPoint()
{
  Serial.printf_P(PSTR("%s / %s\n"), s_ssid, s_password);
}

// Starts the access point with the given password; the SSID and the channel stay the same.
static void startAccessPoint(const char *password)
{
  if (!WiFi.softAP(s_ssid, password, s_channel, ACCESS_POINT_HIDDEN, ACCESS_POINT_MAX_CLIENTS)) {
    Serial.println(F("Access point failed!"));
  }
}

static void handleRoot();
static void handleAdmin();
static void handleCode();
static void handleNotFound();

// The web routes (DESIGN.md section 4). Adding a route is a plan step (game-and-web.md).
static void setupWebServer()
{
  s_server.on("/", handleRoot);
  s_server.on("/admin", handleAdmin);
  s_server.on("/code", handleCode);
  s_server.onNotFound(handleNotFound);
  s_server.begin();
}

void setup()
{
  Serial.begin(board::SERIAL_BAUD);
  Serial.println(F("\nStarting HackTheBom Firmware..."));

  // The SSID as firmware 1.2 built it: "HTB-" and the decimal chip id. Always fits (see SSID_MAX).
  (void)snprintf_P(s_ssid, sizeof(s_ssid), PSTR("HTB-%u"), (unsigned)system_get_chip_id());

  setupPassword();

  for (IDriver *driver : s_drivers) {
    if (driver->setup() != 0) {
      Serial.println(F("Driver setup failed!"));
    }
  }

  printAccessPoint();
  startAccessPoint(s_password);
  // DYN-ALLOC-OK: softAPIP().toString() is a core String, once at boot.
  Serial.printf_P(PSTR("AP IP address (channel %d): %s\n"), s_channel, WiFi.softAPIP().toString().c_str());

  setupWebServer();

  // First state: blinking display with the selected game.
  s_timer.blink(true);
  s_timer.showGameSelection((uint8_t)(s_gameSelection + 1));

  // Test the buzzer!
  s_buzzer.requestBeep();

  Serial.println(F("Ready."));
}

// ---------------------------------------------------------------------------------------------------------------
// Main state machine: one function per state, called from loop()
// ---------------------------------------------------------------------------------------------------------------

/**
 * Takes the pending wire cut events of this iteration. With `act` (game 1 running) a correct cut gives the
 * correct beep, a wrong cut the wrong beep and the ticking at double speed; without `act` the events are
 * dropped (ADR 0003). Bounded: at most one event per wire per game.
 */
static void handleWireCuts(bool act)
{
  for (uint8_t i = 0; i < Wires::WIRE_COUNT; i++) {
    const Wires::CutEvent event = s_wires.takeCutEvent();
    if (event == Wires::CutEvent::NONE) {
      break;
    }
    if (!act) {
      continue;
    }
    if (event == Wires::CutEvent::CORRECT) {
      s_buzzer.requestBeep(Buzzer::WIRE_CORRECT_HZ, Buzzer::WIRE_BEEP_MS, Buzzer::WIRE_BEEP_MS);
    } else {
      s_buzzer.requestBeep(Buzzer::WIRE_WRONG_HZ, Buzzer::WIRE_BEEP_MS, Buzzer::WIRE_BEEP_MS);
      s_buzzer.startTicking(Buzzer::FAST_TICK_PERIOD_MS); // double speed
    }
  }
}

/**
 * Applies the web request that handleRoot() recorded, once per request, before the state machine runs. As in
 * 1.2: whenever game 2 is selected, in any state, a non-empty code counts as an attempt and sets the ticking to
 * double speed; the code itself is judged by the state machine in GAME_2.
 */
static void handleWebAttempt()
{
  if (!s_webAttemptPending) {
    return;
  }
  s_webAttemptPending = false;

  if (s_webCode[0] != '\0') {
    s_webAttempts++;
    s_buzzer.startTicking(Buzzer::FAST_TICK_PERIOD_MS); // double speed
  }
  Serial.printf_P(PSTR("webDefusingCode: %s\n"), s_webCode);
}

// SELECT_GAME: short press toggles game 1 / game 2, long press confirms and goes to the time selection.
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
    s_buzzer.requestBeep();
  }
}

// SELECT_TIME: short press adds 5 minutes (wraps at 100), long press confirms and goes to READY.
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

// READY: a short press starts the game: countdown, ticking, a fresh wire order; game 2 switches the access
// point to its fixed password.
static void stepReady()
{
  if (!s_button.isPressed()) {
    return;
  }

  s_timer.enterCountdown(s_selectedMinutes);
  s_buzzer.startTicking();
  (void)s_wires.reset(); // fresh wire order and code; always 0

  printAccessPoint();
  Serial.printf_P(PSTR("GAME: %d\n"), s_gameSelection + 1);

  if (s_gameSelection == GAME_2_SELECTED) {
    startAccessPoint(GAME2_WIFI_PASSWORD);
    s_state = MainState::GAME_2;
  } else {
    s_state = MainState::GAME_1;
  }
}

// GAME_1: the wires decide; time over or two mistakes loses.
static void stepGame1()
{
  handleWireCuts(true);
  if (s_wires.isWin()) {
    s_state = MainState::WIN;
    s_buzzer.startWin();
  }
  if (s_timer.isTimerZero() || s_wires.isLose()) {
    s_state = MainState::LOSE;
    s_buzzer.startLose();
  }
}

// GAME_2: the last web code decides; time over or more than MAX_WEB_ATTEMPTS attempts loses, also when the
// last attempt was the correct one (as in 1.2).
static void stepGame2()
{
  if (strcmp(s_webCode, GAME2_DEFUSE_CODE) == 0) {
    s_state = MainState::WIN;
    s_buzzer.startWin();
  }
  if (s_timer.isTimerZero() || s_webAttempts > MAX_WEB_ATTEMPTS) {
    s_state = MainState::LOSE;
    s_buzzer.startLose();
  }
}

// WIN / LOSE: show the result once, remember the time, go to END.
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

// END: mute the buzzer once after END_MUTE_MS; nothing else, the device needs a restart to play again.
static void stepEnd(uint32_t now)
{
  if (!s_endMuted && now - s_endEnteredAt >= END_MUTE_MS) {
    s_buzzer.mute();
    s_endMuted = true;
  }
}

void loop()
{
  const uint32_t now = millis();
  for (IDriver *driver : s_drivers) {
    (void)driver->loop(now); // the drivers report nothing but 0
  }

  // A web request recorded by handleRoot() is applied here, before the state machine decides.
  handleWebAttempt();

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
  case MainState::GAME_1:
    stepGame1();
    break;
  case MainState::GAME_2:
    stepGame2();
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

  // Wire cuts only have an effect during game 1 (ADR 0003); elsewhere the events are dropped.
  if (s_state != MainState::GAME_1) {
    handleWireCuts(false);
  }

  s_server.handleClient();
}

// ---------------------------------------------------------------------------------------------------------------
// Web routes (DESIGN.md section 4). Handlers record and answer; they take no game decision.
// ---------------------------------------------------------------------------------------------------------------

// http://<ip>/: the game page; in game 2 the `code` argument is the defuse attempt, recorded for the loop.
static void handleRoot()
{
  if (s_gameSelection == GAME_2_SELECTED) {
    s_server.send_P(200, PSTR("text/html"), index_html_2);
    // DYN-ALLOC-OK: server.arg() returns a core String; copied once into the bounded buffer and dropped.
    (void)strlcpy(s_webCode, s_server.arg("code").c_str(), sizeof(s_webCode)); // longer codes are cut off
    s_webAttemptPending = true;
  } else {
    s_server.send_P(200, PSTR("text/html"), index_html);
  }
}

// http://<ip>/admin: links to /code. No authentication, by design (game-and-web.md).
static void handleAdmin()
{
  s_server.send_P(200, PSTR("text/html"), admin_html);
}

/* A "%s" or "%.<digits>s" conversion found in a PROGMEM page: where it starts, how many bytes it spans and the
   precision (0 = whole field), as snprintf() interpreted it in firmware 1.2. */
struct Placeholder {
  size_t at;
  uint8_t size;
  uint8_t precision;
};

// Finds the next string conversion in the PROGMEM text `page` at or after `from`; `at == length` when none.
static Placeholder findPlaceholder(PGM_P page, size_t length, size_t from)
{
  Placeholder found = {length, 0, 0};
  for (size_t i = from; i + 1 < length; i++) {
    if (pgm_read_byte(page + i) != '%') {
      continue;
    }
    size_t j = i + 1;
    uint8_t precision = 0;
    if (pgm_read_byte(page + j) == '.') {
      for (j++; j < length && isdigit(pgm_read_byte(page + j)); j++) {
        precision = (uint8_t)(precision * DECIMAL_BASE + (pgm_read_byte(page + j) - '0'));
      }
    }
    if (j < length && pgm_read_byte(page + j) == 's') {
      found.at = i;
      found.size = (uint8_t)(j - i + 1);
      found.precision = precision;
      return found;
    }
  }
  return found;
}

// Bytes of `field` that a placeholder shows: all of it, or at most its precision.
static size_t fieldLength(const char *field, const Placeholder &placeholder)
{
  const size_t length = strlen(field);
  return (placeholder.precision > 0 && length > placeholder.precision) ? placeholder.precision : length;
}

/**
 * Streams a PROGMEM page that holds two string conversions ("%s" or "%.<digits>s"), with `first` and `second`
 * filled in as snprintf() did in firmware 1.2, without a RAM copy of the page: the Content-Length is computed
 * first, then the parts are sent from flash. A page without two placeholders is sent as it is, with a serial
 * line.
 */
static void sendPageWithTwoFields(PGM_P page, const char *first, const char *second)
{
  const size_t length = strlen_P(page);
  const Placeholder p1 = findPlaceholder(page, length, 0);
  const Placeholder p2 = findPlaceholder(page, length, p1.at + p1.size);
  if (p2.at >= length) {
    Serial.println(F("Page without two placeholders sent as it is!"));
    s_server.send_P(200, PSTR("text/html"), page);
    return;
  }

  const size_t firstLength = fieldLength(first, p1);
  const size_t secondLength = fieldLength(second, p2);
  s_server.setContentLength(length - p1.size - p2.size + firstLength + secondLength);
  s_server.send_P(200, PSTR("text/html"), PSTR(""));
  s_server.sendContent_P(page, p1.at);
  s_server.sendContent(first, firstLength);
  s_server.sendContent_P(page + p1.at + p1.size, p2.at - p1.at - p1.size);
  s_server.sendContent(second, secondLength);
  s_server.sendContent_P(page + p2.at + p2.size);
}

// http://<ip>/code: code_html with the SSID and the wire code of this game. No authentication, by design.
static void handleCode()
{
  sendPageWithTwoFields(code_html, s_ssid, s_wires.code());
}

/**
 * A route that does not exist: the 404 text of firmware 1.2 (URI, method, arguments), streamed in parts with
 * the length computed first, so nothing is copied into a buffer. At most MAX_404_ARGUMENTS are listed. The
 * request values come from the core as text references and are sent as they are.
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

/* END OF FILE */
