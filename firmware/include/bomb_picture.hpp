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
 * @file       : include/bomb_picture.hpp
 * @author     : Maurice Snoeren (MS)
 * @description: The picture of the bomb, stored once in flash for every page that shows it: the dashboard and the page
 * / of games 1 and 3.
 * @date       : 25-12-2026
 * @version    : 1.0
 * @updates    : 25-12-2026 (MS): Initial code, the picture taken from game_wires_pages.hpp.
 * @todo       :
 */
#include <Arduino.h>

/**
 * @brief The bomb as inline SVG, a PROGMEM text.
 *
 * It moves with the classes "d" (blinks), "s" (sparks along the wires) and "o" (ring of the buzzer) of the page around
 * it. It uses the ids a to g and r, so a page can hold it once and has no other elements with these ids.
 */
extern const char bomb_picture[] PROGMEM;

/* END OF FILE */
