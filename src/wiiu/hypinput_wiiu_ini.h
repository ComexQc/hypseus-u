// Default controls for the Wii U, written to SD:/hypseus/hypinput-wiiu.ini
// on first launch (edit that file to change them).
// Joystick 0 is the GamePad; SDL Wii U button numbers (1-based here):
//   A=1 B=2 X=3 Y=4 L=7 R=8 ZL=9 ZR=10 +=11 -=12 Left=13 Up=14 Right=15 Down=16
// The Wii Remote is handled in wiiu_wiimote.cpp: pointer = mouse,
// B = shoot, A = right click, + = Start (SDLK_1), - = Coin (SDLK_5).
static const char WIIU_DEFAULT_INI[] =
"# Hypseus U - Wii U controls\n"
"# Key1/Key2 = keyboard, Button = GamePad button (001 = A ... see list),\n"
"# Axis = GamePad stick (-001 left, +001 right, -002 up, +002 down)\n"
"# GamePad buttons: A=001 B=002 X=003 Y=004 L=007 R=008 ZL=009 ZR=010\n"
"#                  +=011 -=012 Left=013 Up=014 Right=015 Down=016\n"
"#                Key1            Key2      Button    (Axis)\n"
"[KEYBOARD]\n"
"KEY_UP         = SDLK_UP         0         014       -002\n"
"KEY_DOWN       = SDLK_DOWN       0         016       +002\n"
"KEY_LEFT       = SDLK_LEFT       0         013       -001\n"
"KEY_RIGHT      = SDLK_RIGHT      0         015       +001\n"
"KEY_COIN1      = SDLK_5          0         012\n"
"KEY_COIN2      = SDLK_6          0         0\n"
"KEY_START1     = SDLK_1          0         011\n"
"KEY_START2     = SDLK_2          0         0\n"
"KEY_BUTTON1    = SDLK_LCTRL      0         001\n"
"KEY_BUTTON2    = SDLK_LALT       0         002\n"
"KEY_BUTTON3    = SDLK_SPACE      0         003\n"
"KEY_SKILL1     = SDLK_LSHIFT     0         004\n"
"KEY_SKILL2     = SDLK_z          0         007\n"
"KEY_SKILL3     = SDLK_x          0         008\n"
"KEY_SERVICE    = SDLK_9          0         0\n"
"KEY_TEST       = SDLK_F2         SDLK_F4   0\n"
"KEY_RESET      = SDLK_0          0         0\n"
"KEY_SCREENSHOT = SDLK_F12        0         0\n"
"KEY_QUIT       = SDLK_ESCAPE     0         0\n"
"KEY_PAUSE      = SDLK_p          0         010\n"
"KEY_CONSOLE    = SDLK_BACKSLASH  0         0\n"
"KEY_TILT       = SDLK_t          0         0\n"
"END\n"
"\n"
"[MOUSE]\n"
"MOUSE_BUTTON1   = KEY_BUTTON3\n"
"MOUSE_BUTTON2   = KEY_BUTTON1\n"
"MOUSE_BUTTON3   = KEY_BUTTON2\n"
"END\n";
