#include <libultraship/bridge/consolevariablebridge.h>
#include <ship/Context.h>
#include <ship/window/Window.h>
#include <ship/window/gui/Gui.h>
#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/ShipInit.hpp"
#include "MouseCamera.h"

#define MOUSE_CVAR "gEnhancements.Camera.Mouse.Enable"

static float sMouseX = 0.0f;
static float sMouseY = 0.0f;

// Drain the accumulated delta once per game frame, so old movement never piles up
static void UpdateMouseDelta() {
    auto window = Ship::Context::GetRawInstance()->GetWindow();
    auto delta = window->GetMouseDelta();

    sMouseX = 0.0f;
    sMouseY = 0.0f;
    if (!window->IsMouseCaptured() || window->GetGui()->GetMenuOrMenubarVisible()) {
        return;
    }

    sMouseX = delta.x * 20.0f * CVarGetFloat("gEnhancements.Camera.Mouse.SensitivityX", 1.0f);
    sMouseY = -delta.y * 20.0f * CVarGetFloat("gEnhancements.Camera.Mouse.SensitivityY", 1.0f);
}

extern "C" bool MouseCamera_GetDelta(float* x, float* y) {
    bool enabled = CVarGetInteger(MOUSE_CVAR, 0);
    *x = enabled ? sMouseX : 0.0f;
    *y = enabled ? sMouseY : 0.0f;
    return *x != 0.0f || *y != 0.0f;
}

static void RegisterMouseCamera() {
    COND_HOOK(OnGameStateMainStart, CVarGetInteger(MOUSE_CVAR, 0), []() { UpdateMouseDelta(); });
}

static RegisterShipInitFunc initFunc(RegisterMouseCamera, { MOUSE_CVAR });
