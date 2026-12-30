#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/GameInteractor/GameInteractor_VanillaBehavior.h"
#include "2s2h/Enhancements/FrameInterpolation/FrameInterpolation.h"
#include "2s2h/ShipInit.hpp"

#include "align_asset_macro.h"
#include <string>

extern "C" {
#include "z64player.h"
uint8_t ResourceMgr_FileExists(const char* resName);
Gfx* ResourceMgr_LoadGfxByName(const char* path);
bool ResourceMgr_IsAltAssetsEnabled();
}

#define dgCustomBottleDL "__OTR__objects/object_custom_equip/gCustomBottleDL"
static const ALIGN_ASSET(2) char gCustomBottleDL[] = dgCustomBottleDL;

#define dgCustomBottleRedPotionDL "__OTR__objects/object_custom_equip/gCustomBottleRedPotionDL"
static const ALIGN_ASSET(2) char gCustomBottleRedPotionDL[] = dgCustomBottleRedPotionDL;

#define dgCustomBottleGreenPotionDL "__OTR__objects/object_custom_equip/gCustomBottleGreenPotionDL"
static const ALIGN_ASSET(2) char gCustomBottleGreenPotionDL[] = dgCustomBottleGreenPotionDL;

#define dgCustomBottleBluePotionDL "__OTR__objects/object_custom_equip/gCustomBottleBluePotionDL"
static const ALIGN_ASSET(2) char gCustomBottleBluePotionDL[] = dgCustomBottleBluePotionDL;

#define dgCustomBottleFairyDL "__OTR__objects/object_custom_equip/gCustomBottleFairyDL"
static const ALIGN_ASSET(2) char gCustomBottleFairyDL[] = dgCustomBottleFairyDL;

#define dgCustomBottleFishDL "__OTR__objects/object_custom_equip/gCustomBottleFishDL"
static const ALIGN_ASSET(2) char gCustomBottleFishDL[] = dgCustomBottleFishDL;

#define dgCustomBottleMilkDL "__OTR__objects/object_custom_equip/gCustomBottleMilkDL"
static const ALIGN_ASSET(2) char gCustomBottleMilkDL[] = dgCustomBottleMilkDL;

#define dgCustomBottleMilkHalfDL "__OTR__objects/object_custom_equip/gCustomBottleMilkHalfDL"
static const ALIGN_ASSET(2) char gCustomBottleMilkHalfDL[] = dgCustomBottleMilkHalfDL;

#define dgCustomBottleBugDL "__OTR__objects/object_custom_equip/gCustomBottleBugDL"
static const ALIGN_ASSET(2) char gCustomBottleBugDL[] = dgCustomBottleBugDL;

#define dgCustomBottleSpringWaterDL "__OTR__objects/object_custom_equip/gCustomBottleSpringWaterDL"
static const ALIGN_ASSET(2) char gCustomBottleSpringWaterDL[] = dgCustomBottleSpringWaterDL;

#define dgCustomBottleHotSpringWaterDL "__OTR__objects/object_custom_equip/gCustomBottleHotSpringWaterDL"
static const ALIGN_ASSET(2) char gCustomBottleHotSpringWaterDL[] = dgCustomBottleHotSpringWaterDL;

#define dgCustomBottleZoraEggDL "__OTR__objects/object_custom_equip/gCustomBottleZoraEggDL"
static const ALIGN_ASSET(2) char gCustomBottleZoraEggDL[] = dgCustomBottleZoraEggDL;

#define dgCustomBottleDekuPrincessDL "__OTR__objects/object_custom_equip/gCustomBottleDekuPrincessDL"
static const ALIGN_ASSET(2) char gCustomBottleDekuPrincessDL[] = dgCustomBottleDekuPrincessDL;

#define dgCustomBottleGoldDustDL "__OTR__objects/object_custom_equip/gCustomBottleGoldDustDL"
static const ALIGN_ASSET(2) char gCustomBottleGoldDustDL[] = dgCustomBottleGoldDustDL;

#define dgCustomBottleSeahorseDL "__OTR__objects/object_custom_equip/gCustomBottleSeahorseDL"
static const ALIGN_ASSET(2) char gCustomBottleSeahorseDL[] = dgCustomBottleSeahorseDL;

#define dgCustomBottleMushroomDL "__OTR__objects/object_custom_equip/gCustomBottleMushroomDL"
static const ALIGN_ASSET(2) char gCustomBottleMushroomDL[] = dgCustomBottleMushroomDL;

#define dgCustomBottleChateauDL "__OTR__objects/object_custom_equip/gCustomBottleChateauDL"
static const ALIGN_ASSET(2) char gCustomBottleChateauDL[] = dgCustomBottleChateauDL;

#define dgCustomBottleBigPoeDL "__OTR__objects/object_custom_equip/gCustomBottleBigPoeDL"
static const ALIGN_ASSET(2) char gCustomBottleBigPoeDL[] = dgCustomBottleBigPoeDL;

#define dgCustomBottlePoeDL "__OTR__objects/object_custom_equip/gCustomBottlePoeDL"
static const ALIGN_ASSET(2) char gCustomBottlePoeDL[] = dgCustomBottlePoeDL;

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

    COND_VB_SHOULD(VB_DRAW_BOTTLE_GLASS, ResourceMgr_IsAltAssetsEnabled(), {
        if (ResourceMgr_DListExistsForCurrentAltState(gCustomBottleDL)) {
            *should = false;
            gSPDisplayList(gPlayState->state.gfxCtx->polyXlu.p++, ResourceMgr_LoadGfxByName(gCustomBottleDL));
        }
    });

    COND_VB_SHOULD(VB_DRAW_BOTTLE_CONTENTS, ResourceMgr_IsAltAssetsEnabled(), {
        PlayerBottle bottle = static_cast<PlayerBottle>(va_arg(args, int));
        const char* contentDLName = sCustomBottleContents[bottle];

        if (contentDLName != nullptr && ResourceMgr_DListExistsForCurrentAltState(contentDLName)) {
            *should = false;
            gSPDisplayList(gPlayState->state.gfxCtx->polyXlu.p++, ResourceMgr_LoadGfxByName(contentDLName));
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