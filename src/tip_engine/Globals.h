#pragma once

#include <memory>
#include <stdint.h>
#include <rex/input/input_system.h>
#include <rex/ui/virtual_key.h>
#include "tip_engine/CustomRenderer/Window.h"
#include "tip_engine/CustomRenderer/engine/World/Camera.h"
#include "tip_engine/Input/TipMouseListener.h"
#include "tip_engine/Input/TipRawMouse.h"

class World;

// Spawn request queued from UI thread, processed on PPC thread by gardenMainGetGardenScene hook
struct SpawnRequest {
    bool pending = false;
    uint32_t tagID = 0;
    float scale = 1.0f;
    bool spawnWild = false;
    int wildcard = 0;   // 0=none, 1-3=wildcard body traits
};

#ifndef _GLOBALS_CPP

float to_byteswapped_float(float f);
double to_byteswapped_double(double d);

//extern rex::input::IRawInput* g_raw_input;

extern std::unique_ptr<VinceWindow> windowPtr;
extern World* g_world;
extern std::unique_ptr<class Camera> g_camera;

// Main rexglue window handle for overlay tracking
extern void* g_mainWindowHandle;

extern bool g_IsPlacingBuilding;

// Raw mouse delta + wheel source for camera/zoom hooks; see TipMouseListener.h
extern std::unique_ptr<TipMouseListener> g_mouse_listener;

// Win32 raw input handler. Preferred path on Windows because it bypasses
// MnK's cursor centering entirely; see TipRawMouse.h. Null on non-Win32 or
// when raw input setup fails (CursorHooks falls back to g_mouse_listener).
extern std::unique_ptr<TipRawMouse> g_raw_mouse;

// ReXGlue input system. Used to hand mouse ownership to host overlays without
// fighting the MnK driver's capture loop.
extern rex::input::InputSystem* g_input_system;

// When true, game input (gamepad/keyboard to the guest) should be blocked.
// Set while host UI owns input, such as TiPTools or Alt-unlocked cursor mode.
extern bool g_LockGameInput;
extern bool g_RetipInputUiMode;
extern bool g_InRomanceMinigame;

extern SpawnRequest g_SpawnRequest;
extern uint32_t g_LastSpawnedEntity;

// Guest address (uint32_t) of the player position float[3]. Set elsewhere when
// the player's position becomes known; used by the spawn hook to spawn wild
// pinatas at the player's current location.
extern uint32_t playerPos;

// Guest address (uint32_t) of the player rotation. Set alongside playerPos
// from the cursor camera tick hook; used by the spawn hook.
extern uint32_t playerRot;

extern uint32_t scene;

#endif

bool IsRetipGameInputActive();
void SetRetipInputUiMode(bool ui_mode);
void FlushRetipMouseInput();
void SetRetipRomanceMinigame(bool active);
