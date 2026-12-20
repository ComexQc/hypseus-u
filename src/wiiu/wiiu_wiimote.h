/*
 * wiiu_wiimote.h - Wii Remote light gun for the Wii U port.
 *
 * Reads the Wii Remote pointer (IR, needs the sensor bar) and turns it into
 * SDL mouse events, so Singe gun games can be played like with a light gun:
 *   point = aim, B (trigger) = left click / shoot, A = right click.
 * The GamePad touch screen keeps working as well.
 */
#ifndef WIIU_WIIMOTE_H
#define WIIU_WIIMOTE_H

#include <SDL.h>

// Call once per frame, before polling SDL events.
void wiiu_wiimote_poll(SDL_Window *window);

#endif
