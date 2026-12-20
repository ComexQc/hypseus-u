/*
 * wiiu_wiimote.h - Wii Remote light gun for the Wii U port.
 *
 * Reads the Wii Remote pointer (IR, needs the sensor bar) and turns it into
 * SDL mouse events, so Singe gun games can be played like with a light gun:
 *   point = aim, B (trigger) = left click / shoot, A = right click,
 *   + = Start, - = Coin.
 * The GamePad touch screen keeps working as well.
 */
#ifndef WIIU_WIIMOTE_H
#define WIIU_WIIMOTE_H

#include <SDL.h>

// Call once per frame, before polling SDL events.
// mouse: also drive the mouse (only when the game uses one).
// + and - are always sent as Start (key 1) and Coin (key 5).
void wiiu_wiimote_poll(SDL_Window *window, bool mouse);

#endif
