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
 * @file       : include/games/game_wires_pages.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The web pages of game 1 (the wires) as PROGMEM raw string literals with an inline SVG image:
 *               index_html, admin_html (links to /code) and code_html (two string placeholders, for the SSID
 *               and the wire code, see web_page.hpp). Definitions, so include this file from one .cpp only. No external
 *               resources: the access point has no internet (.claude/rules/game-and-web.md).
 * @date       : 23-12-2026
 * @version    : 1.1
 * @updates    : 20-02-2024 (MS): Initial code.
 *               27-03-2026 (MS): Improved code and documentation.
 *               23-12-2026 (MS): Split off from website.hpp, page text unchanged (plan 0002 step 3, ADR 0005).
 *               23-12-2026 (MS): Picture of the bomb replaced by an SVG.
 * @todo       :
 */
#include <Arduino.h>

extern const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
    <head>
        <meta name="viewport" content="width=device-width, initial-scale=1">
        <title>HTB</title>
    </head>
    <body>
        <center>
            <div style="width:300px; border 1px solid #000;">
                <H1>Do it yourself bom!</H1>
                <img src="data:image/svg+xml,<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1000 500' width='100%25' height='100%25'>
<defs>
<linearGradient id='redCylinder' x1='0%25' y1='0%25' x2='0%25' y2='100%25'>
<stop offset='0%25' stop-color='%23e53935'/>
<stop offset='28%25' stop-color='%23c62828'/>
<stop offset='78%25' stop-color='%238e1b1b'/>
<stop offset='100%25' stop-color='%235c1010'/>
</linearGradient>
<linearGradient id='redBox' x1='0%25' y1='0%25' x2='0%25' y2='100%25'>
<stop offset='0%25' stop-color='%23d32f2f'/>
<stop offset='100%25' stop-color='%23a31c1c'/>
</linearGradient>
<linearGradient id='blackPanel' x1='0%25' y1='0%25' x2='100%25' y2='0%25'>
<stop offset='0%25' stop-color='%231a1a1a'/>
<stop offset='50%25' stop-color='%23292929'/>
<stop offset='100%25' stop-color='%23141414'/>
</linearGradient>
<radialGradient id='buzzerGrad' cx='40%25' cy='40%25' r='60%25'>
<stop offset='0%25' stop-color='%23484848'/>
<stop offset='75%25' stop-color='%231c1c1c'/>
<stop offset='100%25' stop-color='%230d0d0d'/>
</radialGradient>
<g id='digit8'>
<polygon points='6,2 24,2 21,6 9,6' fill='%23d9e2ec'/>
<polygon points='7,20 23,20 25,22 23,24 7,24 5,22' fill='%23d9e2ec'/>
<polygon points='6,42 24,42 21,38 9,38' fill='%23d9e2ec'/>
<polygon points='4,4 8,7 7,19 4,21 2,19' fill='%23d9e2ec'/>
<polygon points='26,4 28,19 26,21 23,19 22,7' fill='%23d9e2ec'/>
<polygon points='4,23 7,25 6,37 2,40 2,25' fill='%23d9e2ec'/>
<polygon points='26,23 28,25 26,40 22,37 23,25' fill='%23d9e2ec'/>
<circle cx='31' cy='40' r='2.2' fill='%23d9e2ec'/>
</g>
</defs>
<g stroke='%23141414' stroke-width='3'>
<rect x='325' y='162' width='90' height='72' rx='14' fill='url(%23redCylinder)'/>
<rect x='325' y='234' width='90' height='72' rx='14' fill='url(%23redCylinder)'/>
</g>
<g stroke='%23141414' stroke-width='3'>
<rect x='705' y='162' width='95' height='72' rx='14' fill='url(%23redCylinder)'/>
<rect x='705' y='234' width='95' height='72' rx='14' fill='url(%23redCylinder)'/>
<path d='M 786,162 C 796,175 796,221 786,234' fill='none' stroke='%23141414' stroke-width='2.5'/>
<path d='M 786,234 C 796,247 796,293 786,306' fill='none' stroke='%23141414' stroke-width='2.5'/>
</g>
<g fill='none' stroke-linecap='round'>
<path d='M 382,199 C 215,120 155,255 328,275' stroke='%23111111' stroke-width='5.2'/>
<path d='M 382,199 C 215,120 155,255 328,275' stroke='%236d4c41' stroke-width='2.6'/>
<path d='M 382,170 C 175,112 175,152 412,178' stroke='%23111111' stroke-width='5.2'/>
<path d='M 382,170 C 175,112 175,152 412,178' stroke='%2343a047' stroke-width='2.6'/>
<path d='M 382,179 C 180,118 180,160 412,184' stroke='%23111111' stroke-width='5.2'/>
<path d='M 382,179 C 180,118 180,160 412,184' stroke='%23fdd835' stroke-width='2.6'/>
<path d='M 382,188 C 185,124 185,168 412,190' stroke='%23111111' stroke-width='5.2'/>
<path d='M 382,188 C 185,124 185,168 412,190' stroke='%23fb8c00' stroke-width='2.6'/>
<path d='M 382,197 C 190,130 190,176 412,196' stroke='%23111111' stroke-width='5.2'/>
<path d='M 382,197 C 190,130 190,176 412,196' stroke='%23e53935' stroke-width='2.6'/>
</g>
<g stroke='%23111111' stroke-width='2'>
<rect x='380' y='163' width='32' height='42' rx='2' fill='%231e1e1e'/>
<line x1='380' y1='174' x2='412' y2='174' stroke='%230d0d0d' stroke-width='1.5'/>
<line x1='380' y1='184' x2='412' y2='184' stroke='%230d0d0d' stroke-width='1.5'/>
<line x1='380' y1='194' x2='412' y2='194' stroke='%230d0d0d' stroke-width='1.5'/>
<rect x='396' y='167' width='7' height='4' fill='%23d0d0d0' stroke='none'/>
<rect x='396' y='177' width='7' height='4' fill='%23d0d0d0' stroke='none'/>
<rect x='396' y='187' width='7' height='4' fill='%23d0d0d0' stroke='none'/>
<rect x='396' y='197' width='7' height='4' fill='%23d0d0d0' stroke='none'/>
</g>
<g>
<path d='M 335,258 C 250,258 40,185 35,222 C 30,258 230,320 315,280' fill='none' stroke='%23141414' stroke-width='11' stroke-linecap='round'/>
<path d='M 335,258 C 250,258 40,185 35,222 C 30,258 230,320 315,280' fill='none' stroke='%23f5f5f5' stroke-width='6.5' stroke-linecap='round'/>
<g transform='translate(315, 244)'>
<rect x='18' y='3' width='28' height='20' rx='2' fill='%23e0e0e0' stroke='%23141414' stroke-width='2.5'/>
<line x1='24' y1='3' x2='24' y2='10' stroke='%23141414' stroke-width='2'/>
<line x1='30' y1='3' x2='30' y2='10' stroke='%23141414' stroke-width='2'/>
<line x1='36' y1='3' x2='36' y2='10' stroke='%23141414' stroke-width='2'/>
<line x1='24' y1='16' x2='24' y2='23' stroke='%23141414' stroke-width='2'/>
<line x1='30' y1='16' x2='30' y2='23' stroke='%23141414' stroke-width='2'/>
<line x1='36' y1='16' x2='36' y2='23' stroke='%23141414' stroke-width='2'/>
<rect x='46' y='0' width='52' height='26' rx='3' fill='%23f5f5f5' stroke='%23141414' stroke-width='2.5'/>
<rect x='52' y='5' width='12' height='16' fill='none' stroke='%23757575' stroke-width='1.5'/>
<circle cx='56' cy='9' r='1.2' fill='%23555555'/>
<circle cx='56' cy='17' r='1.2' fill='%23555555'/>
</g>
<g transform='translate(312, 267)'>
<rect x='0' y='3' width='25' height='18' rx='2' fill='%23e0e0e0' stroke='%23141414' stroke-width='2.5'/>
<line x1='6' y1='3' x2='6' y2='9' stroke='%23141414' stroke-width='2'/>
<line x1='12' y1='3' x2='12' y2='9' stroke='%23141414' stroke-width='2'/>
<line x1='18' y1='3' x2='18' y2='9' stroke='%23141414' stroke-width='2'/>
<line x1='6' y1='15' x2='6' y2='21' stroke='%23141414' stroke-width='2'/>
<line x1='12' y1='15' x2='12' y2='21' stroke='%23141414' stroke-width='2'/>
<line x1='18' y1='15' x2='18' y2='21' stroke='%23141414' stroke-width='2'/>
<rect x='25' y='0' width='75' height='25' rx='3' fill='%23f5f5f5' stroke='%23141414' stroke-width='2.5'/>
<circle cx='42' cy='12.5' r='2' fill='%23757575'/>
<line x1='44' y1='12.5' x2='62' y2='12.5' stroke='%23757575' stroke-width='1.5'/>
</g>
</g>
<g>
<rect x='410' y='114' width='310' height='206' rx='4' fill='url(%23redBox)' stroke='%23141414' stroke-width='3.5'/>
<rect x='410' y='114' width='88' height='206' rx='2' fill='url(%23blackPanel)' stroke='%23141414' stroke-width='3.5'/>
<rect x='712' y='114' width='8' height='206' rx='1' fill='%231a1a1a' stroke='%23141414' stroke-width='2'/>
<line x1='499' y1='118' x2='711' y2='118' stroke='%23ff6659' stroke-width='2' opacity='0.6'/>
<line x1='499' y1='316' x2='711' y2='316' stroke='%235c0000' stroke-width='3' opacity='0.7'/>
</g>
<g transform='translate(526, 130)'>
<rect x='0' y='0' width='180' height='60' rx='3' fill='%23222222' stroke='%23111111' stroke-width='3'/>
<rect x='4' y='4' width='172' height='52' rx='2' fill='%23141414' stroke='%23777777' stroke-width='1.5'/>
<use href='%23digit8' x='10' y='8'/>
<use href='%23digit8' x='50' y='8'/>
<circle cx='91' cy='24' r='2.5' fill='%23d9e2ec'/>
<circle cx='91' cy='36' r='2.5' fill='%23d9e2ec'/>
<use href='%23digit8' x='98' y='8'/>
<use href='%23digit8' x='138' y='8'/>
</g>
<g transform='translate(616, 208)'>
<ellipse cx='0' cy='4' rx='22' ry='20' fill='%23111111' opacity='0.6'/>
<circle cx='0' cy='0' r='20' fill='url(%23buzzerGrad)' stroke='%23111111' stroke-width='2.5'/>
<circle cx='0' cy='0' r='15' fill='none' stroke='%233a3a3a' stroke-width='1'/>
<circle cx='0' cy='0' r='3.2' fill='%23050505'/>
</g>
<g transform='translate(686, 196)'>
<rect x='0' y='0' width='24' height='24' rx='2' fill='%239e9e9e' stroke='%23141414' stroke-width='2'/>
<rect x='3' y='3' width='18' height='18' fill='%232b2b2b'/>
<circle cx='12' cy='12' r='6.5' fill='%23141414' stroke='%23666666' stroke-width='1.5'/>
<circle cx='3' cy='3' r='1.2' fill='%23141414'/>
<circle cx='21' cy='3' r='1.2' fill='%23141414'/>
<circle cx='3' cy='21' r='1.2' fill='%23141414'/>
<circle cx='21' cy='21' r='1.2' fill='%23141414'/>
</g>
<g transform='translate(512, 268)' fill='none' stroke='%23f5f5f5' stroke-width='3.2' stroke-linecap='round' stroke-linejoin='round'>
<path d='M 0,0 L 0,26 M 11,0 L 11,26 M 0,13 L 11,13'/>
<path d='M 18,26 L 23.5,0 L 29,26 M 19.8,18 L 27.2,18'/>
<path d='M 46,4.5 C 45,1.5 43,0 40.5,0 C 37,0 35,3 35,7 L 35,19 C 35,23 37,26 40.5,26 C 43,26 45,24.5 46,21.5'/>
<path d='M 53,0 L 53,26 M 64,0 L 53.5,13.5 L 64.5,26'/>
<path d='M 79,0 L 91,0 M 85,0 L 85,26'/>
<path d='M 97,0 L 97,26 M 108,0 L 108,26 M 97,13 L 108,13'/>
<path d='M 125,0 L 115,0 L 115,26 L 125,26 M 115,12.5 L 123,12.5'/>
<path d='M 141,0 L 147.5,0 C 150.5,0 152,1.8 152,5.5 C 152,9 150.5,11.5 147.5,12 L 141,12 L 141,0 Z'/>
<path d='M 141,12 L 148,12 C 151.5,12 153,14.5 153,19 C 153,23.5 151,26 147.5,26 L 141,26 L 141,12 Z'/>
<rect x='160' y='0' width='11.5' height='26' rx='5.5'/>
<path d='M 179,26 L 179,0 L 186,16 L 193,0 L 193,26'/>
</g>
</svg>" width="300" height="150" alt="Red dot" />
            <h2>Introduction</h2>
            You have purchased your own do it your self bomb. Welcome to the web page which 
            hosted by your own bomb. Yes, it is an IoT bomb! You have followed the manual and now ready to configuere 
            and setup your bom. Time for action.

            <h2>Be careful</h2>
            Pay attention. Do handle the bomb with care. Any movement can lead to a possible explosion.
            Make sure you are in a calm and non-static environment.
            Remember, it's essential to remain calm. Panic only leads to sweaty hands, and that helps no one!

            <h2>Dismantling</h2>
            What? You should go for your target. Dismantling is a very dangerous action if you want to do it.
            It is possible that you need to dismantle the bomb. It is possible, but very difficult. So, just 
            go for it, but do not wait too long.

            <p><footer>Copyright 2017 (c) htb.jmnl.nl</footer></p>
        </div>

    </center>
</body>
</html>
)rawliteral";

extern const char admin_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>HTB - Admin</title>
    <style>
        table {
            width: 100%;
            border-collapse: collapse;
        }
        th, td {
            border: 1px solid black;
            padding: 8px;
            text-align: left;
        }
        th {
            background-color: #f2f2f2;
        }
        .warning-box {
            background-color: red;
            color: white;
            padding: 20px;
            text-align: center;
            font-size: 20px;
            font-weight: bold;
            border: 2px solid darkred;
            width: 500px;
            margin: 0 auto;
            border-radius: 10px;
        }
    </style>
</head>
<body>

<h1>Admin page</h1>

<div class="warning-box">
    The bomb is live! Settings cannot be changed! Disable this admin page before using the bomb in a live situation.
</div>
<br>

<table>
    <thead>
        <tr>
            <th>Parameter</th>
            <th>Description</th>
            <th>Options/Range</th>
            <th>Default</th>
        </tr>
    </thead>
    <tbody>
        <tr>
            <td>Countdown Timer</td>
            <td>Sets the countdown duration before the simulated detonation.</td>
            <td>1 to 90 minutes</td>
            <td>30 minutes</td>
        </tr>
        <tr>
            <td>Beep Frequency</td>
            <td>Determines the interval at which the device emits a beeping sound.</td>
            <td>1 second to 30 seconds</td>
            <td>1 seconds</td>
        </tr>
        <tr>
            <td>LED Light Pattern</td>
            <td>Configures the flashing pattern of the LED indicators.</td>
            <td>Steady, Blinking, Pulsing, Random</td>
            <td>Blinking</td>
        </tr>
        <tr>
            <td>Wire Colors</td>
            <td>Sets the color scheme for the device's wires for easy identification.</td>
            <td>Red, Blue, Green; Yellow, Purple, Orange; Black, White, Gray</td>
            <td>Red, Blue, Green</td>
        </tr>
        <tr>
            <td>Activation Code</td>
            <td>Specifies the code required to arm the device.</td>
            <td>4-digit number</td>
            <td>1234</td>
        </tr>
        <tr>
            <td>Deactivation Code</td>
            <td>Specifies the code required to disarm the device. It determines the order of the wires to pull or cut. Make sure it is password protected before using the bomb.</td>
            <td>4-digit hex number</td>
            <td><a href="/code">show secret code</a></td>
        </tr>
        <tr>
            <td>Sound Effects</td>
            <td>Chooses the sound effect played by the device.</td>
            <td>Beep, Buzz, Click, Custom sound (upload required)</td>
            <td>Beep</td>
        </tr>
        <tr>
            <td>Simulated Explosive Force</td>
            <td>Displays the simulated explosive force level.</td>
            <td>Low, Medium, High, Maximum</td>
            <td>Medium</td>
        </tr>
        <tr>
            <td>Error Messages</td>
            <td>Customizes the error messages displayed during malfunction.</td>
            <td>"Incorrect wire!", "Try again.", "Error detected."</td>
            <td>"Incorrect wire!"</td>
        </tr>
        <tr>
            <td>Display Brightness</td>
            <td>Adjusts the brightness of the display screen.</td>
            <td>1 (dim) to 10 (bright)</td>
            <td>5</td>
        </tr>
        <tr>
            <td>Temperature Sensor Sensitivity</td>
            <td>Simulates the sensitivity of the device to temperature changes.</td>
            <td>1 (low sensitivity) to 10 (high sensitivity)</td>
            <td>5</td>
        </tr>
        <tr>
            <td>Voice Activation</td>
            <td>Enables or disables voice command functionality for arming or disarming.</td>
            <td>On, Off</td>
            <td>Off</td>
        </tr>
        <tr>
            <td>Simulated GPS Location</td>
            <td>Sets a simulated GPS location for the device.</td>
            <td>Latitude and Longitude coordinates</td>
            <td>0.0000, 0.0000</td>
        </tr>
        <tr>
            <td>Random Event Generator</td>
            <td>Adds random events during the countdown.</td>
            <td>"Wire switch challenge", "Countdown speed doubled", "Bonus time added"</td>
            <td>Off</td>
        </tr>
    </tbody>
</table>
</body>
</html>
)rawliteral";

extern const char code_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
    <head>
        <meta name="viewport" content="width=device-width, initial-scale=1">
        <title>HTB</title>
    </head>
    <body>
      <center>
        <p>The unique wire deactivation code for %s:</p>
        <p>%.4s</p>
      </center>
    </body>
</html>
)rawliteral";

/* END OF FILE */
