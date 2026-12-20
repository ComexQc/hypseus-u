/* wiiu_wiimote.cpp - see wiiu_wiimote.h */
#include "wiiu_wiimote.h"

#include <padscore/kpad.h>
#include <padscore/wpad.h>

namespace {

bool s_dpd_on[4] = { false, false, false, false };
uint32_t s_hold[4] = { 0, 0, 0, 0 };
int s_last_x = -1, s_last_y = -1;

void push_motion(SDL_Window *win, int x, int y)
{
    SDL_Event e = {};
    e.type = SDL_MOUSEMOTION;
    e.motion.windowID = SDL_GetWindowID(win);
    e.motion.which = 0;
    e.motion.x = x;
    e.motion.y = y;
    e.motion.xrel = (s_last_x < 0) ? 0 : x - s_last_x;
    e.motion.yrel = (s_last_y < 0) ? 0 : y - s_last_y;
    SDL_PushEvent(&e);
    s_last_x = x;
    s_last_y = y;
}

void push_button(SDL_Window *win, Uint8 button, bool down)
{
    SDL_Event e = {};
    e.type = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    e.button.windowID = SDL_GetWindowID(win);
    e.button.which = 0;
    e.button.button = button;
    e.button.state = down ? SDL_PRESSED : SDL_RELEASED;
    e.button.clicks = 1;
    e.button.x = s_last_x < 0 ? 0 : s_last_x;
    e.button.y = s_last_y < 0 ? 0 : s_last_y;
    SDL_PushEvent(&e);
}

void push_key(SDL_Window *win, SDL_Keycode key, bool down)
{
    SDL_Event e = {};
    e.type = down ? SDL_KEYDOWN : SDL_KEYUP;
    e.key.windowID = SDL_GetWindowID(win);
    e.key.state = down ? SDL_PRESSED : SDL_RELEASED;
    e.key.keysym.sym = key;
    e.key.keysym.scancode = SDL_GetScancodeFromKey(key);
    SDL_PushEvent(&e);
}

} // namespace

void wiiu_wiimote_poll(SDL_Window *window, bool mouse)
{
    if (!window) return;
    int w = 0, h = 0;
    SDL_GetWindowSize(window, &w, &h);
    if (w <= 0 || h <= 0) return;

    bool moved = false;
    for (int chan = 0; chan < 4; chan++) {
        KPADStatus st;
        KPADError err = KPAD_ERROR_OK;
        int n = KPADReadEx((KPADChan)chan, &st, 1, &err);
        if (n <= 0 || err != KPAD_ERROR_OK) continue; // no new sample / not connected

        if (!s_dpd_on[chan]) { // make sure the IR camera is on
            KPADEnableDPD((KPADChan)chan);
            s_dpd_on[chan] = true;
        }

        // aim: first remote pointing at the screen drives the cursor
        if (mouse && !moved && st.posValid > 0) {
            float fx = (st.pos.x + 1.0f) * 0.5f, fy = (st.pos.y + 1.0f) * 0.5f;
            if (fx < 0) fx = 0; else if (fx > 1) fx = 1;
            if (fy < 0) fy = 0; else if (fy > 1) fy = 1;
            int x = (int)(fx * (w - 1)), y = (int)(fy * (h - 1));
            if (x != s_last_x || y != s_last_y) push_motion(window, x, y);
            moved = true;
        }

        // buttons, from the held state so samples SDL reads first are not lost
        uint32_t hold = st.hold, prev = s_hold[chan];
        if (mouse && ((hold ^ prev) & WPAD_BUTTON_B))
            push_button(window, SDL_BUTTON_LEFT, hold & WPAD_BUTTON_B);
        if (mouse && ((hold ^ prev) & WPAD_BUTTON_A))
            push_button(window, SDL_BUTTON_RIGHT, hold & WPAD_BUTTON_A);
        // + = Start, - = Coin (the keys of KEY_START1 / KEY_COIN1)
        if ((hold ^ prev) & WPAD_BUTTON_PLUS)
            push_key(window, SDLK_1, hold & WPAD_BUTTON_PLUS);
        if ((hold ^ prev) & WPAD_BUTTON_MINUS)
            push_key(window, SDLK_5, hold & WPAD_BUTTON_MINUS);
        s_hold[chan] = hold;
    }
}
