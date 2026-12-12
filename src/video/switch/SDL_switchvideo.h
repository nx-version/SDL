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
#ifndef SDL_switchvideo_h_
#define SDL_switchvideo_h_

#include "SDL_internal.h"
#include "../SDL_sysvideo.h"

#include <EGL/egl.h>
#include <EGL/eglext.h>

// Per-device state: a single EGL context bound to the Switch default NWindow.
struct SDL_VideoData
{
    bool egl_initialized;
    EGLDisplay display;
    EGLContext context;
    EGLSurface surface;
    EGLConfig config;
    int swap_interval;
};

struct SDL_WindowData
{
    bool uses_gl;
};

#endif // SDL_switchvideo_h_
