#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/Enhancements/FrameInterpolation/FrameInterpolation.h"
#include "2s2h/ShipInit.hpp"

extern "C" {
#include "z64.h"
#include "functions.h"
#include "variables.h"

#include "assets/objects/object_stk/object_stk.h"
}

#define UI_CVAR_NAME "gCheats.UnrestrictedItems"
#define UI_CVAR CVarGetInteger(UI_CVAR_NAME, false)
#define CVAR_NAME "gEnhancements.Songs.FierceDeityOcarina"
#define CVAR CVarGetInteger(CVAR_NAME, 0)

void RegisterOcarinaAsFierceDeity() {
    // Granular access to ocarina for Fierce Deity.
    COND_VB_SHOULD(VB_ITEM_BE_RESTRICTED, CVAR, {
        ItemId* itemId = va_arg(args, ItemId*);
        if (GET_PLAYER_FORM == PLAYER_FORM_FIERCE_DEITY && *itemId == ITEM_OCARINA_OF_TIME) {
            *should = false;
        }
    });

    // Fierce Deity also gets a Link statue that is separate from Link's. Just prevent elegy from doing anything for
    // Fierce Deity.
    COND_VB_SHOULD(VB_PROCESS_ELEGY, CVAR, {
        if (GET_PLAYER_FORM == PLAYER_FORM_FIERCE_DEITY) {
            *should = false;
        }
    });

    // As unrestricted items also lets Fierce Deity play ocarina, hook when it's active too
    COND_ID_HOOK(OnPlayerPostLimbDraw, PLAYER_LIMB_RIGHT_HAND, CVAR || UI_CVAR, [](Player* player, s32 limbIndex) {
        if (player->transformation != PLAYER_FORM_FIERCE_DEITY ||
            player->rightHandType != PLAYER_MODELTYPE_RH_INSTRUMENT) {
            return;
        }

        OPEN_DISPS(gPlayState->state.gfxCtx);

        Matrix_Push();
        // Manually finetuned magic numbers
        Matrix_Translate(-13.72f, 164.84f, -46.70, MTXMODE_APPLY);
        Matrix_RotateXS(DEG_TO_BINANG(168.13f), MTXMODE_APPLY);
        Matrix_RotateYS(DEG_TO_BINANG(-90.98f), MTXMODE_APPLY);
        Matrix_RotateZS(DEG_TO_BINANG(-13.84f), MTXMODE_APPLY);
        f32 scale = 0.9f;
        Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
        MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
        gSPGrayscale(POLY_OPA_DISP++, true);
        gDPSetGrayscaleColor(POLY_OPA_DISP++, 210, 255, 255, 255);
        gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gSkullKidOcarinaOfTimeDL);
        gSPGrayscale(POLY_OPA_DISP++, false);
        Matrix_Pop();

        CLOSE_DISPS(gPlayState->state.gfxCtx);
    });
}

static RegisterShipInitFunc initFunc(RegisterOcarinaAsFierceDeity, { CVAR_NAME, UI_CVAR_NAME });