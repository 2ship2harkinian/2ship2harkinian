#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/ShipInit.hpp"

extern "C" {
#include "variables.h"

#include "overlays/actors/ovl_En_Torch2/z_en_torch2.h"
}

#define CVAR_NAME "gCheats.HookshotElegyStatues"
#define CVAR CVarGetInteger(CVAR_NAME, 0)

void RegisterHookshotElegyStatues() {
    COND_ID_HOOK(OnActorUpdate, ACTOR_EN_TORCH2, CVAR, [](Actor* actor) {
        // Done here instead of on init in the case scenario the cheat is turned on after a statue has already
        // initialized.
        if (!(actor->flags & ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER)) {
            actor->flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
        }
        EnTorch2* enTorch2 = (EnTorch2*)actor;
        CollisionCheck_SetAC(gPlayState, &gPlayState->colChkCtx, &enTorch2->collider.base);
    });
}

static RegisterShipInitFunc initFunc(RegisterHookshotElegyStatues, { CVAR_NAME });