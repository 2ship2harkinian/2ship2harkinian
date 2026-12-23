#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/GameInteractor/GameInteractor_VanillaBehavior.h"
#include "2s2h/Enhancements/FrameInterpolation/FrameInterpolation.h"
#include "2s2h/ShipInit.hpp"
#include "assets/objects/object_custom_bottles/object_custom_bottles.h"

#include <string>

extern "C" {
#include "z64player.h"
uint8_t ResourceMgr_FileExists(const char* resName);
Gfx* ResourceMgr_LoadGfxByName(const char* path);
bool ResourceMgr_IsAltAssetsEnabled();
}

static bool ResourceMgr_DListExistsForCurrentAltState(const char* basePath) {
    std::string resourcePath = basePath;
    if (resourcePath.starts_with("__OTR__")) {
        resourcePath = resourcePath.substr(7);
    }

    if (ResourceMgr_IsAltAssetsEnabled()) {
        const std::string altPath = "__OTR__alt/" + resourcePath;
        if (ResourceMgr_FileExists(altPath.c_str())) {
            return true;
        }
    }

    return ResourceMgr_FileExists(basePath);
}

static const char* sCustomBottleContents[PLAYER_BOTTLE_MAX] = {
    nullptr,                       // 0: PLAYER_BOTTLE_EMPTY
    gCustomBottleFishDL,           // 1: PLAYER_BOTTLE_FISH
    gCustomBottleSpringWaterDL,    // 2: PLAYER_BOTTLE_SPRING_WATER
    gCustomBottleHotSpringWaterDL, // 3: PLAYER_BOTTLE_HOT_SPRING_WATER
    gCustomBottleZoraEggDL,        // 4: PLAYER_BOTTLE_ZORA_EGG
    gCustomBottleDekuPrincessDL,   // 5: PLAYER_BOTTLE_DEKU_PRINCESS
    gCustomBottleGoldDustDL,       // 6: PLAYER_BOTTLE_GOLD_DUST
    nullptr,                       // 7: PLAYER_BOTTLE_1C
    gCustomBottleSeahorseDL,       // 8: PLAYER_BOTTLE_SEAHORSE
    gCustomBottleMushroomDL,       // 9: PLAYER_BOTTLE_MUSHROOM
    nullptr,                       // 10: PLAYER_BOTTLE_HYLIAN_LOACH
    gCustomBottleBugDL,            // 11: PLAYER_BOTTLE_BUG
    gCustomBottlePoeDL,            // 12: PLAYER_BOTTLE_POE
    gCustomBottleBigPoeDL,         // 13: PLAYER_BOTTLE_BIG_POE
    gCustomBottleRedPotionDL,      // 14: PLAYER_BOTTLE_POTION_RED
    gCustomBottleBluePotionDL,     // 15: PLAYER_BOTTLE_POTION_BLUE
    gCustomBottleGreenPotionDL,    // 16: PLAYER_BOTTLE_POTION_GREEN
    gCustomBottleMilkDL,           // 17: PLAYER_BOTTLE_MILK
    gCustomBottleMilkHalfDL,       // 18: PLAYER_BOTTLE_MILK_HALF
    gCustomBottleChateauDL,        // 19: PLAYER_BOTTLE_CHATEAU
    gCustomBottleFairyDL,          // 20: PLAYER_BOTTLE_FAIRY
};

static void RegisterCustomBottleContents() {

    COND_VB_SHOULD(VB_DRAW_BOTTLE_CONTENTS, true, {
        if (!ResourceMgr_IsAltAssetsEnabled()) {
            return;
        }

        PlayerBottle bottle = static_cast<PlayerBottle>(va_arg(args, int));
        const char* contentDLName = sCustomBottleContents[bottle];

        Gfx* resolvedContent = nullptr;

        if (contentDLName != nullptr) {
            resolvedContent = ResourceMgr_LoadGfxByName(contentDLName);
        }

        if (resolvedContent != nullptr) {
            if (ResourceMgr_DListExistsForCurrentAltState(contentDLName)) {
                *should = false;
                gSPDisplayList(gPlayState->state.gfxCtx->polyXlu.p++, resolvedContent);
            }
        }
    });

    COND_VB_SHOULD(VB_PLAYER_UPDATE_BOTTLE_HELD, true, {
        if (!ResourceMgr_DListExistsForCurrentAltState(gCustomBottleMilkHalfDL)) {
            return;
        }

        Player* player = GET_PLAYER(gPlayState);

        if (player->itemAction == PLAYER_IA_BOTTLE_MILK) {
            *should = false;
            player->itemAction = PLAYER_IA_BOTTLE_MILK_HALF;
        }
    });
}

static RegisterShipInitFunc initFunc(RegisterCustomBottleContents, {});