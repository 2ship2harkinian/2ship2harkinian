#ifndef MOUSE_CAMERA_H
#define MOUSE_CAMERA_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Mouse movement of the current game frame, already scaled to binary angle units.
// x > 0 is mouse right, y > 0 is mouse up. Returns false if the mouse did not move.
bool MouseCamera_GetDelta(float* x, float* y);

#ifdef __cplusplus
}
#endif

#endif
