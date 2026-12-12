/*
  Simple DirectMedia Layer
  Copyright (C) 1997-2026 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.
*/
#include "SDL_internal.h"

#ifdef SDL_JOYSTICK_SWITCH

// libnx (Nintendo Switch) joystick driver, using the HID pad API.

#include <switch.h>

#include "../SDL_sysjoystick.h"

// Button index -> libnx HidNpadButton flag. The index order defines the
// gamepad mapping below.
static const u64 button_map[] = {
    HidNpadButton_A,      // 0
    HidNpadButton_B,      // 1
    HidNpadButton_X,      // 2
    HidNpadButton_Y,      // 3
    HidNpadButton_L,      // 4
    HidNpadButton_R,      // 5
    HidNpadButton_ZL,     // 6
    HidNpadButton_ZR,     // 7
    HidNpadButton_Minus,  // 8
    HidNpadButton_Plus,   // 9
    HidNpadButton_StickL, // 10
    HidNpadButton_StickR, // 11
    HidNpadButton_Up,     // 12
    HidNpadButton_Down,   // 13
    HidNpadButton_Left,   // 14
    HidNpadButton_Right,  // 15
};
#define NB_BUTTONS ((int)SDL_arraysize(button_map))

static PadState g_pad;

static bool SWITCH_JoystickInit(void)
{
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&g_pad);
    SDL_PrivateJoystickAdded(1);
    return true;
}

static int SWITCH_JoystickGetCount(void)
{
    return 1;
}

static void SWITCH_JoystickDetect(void)
{
}

static bool SWITCH_JoystickIsDevicePresent(Uint16 vendor_id, Uint16 product_id, Uint16 version, const char *name)
{
    return false;
}

static const char *SWITCH_JoystickGetDeviceName(int device_index)
{
    return "Nintendo Switch Controller";
}

static const char *SWITCH_JoystickGetDevicePath(int device_index)
{
    return NULL;
}

static int SWITCH_JoystickGetDeviceSteamVirtualGamepadSlot(int device_index)
{
    return -1;
}

static int SWITCH_JoystickGetDevicePlayerIndex(int device_index)
{
    return -1;
}

static void SWITCH_JoystickSetDevicePlayerIndex(int device_index, int player_index)
{
}

static SDL_GUID SWITCH_JoystickGetDeviceGUID(int device_index)
{
    return SDL_CreateJoystickGUIDForName("Nintendo Switch Controller");
}

static SDL_JoystickID SWITCH_JoystickGetDeviceInstanceID(int device_index)
{
    return device_index + 1;
}

static bool SWITCH_JoystickOpen(SDL_Joystick *joystick, int device_index)
{
    joystick->nbuttons = NB_BUTTONS;
    joystick->naxes = 4; // left stick X/Y, right stick X/Y
    joystick->nhats = 0;
    return true;
}

static bool SWITCH_JoystickRumble(SDL_Joystick *joystick, Uint16 low_frequency_rumble, Uint16 high_frequency_rumble)
{
    return SDL_Unsupported();
}

static bool SWITCH_JoystickRumbleTriggers(SDL_Joystick *joystick, Uint16 left_rumble, Uint16 right_rumble)
{
    return SDL_Unsupported();
}

static bool SWITCH_JoystickSetLED(SDL_Joystick *joystick, Uint8 red, Uint8 green, Uint8 blue)
{
    return SDL_Unsupported();
}

static bool SWITCH_JoystickSendEffect(SDL_Joystick *joystick, const void *data, int size)
{
    return SDL_Unsupported();
}

static bool SWITCH_JoystickSetSensorsEnabled(SDL_Joystick *joystick, bool enabled)
{
    return SDL_Unsupported();
}

static Sint16 clamp_axis(int v)
{
    if (v > SDL_JOYSTICK_AXIS_MAX) {
        v = SDL_JOYSTICK_AXIS_MAX;
    } else if (v < SDL_JOYSTICK_AXIS_MIN) {
        v = SDL_JOYSTICK_AXIS_MIN;
    }
    return (Sint16)v;
}

static void SWITCH_JoystickUpdate(SDL_Joystick *joystick)
{
    static u64 previous = 0;
    Uint64 timestamp = SDL_GetTicksNS();

    padUpdate(&g_pad);

    u64 held = padGetButtons(&g_pad);
    u64 changed = held ^ previous;
    if (changed) {
        for (int i = 0; i < NB_BUTTONS; i++) {
            if (changed & button_map[i]) {
                SDL_SendJoystickButton(timestamp, joystick, (Uint8)i,
                                       (held & button_map[i]) ? true : false);
            }
        }
    }
    previous = held;

    // Sticks: libnx reports roughly +/-32767, Y up-positive. SDL wants Y
    // down-positive, so negate.
    HidAnalogStickState l = padGetStickPos(&g_pad, 0);
    HidAnalogStickState r = padGetStickPos(&g_pad, 1);
    SDL_SendJoystickAxis(timestamp, joystick, 0, clamp_axis(l.x));
    SDL_SendJoystickAxis(timestamp, joystick, 1, clamp_axis(-l.y));
    SDL_SendJoystickAxis(timestamp, joystick, 2, clamp_axis(r.x));
    SDL_SendJoystickAxis(timestamp, joystick, 3, clamp_axis(-r.y));
}

static void SWITCH_JoystickClose(SDL_Joystick *joystick)
{
}

static void SWITCH_JoystickQuit(void)
{
}

static bool SWITCH_JoystickGetGamepadMapping(int device_index, SDL_GamepadMapping *out)
{
    out->a = (SDL_InputMapping){ EMappingKind_Button, 0 };
    out->b = (SDL_InputMapping){ EMappingKind_Button, 1 };
    out->x = (SDL_InputMapping){ EMappingKind_Button, 2 };
    out->y = (SDL_InputMapping){ EMappingKind_Button, 3 };
    out->leftshoulder = (SDL_InputMapping){ EMappingKind_Button, 4 };
    out->rightshoulder = (SDL_InputMapping){ EMappingKind_Button, 5 };
    out->lefttrigger = (SDL_InputMapping){ EMappingKind_Button, 6 };
    out->righttrigger = (SDL_InputMapping){ EMappingKind_Button, 7 };
    out->back = (SDL_InputMapping){ EMappingKind_Button, 8 };
    out->start = (SDL_InputMapping){ EMappingKind_Button, 9 };
    out->leftstick = (SDL_InputMapping){ EMappingKind_Button, 10 };
    out->rightstick = (SDL_InputMapping){ EMappingKind_Button, 11 };
    out->dpup = (SDL_InputMapping){ EMappingKind_Button, 12 };
    out->dpdown = (SDL_InputMapping){ EMappingKind_Button, 13 };
    out->dpleft = (SDL_InputMapping){ EMappingKind_Button, 14 };
    out->dpright = (SDL_InputMapping){ EMappingKind_Button, 15 };
    out->leftx = (SDL_InputMapping){ EMappingKind_Axis, 0 };
    out->lefty = (SDL_InputMapping){ EMappingKind_Axis, 1 };
    out->rightx = (SDL_InputMapping){ EMappingKind_Axis, 2 };
    out->righty = (SDL_InputMapping){ EMappingKind_Axis, 3 };
    return true;
}

SDL_JoystickDriver SDL_SWITCH_JoystickDriver = {
    SWITCH_JoystickInit,
    SWITCH_JoystickGetCount,
    SWITCH_JoystickDetect,
    SWITCH_JoystickIsDevicePresent,
    SWITCH_JoystickGetDeviceName,
    SWITCH_JoystickGetDevicePath,
    SWITCH_JoystickGetDeviceSteamVirtualGamepadSlot,
    SWITCH_JoystickGetDevicePlayerIndex,
    SWITCH_JoystickSetDevicePlayerIndex,
    SWITCH_JoystickGetDeviceGUID,
    SWITCH_JoystickGetDeviceInstanceID,
    SWITCH_JoystickOpen,
    SWITCH_JoystickRumble,
    SWITCH_JoystickRumbleTriggers,
    SWITCH_JoystickSetLED,
    SWITCH_JoystickSendEffect,
    SWITCH_JoystickSetSensorsEnabled,
    SWITCH_JoystickUpdate,
    SWITCH_JoystickClose,
    SWITCH_JoystickQuit,
    SWITCH_JoystickGetGamepadMapping
};

#endif // SDL_JOYSTICK_SWITCH
