#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/ShipInit.hpp"
#include "Rando/Rando.h"

#define CVAR_NAME "gEnhancements.DifficultyOptions.NoRandomDrops"
#define CVAR CVarGetInteger(CVAR_NAME, 0)

void RegisterNoRandomDrops() {
    COND_VB_SHOULD(VB_DROP_COLLECTIBLE, CVAR, {
        // If we are playing rando and have shuffled some drops, just ignore this setting
        if (SHUFFLED_DROPS) {
            return;
        }
        Vec3f unused = va_arg(args, Vec3f);
        u32 params = va_arg(args, u32);
        u32 param10000 = params & 0x10000;
        u32 item = params & 0xFF;

        s16 scene = gPlayState->sceneId;
        s8 room = gPlayState->roomCtx.curRoom.num;

        // Gekko mini-boss in Woodfall Temple and Poe Sisters fight should allow arrow drops
        if (((scene == SCENE_MITURIN && room == 8) || scene == SCENE_TOUGITES) && item == ITEM00_ARROWS_10) {
            return;
        }

        // Gekko mini-boss in Great Bay Temple as well as Gomess and the Flippy room in Inverted Stone Tower Temple
        // should allow both arrows and magic
        if (((scene == SCENE_SEA && room == 5) || (scene == SCENE_INISIE_R && (room == 5 || room == 11))) &&
            (item == ITEM00_ARROWS_10 || item == ITEM00_MAGIC_JAR_SMALL || item == ITEM00_MAGIC_JAR_BIG)) {
            return;
        }

        // Allow spawning of stray fairies as drops in Woodfall Temple and Great Bay Temple.
        if (item == ITEM00_BIG_FAIRY && param10000 == 0) {
            return;
        }

        // Everything else blocked
        *should = false;
    });
}

static RegisterShipInitFunc initFunc(RegisterNoRandomDrops, { CVAR_NAME });
