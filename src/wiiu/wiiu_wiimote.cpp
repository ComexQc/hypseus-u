/* wiiu_wiimote.cpp - see wiiu_wiimote.h */
#include "wiiu_wiimote.h"

#include <padscore/kpad.h>
#include <padscore/wpad.h>

#include "../manymouse/manymouse.h"
#include "../video/video.h"

namespace {

// ManyMouse (2 player gun games): one "mouse" per Wii Remote channel
const int MM_CHANS = 4;
const int MM_RANGE = 65535;
const int MM_QUEUE = 64;
ManyMouseEvent s_mm_queue[MM_QUEUE];
int s_mm_head = 0, s_mm_count = 0;
bool s_mm_active = false;
bool s_mm_valid[MM_CHANS] = { false, false, false, false };
int s_mm_x[MM_CHANS] = { -1, -1, -1, -1 }, s_mm_y[MM_CHANS] = { -1, -1, -1, -1 };

void mm_push(ManyMouseEventType type, int dev, int item, int value)
{
    if (s_mm_count >= MM_QUEUE) return; // full: drop (next frame catches up)
    ManyMouseEvent &e = s_mm_queue[(s_mm_head + s_mm_count) % MM_QUEUE];
    e.type = type;
    e.device = (unsigned int)dev;
    e.item = (unsigned int)item;
    e.value = value;
    e.minval = 0;
    e.maxval = MM_RANGE;
    s_mm_count++;
}

void mm_move(int dev, int x, int y)
{
    if (x != s_mm_x[dev]) { mm_push(MANYMOUSE_EVENT_ABSMOTION, dev, 0, x); s_mm_x[dev] = x; }
    if (y != s_mm_y[dev]) { mm_push(MANYMOUSE_EVENT_ABSMOTION, dev, 1, y); s_mm_y[dev] = y; }
}

int mm_init(const unsigned char) { s_mm_active = true; s_mm_count = 0; return MM_CHANS; }
void mm_quit(void) { s_mm_active = false; s_mm_count = 0; }
const char *mm_name(unsigned int index)
{
    static const char *names[MM_CHANS] = { "Wii Remote 1", "Wii Remote 2",
                                           "Wii Remote 3", "Wii Remote 4" };
    return index < MM_CHANS ? names[index] : NULL;
}
int mm_poll(ManyMouseEvent *event)
{
    if (s_mm_count == 0) return 0;
    *event = s_mm_queue[s_mm_head];
    s_mm_head = (s_mm_head + 1) % MM_QUEUE;
    s_mm_count--;
    return 1;
}

const ManyMouseDriver s_mm_driver = { "Wii U Remotes", mm_init, mm_quit, mm_name, mm_poll };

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

extern "C" const ManyMouseDriver *ManyMouseDriver_wiiu = &s_mm_driver;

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

        if (mouse && s_mm_active) {
            // one gun per remote, in game picture coordinates (the bezel
            // around a 4:3 picture is off screen = reload)
            if (st.posValid > 0) {
                SDL_Rect area = video::get_logical_rect();
                SDL_Rect pic = video::get_scaling_rect();
                if (area.w <= 0 || pic.w <= 0) { area = {0, 0, 1, 1}; pic = area; }
                float px = (st.pos.x + 1.0f) * 0.5f * area.w;
                float py = (st.pos.y + 1.0f) * 0.5f * area.h;
                float gx = (px - pic.x) / pic.w, gy = (py - pic.y) / pic.h;
                if (gx < 0) gx = 0; else if (gx > 1) gx = 1;
                if (gy < 0) gy = 0; else if (gy > 1) gy = 1;
                mm_move(chan, (int)(gx * MM_RANGE), (int)(gy * MM_RANGE));
                s_mm_valid[chan] = true;
            } else if (s_mm_valid[chan]) {
                mm_move(chan, 0, 0); // pointing away from the TV: off screen
                s_mm_valid[chan] = false;
            }
        }

        // aim: first remote pointing at the screen drives the cursor
        if (mouse && !s_mm_active && !moved && st.posValid > 0) {
            float fx = (st.pos.x + 1.0f) * 0.5f, fy = (st.pos.y + 1.0f) * 0.5f;
            if (fx < 0) fx = 0; else if (fx > 1) fx = 1;
            if (fy < 0) fy = 0; else if (fy > 1) fy = 1;
            int x = (int)(fx * (w - 1)), y = (int)(fy * (h - 1));
            if (x != s_last_x || y != s_last_y) push_motion(window, x, y);
            moved = true;
        }

        // buttons, from the held state so samples SDL reads first are not lost
        uint32_t hold = st.hold, prev = s_hold[chan];
        if (mouse && s_mm_active) {
            if ((hold ^ prev) & WPAD_BUTTON_B)
                mm_push(MANYMOUSE_EVENT_BUTTON, chan, 0, (hold & WPAD_BUTTON_B) ? 1 : 0);
            if ((hold ^ prev) & WPAD_BUTTON_A)
                mm_push(MANYMOUSE_EVENT_BUTTON, chan, 2, (hold & WPAD_BUTTON_A) ? 1 : 0);
        }
        if (mouse && !s_mm_active && ((hold ^ prev) & WPAD_BUTTON_B))
            push_button(window, SDL_BUTTON_LEFT, hold & WPAD_BUTTON_B);
        if (mouse && !s_mm_active && ((hold ^ prev) & WPAD_BUTTON_A))
            push_button(window, SDL_BUTTON_RIGHT, hold & WPAD_BUTTON_A);
        // + = Start, - = Coin (KEY_START1 / KEY_COIN1); the second remote
        // gives player 2's (KEY_START2 / KEY_COIN2)
        bool p2 = (chan == 1);
        if ((hold ^ prev) & WPAD_BUTTON_PLUS)
            push_key(window, p2 ? SDLK_2 : SDLK_1, hold & WPAD_BUTTON_PLUS);
        if ((hold ^ prev) & WPAD_BUTTON_MINUS)
            push_key(window, p2 ? SDLK_6 : SDLK_5, hold & WPAD_BUTTON_MINUS);
        s_hold[chan] = hold;
    }
}
