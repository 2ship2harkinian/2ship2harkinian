#include "Rando/Rando.h"
#include "2s2h/Enhancements/FrameInterpolation/FrameInterpolation.h"
#include "2s2h/ShipInit.hpp"
#include "2s2h/Rando/DrawFuncs.h"
#include "2s2h_assets.h"
#include "2s2h/BenGui/CosmeticEditor.h"

extern "C" {
#include "variables.h"
#include "functions.h"
#include "objects/gameplay_keep/gameplay_keep.h"
#include "objects/object_gi_melody/object_gi_melody.h"
#include "objects/object_gi_hearts/object_gi_hearts.h"
#include "objects/object_gi_liquid/object_gi_liquid.h"
#include "objects/object_sek/object_sek.h"
#include "objects/object_st/object_st.h"

#include "assets/overlays/ovl_Arrow_Ice/ovl_Arrow_Ice.h"
#include "assets/objects/object_gi_purse/object_gi_purse.h"

#include "overlays/actors/ovl_En_Elforg/z_en_elforg.h"

Gfx* ResourceMgr_LoadGfxByName(const char* path);
}

s32 StrayFairyOverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx,
                               Gfx** gfx) {
    if (limbIndex == STRAY_FAIRY_LIMB_RIGHT_FACING_HEAD) {
        *dList = NULL;
    }

    return false;
}

void DrawStrayFairy(RandoItemId randoItemId) {
    AnimatedMaterial* texAnim;
    s32 area;

    switch (randoItemId) {
        case RI_WOODFALL_STRAY_FAIRY:
            texAnim = (AnimatedMaterial*)&gStrayFairyWoodfallTexAnim;
            area = STRAY_FAIRY_AREA_WOODFALL;
            break;
        case RI_SNOWHEAD_STRAY_FAIRY:
            texAnim = (AnimatedMaterial*)&gStrayFairySnowheadTexAnim;
            area = STRAY_FAIRY_AREA_SNOWHEAD;
            break;
        case RI_GREAT_BAY_STRAY_FAIRY:
            texAnim = (AnimatedMaterial*)&gStrayFairyGreatBayTexAnim;
            area = STRAY_FAIRY_AREA_GREAT_BAY;
            break;
        case RI_STONE_TOWER_STRAY_FAIRY:
            texAnim = (AnimatedMaterial*)&gStrayFairyStoneTowerTexAnim;
            area = STRAY_FAIRY_AREA_STONE_TOWER;
            break;
        default:
            texAnim = (AnimatedMaterial*)&gStrayFairyClockTownTexAnim;
            area = STRAY_FAIRY_AREA_CLOCK_TOWN;
            break;
    }

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);

    CosmeticEditor_SetStrayFairyMaterial(area);
    AnimatedMat_Draw(gPlayState, texAnim);

    Matrix_ReplaceRotation(&gPlayState->billboardMtxF);
    Matrix_Scale(0.03f, 0.03f, 0.03f, MTXMODE_APPLY);

    // Kind of a hack to draw the stray fairy, the drawback of this is that all stray fairies in the scene will animate
    // together, but worse is that the more there are the faster their animation will play (because of the
    // SkelAnime_Update below). This is still better than the previous solution which hand drew the fairy with DL
    // calls...
    static bool initialized = false;
    static SkelAnime skelAnime;
    static Vec3s jointTable[STRAY_FAIRY_LIMB_MAX];
    static u32 lastUpdate = 0;
    if (!initialized) {
        initialized = true;
        SkelAnime_InitFlex(gPlayState, &skelAnime, (FlexSkeletonHeader*)&gStrayFairySkel,
                           (AnimationHeader*)&gStrayFairyFlyingAnim, jointTable, jointTable, STRAY_FAIRY_LIMB_MAX);
    }
    if (gPlayState != NULL && lastUpdate != gPlayState->state.frames) {
        lastUpdate = gPlayState->state.frames;
        SkelAnime_Update(&skelAnime);
    }
    POLY_XLU_DISP = SkelAnime_DrawFlex(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                                       StrayFairyOverrideLimbDraw, NULL, NULL, POLY_XLU_DISP);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawSong(RandoItemId randoItemId) {
    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);

    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);

    switch (randoItemId) {
        case RI_SONG_SUN:
            gDPSetEnvColor(POLY_XLU_DISP++, 237, 231, 62, 255);
            break;
        case RI_SONG_DOUBLE_TIME:
        case RI_SONG_INVERTED_TIME:
        case RI_SONG_TIME:
            gDPSetEnvColor(POLY_XLU_DISP++, 98, 177, 211, 255);
            break;
        case RI_SONG_HEALING:
            gDPSetEnvColor(POLY_XLU_DISP++, 255, 150, 230, 255);
            break;
        case RI_SONG_STORMS:
            gDPSetEnvColor(POLY_XLU_DISP++, 146, 146, 146, 255);
            break;
        case RI_SONG_SARIA:
        case RI_SONG_SONATA:
            gDPSetEnvColor(POLY_XLU_DISP++, 98, 255, 98, 255);
            break;
        case RI_SONG_SOARING:
            gDPSetEnvColor(POLY_XLU_DISP++, 200, 160, 255, 255);
            break;
        case RI_SONG_ELEGY:
            gDPSetEnvColor(POLY_XLU_DISP++, 255, 98, 0, 255);
            break;
        case RI_SONG_LULLABY_INTRO:
            gDPSetEnvColor(POLY_XLU_DISP++, 255, 100, 100, 255);
            break;
        case RI_SONG_LULLABY:
            gDPSetEnvColor(POLY_XLU_DISP++, 255, 20, 20, 255);
            break;
        case RI_SONG_OATH:
            gDPSetEnvColor(POLY_XLU_DISP++, 98, 0, 98, 255);
            break;
        case RI_SONG_EPONA:
            gDPSetEnvColor(POLY_XLU_DISP++, 146, 87, 49, 255);
            break;
        case RI_SONG_NOVA:
            gDPSetEnvColor(POLY_XLU_DISP++, 20, 20, 255, 255);
            break;
        default:
            break;
    }

    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)&gGiSongNoteDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawDoubleDefense() {
    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);

    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    gDPSetGrayscaleColor(POLY_XLU_DISP++, 255, 255, 255, 255);
    gSPGrayscale(POLY_XLU_DISP++, true);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)&gGiHeartBorderDL);
    gDPSetGrayscaleColor(POLY_XLU_DISP++, 255, 0, 0, 100);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)&gGiHeartContainerDL);
    gSPGrayscale(POLY_XLU_DISP++, false);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawMilkRefill() {
    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);

    gSPSegment(POLY_OPA_DISP++, 0x08,
               (uintptr_t)Gfx_TwoTexScrollEx(gPlayState->state.gfxCtx, G_TX_RENDERTILE, -gPlayState->state.frames,
                                             gPlayState->state.frames, 32, 32, 1, -gPlayState->state.frames,
                                             gPlayState->state.frames, 32, 32, -1, 1, -1, 1));
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    // Container Color
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, 255);
    gDPSetEnvColor(POLY_OPA_DISP++, 200, 200, 200, 255);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gGiPotionContainerPotDL);
    // Liquid Color
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, 255);
    gDPSetEnvColor(POLY_OPA_DISP++, 200, 200, 200, 255);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gGiPotionContainerLiquidDL);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);

    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    // Pattern Color
    // Milk
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 0, 13, 33, 255, 255);
    gDPSetEnvColor(POLY_XLU_DISP++, 100, 100, 255, 255);
    gDPLoadTextureBlock(POLY_XLU_DISP++, gGiPotionContainerBluePatternTex, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 32, 0,
                        G_TX_MIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_CLAMP, 4, 5, G_TX_NOLOD, G_TX_NOLOD);
    // Chateau
    // gDPSetPrimColor(POLY_XLU_DISP++, 0, 0, 250, 225, 78, 255);
    // gDPSetEnvColor(POLY_XLU_DISP++, 184, 42, 119, 255);
    // gDPLoadTextureBlock(POLY_XLU_DISP++, gGiPotionContainerRedPatternTex, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 32, 0,
    // G_TX_MIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_CLAMP, 4, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gGiPotionContainerPatternDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawOwlStatue() {
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3000, 0, MTXMODE_APPLY);
    Gfx_DrawDListOpa(gPlayState, (Gfx*)gOwlStatueOpenedDL);
}

Color_RGBA8 DefaultKeyColors[10] = {
    { 255, 170, 246, 255 }, // Woodfall Primitive
    { 116, 226, 61, 255 },  // Snowhead Primitive
    { 143, 103, 226, 255 }, // Great Bay Primitive
    { 226, 221, 0, 255 },   // Stone Tower Primitive

    { 143, 45, 129, 255 }, // Woodfall Accent
    { 0, 98, 56, 255 },    // Snowhead Accent
    { 52, 0, 61, 255 },    // Great Bay Accent
    { 119, 65, 0, 255 },   // Stone Tower Accent

    { 255, 244, 204, 255 }, // Boss Key Primitive
    { 143, 107, 0, 255 }    // Boss Key Accent
};

Gfx* emblemDLs[4] = { (Gfx*)gGiWoodfallKeyEmblemDL, (Gfx*)gGiSnowheadKeyEmblemDL, (Gfx*)gGiGreatBayKeyEmblemDL,
                      (Gfx*)gGiStoneTowerKeyEmblemDL };

void DrawSmallKey(RandoItemId randoItemId) {
    int slot;
    switch (randoItemId) {
        case RI_WOODFALL_SMALL_KEY:
            slot = 0;
            break;
        case RI_SNOWHEAD_SMALL_KEY:
            slot = 1;
            break;
        case RI_GREAT_BAY_SMALL_KEY:
            slot = 2;
            break;
        case RI_STONE_TOWER_SMALL_KEY:
            slot = 3;
            break;
        default:
            return;
    }

    const char* cosmeticId = CosmeticEditor_GetDungeonCosmeticId(slot);
    Color_RGBA8 prim = DefaultKeyColors[slot];
    Color_RGBA8 env = DefaultKeyColors[slot + 4];

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);

    gDPSetPrimColorOverride(POLY_OPA_DISP++, 0, 0x80, prim.r, prim.g, prim.b, 255, cosmeticId);
    gDPSetEnvColorOverrideEx(POLY_OPA_DISP++, env.r, env.g, env.b, 255, cosmeticId, COSMETIC_COLOR_MODE_DIVIDE, 2.0f);

    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gGiDungeonSmallKeyDL);
    gSPDisplayList(POLY_OPA_DISP++, emblemDLs[slot]);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawBossKey(RandoItemId randoItemId) {
    int slot;
    switch (randoItemId) {
        case RI_WOODFALL_BOSS_KEY:
            slot = 0;
            break;
        case RI_SNOWHEAD_BOSS_KEY:
            slot = 1;
            break;
        case RI_GREAT_BAY_BOSS_KEY:
            slot = 2;
            break;
        case RI_STONE_TOWER_BOSS_KEY:
            slot = 3;
            break;
        default:
            return;
    }

    const char* cosmeticId = CosmeticEditor_GetDungeonCosmeticId(slot);
    Color_RGBA8 prim = DefaultKeyColors[slot];
    Color_RGBA8 env = DefaultKeyColors[slot + 4];

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);

    // Draw Body
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0x80, DefaultKeyColors[8].r, DefaultKeyColors[8].g, DefaultKeyColors[8].b, 255);
    gDPSetEnvColor(POLY_OPA_DISP++, DefaultKeyColors[9].r, DefaultKeyColors[9].g, DefaultKeyColors[9].b, 255);

    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gGiDungeonBossKeyDL);

    // Draw Emblem
    gDPSetPrimColorOverride(POLY_OPA_DISP++, 0, 0x80, prim.r, prim.g, prim.b, 255, cosmeticId);
    gDPSetEnvColorOverrideEx(POLY_OPA_DISP++, env.r, env.g, env.b, 255, cosmeticId, COSMETIC_COLOR_MODE_DIVIDE, 2.0f);

    gSPDisplayList(POLY_OPA_DISP++, emblemDLs[slot]);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

static Gfx gSkulltulaTokenFlameCopyDL[76];

void DrawSkulltulaToken(RandoItemId randoItemId, Actor* actor) {
    // It is not known why this happens, but the eyes on the skulltula tokens disappear if they are are perfectly
    // parallel with the camera. This most likely a problem in our Fast3D (maybe z-index stuff?).
    // Tilting the token down by 16 units seems to be enough to get it to always render the eyes without being
    // noticeable that it is tilted. This issue was most prevalent for tokens in shops.
    Matrix_RotateXS(16, MTXMODE_APPLY);

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);

    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gSkulltulaTokenDL);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);

    if (randoItemId == RI_GS_TOKEN_OCEAN) {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 0x80, 0, 255, 255, 255);
        gDPSetEnvColor(POLY_XLU_DISP++, 0, 0, 255, 255);
    } else {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 0x80, 0, 255, 170, 255);
        gDPSetEnvColor(POLY_XLU_DISP++, 0, 255, 0, 255);
    }

    gSPSegment(POLY_XLU_DISP++, 0x08,
               (uintptr_t)Gfx_TwoTexScrollEx(gPlayState->state.gfxCtx, G_TX_RENDERTILE, gPlayState->state.frames * 0,
                                             -(gPlayState->state.frames * 5), 32, 32, 1, gPlayState->state.frames * 0,
                                             gPlayState->state.frames * 0, 32, 64, 0, -5, 0, 0));
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gSkulltulaTokenFlameCopyDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawTrapModel() {
    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Matrix_Scale(0.03f, 0.03f, 0.03f, MTXMODE_APPLY);

    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gTrapDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawSkeletonKey() {
    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.8f, 0.8f, 0.8f, MTXMODE_APPLY);

    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gDPSetEnvColor(POLY_OPA_DISP++, 255, 255, 170, 255);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gSkeletonKeyDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawTriforcePiece(RandoItemId randoItemId) {
    Gfx* triforcePieceModels[3] = {
        (Gfx*)gTriforcePiece0DL,
        (Gfx*)gTriforcePiece1DL,
        (Gfx*)gTriforcePiece2DL,
    };

    u16 currentTriforcePieces = gSaveContext.save.shipSaveInfo.rando.foundTriforcePieces;

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);

    Matrix_Scale(0.03f, 0.03f, 0.03f, MTXMODE_APPLY);

    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    if (currentTriforcePieces >= RANDO_SAVE_OPTIONS[RO_TRIFORCE_PIECES_REQUIRED]) {
        gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gTriforcePieceCompletedDL);
    } else {
        if (randoItemId == RI_TRIFORCE_PIECE_PREVIOUS) {
            gSPDisplayList(POLY_XLU_DISP++, (Gfx*)triforcePieceModels[(currentTriforcePieces - 1) % 3]);
        } else {
            gSPDisplayList(POLY_XLU_DISP++, (Gfx*)triforcePieceModels[currentTriforcePieces % 3]);
        }
    }

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawAbilityItem(RandoItemId randoItemId, Actor* actor) {
    Gfx* abilityItemModel[1] = {
        (Gfx*)gGiFlippersDL,
    };

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);

    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)abilityItemModel[randoItemId - RI_ABILITY_SWIM]);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawOcarinaButtonItem(RandoItemId randoItemId, Actor* actor) {
    Gfx* ocarinaButtonModel[5] = {
        (Gfx*)gOcarinaAButtonDL,     (Gfx*)gOcarinaCDownButtonDL, (Gfx*)gOcarinaCRightButtonDL,
        (Gfx*)gOcarinaCLeftButtonDL, (Gfx*)gOcarinaCUpButtonDL,
    };

    OPEN_DISPS(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);

    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)ocarinaButtonModel[randoItemId - RI_OCARINA_BUTTON_A]);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

// clang-format off
std::unordered_map<RandoItemId, std::function<void()>> soulDrawMap = {
    { RI_SOUL_ENEMY_ALIEN,          DrawAlien },
    { RI_SOUL_ENEMY_ARMOS,          DrawArmos },
    { RI_SOUL_ENEMY_BAD_BAT,        DrawBat },
    { RI_SOUL_ENEMY_BEAMOS,         DrawBeamos },
    { RI_SOUL_ENEMY_BUBBLE,         DrawBubble },
    { RI_SOUL_ENEMY_BOE,            DrawBoe },
    { RI_SOUL_ENEMY_CHUCHU,         DrawChuchu },
    { RI_SOUL_ENEMY_CAPTAIN_KEETA,  DrawCaptainKeeta },
    { RI_SOUL_ENEMY_DEATH_ARMOS,    DrawDeathArmos },
    { RI_SOUL_ENEMY_DEEP_PYTHON,    DrawDeepPython },
    { RI_SOUL_ENEMY_DEKU_BABA,      DrawDekuBaba },
    { RI_SOUL_ENEMY_DEXIHAND,       DrawDexihand },
    { RI_SOUL_ENEMY_DINOLFOS,       DrawDinolfos },
    { RI_SOUL_ENEMY_DODONGO,        DrawDodongo },
    { RI_SOUL_ENEMY_DRAGONFLY,      DrawDragonfly },
    { RI_SOUL_ENEMY_EENO,           DrawEeno },
    { RI_SOUL_ENEMY_EYEGORE,        DrawEyegore },
    { RI_SOUL_ENEMY_FREEZARD,       DrawFreezard },
    { RI_SOUL_ENEMY_GARO,           DrawGaro },
    { RI_SOUL_ENEMY_GEKKO,          DrawGekko },
    { RI_SOUL_ENEMY_GIANT_BEE,      DrawGiantBee },
    { RI_SOUL_ENEMY_GOMESS,         DrawGomess },
    { RI_SOUL_ENEMY_GUAY,           DrawGuay },
    { RI_SOUL_ENEMY_HIPLOOP,        DrawHiploop },
    { RI_SOUL_ENEMY_IGOS_DU_IKANA,  DrawIgosDuIkana },
    { RI_SOUL_ENEMY_IRON_KNUCKLE,   DrawIronKnuckle },
    { RI_SOUL_ENEMY_KEESE,          DrawKeese },
    { RI_SOUL_ENEMY_LEEVER,         DrawLeever },
    { RI_SOUL_ENEMY_LIKE_LIKE,      DrawLikeLike },
    { RI_SOUL_ENEMY_MAD_SCRUB,      DrawMadScrub },
    { RI_SOUL_ENEMY_NEJIRON,        DrawNejiron },
    { RI_SOUL_ENEMY_OCTOROK,        DrawOctorok },
    { RI_SOUL_ENEMY_PEAHAT,         DrawPeahat },
    { RI_SOUL_ENEMY_PIRATE,         DrawPirate },
    { RI_SOUL_ENEMY_POE,            DrawPoe },
    { RI_SOUL_ENEMY_REDEAD,         DrawRedead },
    { RI_SOUL_ENEMY_SHELLBLADE,     DrawShellBlade },
    { RI_SOUL_ENEMY_SKULLFISH,      DrawSkullfish },
    { RI_SOUL_ENEMY_SKULLTULA,      DrawSkulltula },
    { RI_SOUL_ENEMY_SNAPPER,        DrawSnapper },
    { RI_SOUL_ENEMY_STALCHILD,      DrawStalchild },
    { RI_SOUL_ENEMY_TAKKURI,        DrawTakkuri },
    { RI_SOUL_ENEMY_TEKTITE,        DrawTektite },
    { RI_SOUL_ENEMY_WALLMASTER,     DrawWallmaster },
    { RI_SOUL_ENEMY_WART,           DrawWart },
    { RI_SOUL_ENEMY_WIZROBE,        DrawWizrobe },
    { RI_SOUL_ENEMY_WOLFOS,         DrawWolfos },
};
// clang-format on

void DrawSoul(RandoItemId randoItemId) {
    auto it = soulDrawMap.find(randoItemId);
    if (it != soulDrawMap.end()) {
        it->second();
    }
}

// clang-format off
std::unordered_map<RandoItemId, std::function<void()>> npcSoulDrawMap = {
    { RI_SOUL_NPC_ANJU,                     DrawAnju },
    { RI_SOUL_NPC_ANJUS_GRANDMA,            DrawAnjusGrandma },
    { RI_SOUL_NPC_BANK_TELLER,              DrawBankTeller },
    { RI_SOUL_NPC_BEAN_SELLER,              DrawBeanSeller },
    { RI_SOUL_NPC_BEAVERS,                  DrawBeavers },
    { RI_SOUL_NPC_BOMB_SHOP_LADY,           DrawBombShopLady },
    { RI_SOUL_NPC_BOMBERS,                  DrawBombers },
    { RI_SOUL_NPC_BUSINESS_SCRUBS,          DrawScrubSalesman },
    { RI_SOUL_NPC_BUTTERFLIES,              DrawButterflies },
    { RI_SOUL_NPC_CARPENTERS,               DrawCarpenter },
    { RI_SOUL_NPC_COWS,                     DrawCow },
    { RI_SOUL_NPC_CREMIA,                   DrawCremia },
    { RI_SOUL_NPC_CUCCOS,                   DrawCucco },
    { RI_SOUL_NPC_CURIOSITY_SHOP_MAN,       DrawCuriosityShopMan },
    { RI_SOUL_NPC_DAMPE,                    DrawDampe },
    { RI_SOUL_NPC_DARMANI,                  DrawDarmani },
    { RI_SOUL_NPC_DEKU_BUTLER,              DrawDekuButler },
    { RI_SOUL_NPC_DEKU_KING,                DrawDekuKing },
    { RI_SOUL_NPC_DEKU_PRINCESS,            DrawDekuPrincess },
    { RI_SOUL_NPC_DOGS,                     DrawDog },
    { RI_SOUL_NPC_EVAN,                     DrawEvan },
    { RI_SOUL_NPC_FISHERMAN,                DrawFisherman },
    { RI_SOUL_NPC_FLAT,                     DrawComposerFlat },
    { RI_SOUL_NPC_FROGS,                    DrawFrog },
    { RI_SOUL_NPC_GABORA_AND_ZUBORA,        DrawGaboraAndZubora },
    { RI_SOUL_NPC_GORMAN_BROS,              DrawGormanBros },
    { RI_SOUL_NPC_GORMAN,                   DrawGorman },
    { RI_SOUL_NPC_GORON_ELDER,              DrawGoronElder },
    { RI_SOUL_NPC_GORON_ELDERS_SON,         DrawGoronEldersSon },
    { RI_SOUL_NPC_GORONS,                   DrawGoron },
    { RI_SOUL_NPC_GROG,                     DrawGrog },
    { RI_SOUL_NPC_GURU_GURU,                DrawGuruGuru },
    { RI_SOUL_NPC_HONEY_AND_DARLING,        DrawHoneyAndDarling },
    { RI_SOUL_NPC_KAEPORA_GAEBORA,          DrawKaeporaGaebora },
    { RI_SOUL_NPC_KAFEI,                    DrawKafei },
    { RI_SOUL_NPC_KAMARO,                   DrawKamaro },
    { RI_SOUL_NPC_KEATON,                   DrawKeaton },
    { RI_SOUL_NPC_KOTAKE,                   DrawKotake },
    { RI_SOUL_NPC_KOUME,                    DrawKoume },
    { RI_SOUL_NPC_LOTTERY_SHOP_PERSON,      DrawLotteryShopPerson },
    { RI_SOUL_NPC_LULU,                     DrawLulu },
    { RI_SOUL_NPC_MADAME_AROMA,             DrawMadameAroma },
    { RI_SOUL_NPC_MAMAMU_YAN,               DrawMamamuYan },
    { RI_SOUL_NPC_MARINE_RESEARCHER,        DrawMarineResearcher },
    { RI_SOUL_NPC_MAYOR_DOTOUR,             DrawMayorDotour },
    { RI_SOUL_NPC_MIKAU,                    DrawMikau },
    { RI_SOUL_NPC_MONKEYS,                  DrawMonkey },
    { RI_SOUL_NPC_MR_BARTEN,                DrawMrBarten },
    { RI_SOUL_NPC_PAMELA_AND_FATHER,        DrawPamelaAndFather },
    { RI_SOUL_NPC_PIERRE,                   DrawPierre },
    { RI_SOUL_NPC_PLAYGROUND_SCRUBS,        DrawPlaygroundScrub },
    { RI_SOUL_NPC_POSTMAN,                  DrawPostman },
    { RI_SOUL_NPC_PROFESSOR_SHIKASHI,       DrawProfessorShikashi },
    { RI_SOUL_NPC_ROMANI,                   DrawRomani },
    { RI_SOUL_NPC_ROSA_SISTERS,             DrawRosaSisters },
    { RI_SOUL_NPC_SAKON,                    DrawSakon },
    { RI_SOUL_NPC_SHARP,                    DrawComposerSharp },
    { RI_SOUL_NPC_SHIRO,                    DrawShiro },
    { RI_SOUL_NPC_SHOOTING_GALLERY_SWAMP,   DrawShootingGallerySwamp },
    { RI_SOUL_NPC_SHOOTING_GALLERY_TOWN,    DrawShootingGalleryTown },
    { RI_SOUL_NPC_SHOPKEEPER_BOMB,          DrawShopkeeperBomb },
    { RI_SOUL_NPC_SHOPKEEPER_GORON,         DrawShopkeeperGoron },
    { RI_SOUL_NPC_SHOPKEEPER_PARTTIMER,     DrawShopkeeperPartTimer },
    { RI_SOUL_NPC_SHOPKEEPER_ZORA,          DrawShopkeeperZora },
    { RI_SOUL_NPC_SOLDIERS,                 DrawSoldier },
    { RI_SOUL_NPC_SPIDER_HOUSE_OCEAN_MAN,   DrawSpiderHouseOceanMan },
    { RI_SOUL_NPC_SPIDER_HOUSE_SWAMP_MAN,   DrawSpiderHouseSwampMan },
    { RI_SOUL_NPC_SPIRIT_HOUSE_OWNER,       DrawSpiritHouseOwner },
    { RI_SOUL_NPC_SWORDSMAN,                DrawSwordsman },
    { RI_SOUL_NPC_TALKING_GIBDOS,           DrawTalkingGibdo },
    { RI_SOUL_NPC_TINGLE,                   DrawTingle },
    { RI_SOUL_NPC_TOILET_HAND,              DrawToiletHand },
    { RI_SOUL_NPC_TOTO,                     DrawToto },
    { RI_SOUL_NPC_TOURIST_GUIDE,            DrawTouristGuide },
    { RI_SOUL_NPC_TOWNSPEOPLE,              DrawTownspeople },
    { RI_SOUL_NPC_TREASURE_CHEST_SHOP_GIRL, DrawTreasureChestShopGirl },
    { RI_SOUL_NPC_ZORAS,                    DrawZora },
};
// clang-format on

void DrawNpcSoul(RandoItemId randoItemId) {
    auto it = npcSoulDrawMap.find(randoItemId);
    if (it != npcSoulDrawMap.end()) {
        it->second();
    }
}

void DrawSparkles(RandoItemId randoItemId, Actor* actor) {
    if (actor == NULL) {
        return;
    }

    if (gGameState->frames % 2 == 0) {
        return;
    }

    static Vec3f sVelocity = { 0.0f, 0.0f, 0.0f };
    static Vec3f sAccel = { 0.0f, 0.0f, 0.0f };
    static Color_RGBA8 sPrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sEnvColor = { 255, 128, 0, 255 };
    Vec3f newPos;

    newPos.x = Rand_CenteredFloat(10.0f) + actor->world.pos.x;
    newPos.y = (Rand_ZeroOne() * 10.0f) + actor->world.pos.y;
    newPos.z = Rand_CenteredFloat(10.0f) + actor->world.pos.z;

    if (actor->id == ACTOR_EN_SI) {
        newPos.y = (Rand_ZeroOne() * 10.0f) + actor->world.pos.y - 5.0f;
    } else if (actor->id == ACTOR_EN_ITEM00) {
        newPos.x = Rand_CenteredFloat(20.0f) + actor->world.pos.x;
        newPos.y = (Rand_ZeroOne() * 10.0f) + actor->world.pos.y + 10.0f;
        newPos.z = Rand_CenteredFloat(20.0f) + actor->world.pos.z;
    } else if (actor->id == ACTOR_EN_KANBAN || (actor->id == ACTOR_EN_A_OBJ && actor->params == 0)) {
        newPos.y = (Rand_ZeroOne() * 10.0f) + actor->world.pos.y + 60.0f;
    } else if (actor->id == ACTOR_EN_A_OBJ && actor->params == 1) {
        newPos.y = (Rand_ZeroOne() * 10.0f) + actor->world.pos.y + 50.0f;
    }

    EffectSsKirakira_SpawnDispersed(gPlayState, &newPos, &sVelocity, &sAccel, &sPrimColor, &sEnvColor, 2000, 16);
}

void DrawTycoonWallet() {
    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);

    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);

    // Wallet body - use Giant's color DL for render state, then override to purple
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gGiGiantsWalletColorDL);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0x80, 150, 0, 200, 255);
    gDPSetEnvColor(POLY_OPA_DISP++, 80, 0, 120, 255);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gGiWalletDL);

    // Rupee outer - keep Giant's Wallet default colors
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gGiGiantsWalletRupeeOuterColorDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gGiWalletRupeeOuterDL);

    // String - keep Giant's Wallet default colors
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gGiGiantsWalletStringColorDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gGiWalletStringDL);

    // Rupee inner - keep Giant's Wallet default colors
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gGiGiantsWalletRupeeInnerColorDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gGiWalletRupeeInnerDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void Rando::DrawItem(RandoItemId randoItemId, RandoCheckId randoCheckId, Actor* actor) {
    // Apply hilites with actor world pos before drawing
    if (actor != NULL) {
        func_800B8118(actor, gPlayState, 0);
        func_800B8050(actor, gPlayState, 0);
    }

    switch (randoItemId) {
        case RI_JUNK:
            Rando::DrawItem(Rando::CurrentJunkItem(randoCheckId), randoCheckId, actor);
            break;
        case RI_GREAT_BAY_SMALL_KEY:
        case RI_SNOWHEAD_SMALL_KEY:
        case RI_STONE_TOWER_SMALL_KEY:
        case RI_WOODFALL_SMALL_KEY:
            DrawSmallKey(randoItemId);
            break;
        case RI_GREAT_BAY_BOSS_KEY:
        case RI_SNOWHEAD_BOSS_KEY:
        case RI_STONE_TOWER_BOSS_KEY:
        case RI_WOODFALL_BOSS_KEY:
            DrawBossKey(randoItemId);
            break;
        case RI_SONG_TIME:
        case RI_SONG_STORMS:
        case RI_SONG_SUN:
        case RI_SONG_HEALING:
        case RI_SONG_SARIA:
        case RI_SONG_SOARING:
        case RI_SONG_SONATA:
        case RI_SONG_ELEGY:
        case RI_SONG_LULLABY_INTRO:
        case RI_SONG_LULLABY:
        case RI_SONG_OATH:
        case RI_SONG_EPONA:
        case RI_SONG_NOVA:
        case RI_SONG_DOUBLE_TIME:
        case RI_SONG_INVERTED_TIME:
            DrawSong(randoItemId);
            break;
        case RI_CLOCK_TOWN_STRAY_FAIRY:
        case RI_WOODFALL_STRAY_FAIRY:
        case RI_SNOWHEAD_STRAY_FAIRY:
        case RI_GREAT_BAY_STRAY_FAIRY:
        case RI_STONE_TOWER_STRAY_FAIRY:
            DrawStrayFairy(randoItemId);
            break;
        case RI_DOUBLE_DEFENSE:
            DrawDoubleDefense();
            break;
        case RI_MILK_REFILL:
            DrawMilkRefill();
            break;
        case RI_GS_TOKEN_SWAMP:
        case RI_GS_TOKEN_OCEAN:
            DrawSkulltulaToken(randoItemId, actor);
            break;
        case RI_OWL_CLOCK_TOWN_SOUTH:
        case RI_OWL_GREAT_BAY_COAST:
        case RI_OWL_IKANA_CANYON:
        case RI_OWL_MILK_ROAD:
        case RI_OWL_MOUNTAIN_VILLAGE:
        case RI_OWL_SNOWHEAD:
        case RI_OWL_SOUTHERN_SWAMP:
        case RI_OWL_STONE_TOWER:
        case RI_OWL_WOODFALL:
        case RI_OWL_ZORA_CAPE:
            DrawOwlStatue();
            break;
        case RI_TIME_DAY_1:
        case RI_TIME_NIGHT_1:
        case RI_TIME_DAY_2:
        case RI_TIME_NIGHT_2:
        case RI_TIME_DAY_3:
        case RI_TIME_NIGHT_3:
        case RI_TIME_PROGRESSIVE:
            DrawClock(randoItemId, actor);
            break;
        case RI_WALLET_TYCOON:
            DrawTycoonWallet();
            break;
        case RI_PROGRESSIVE_LULLABY:
        case RI_PROGRESSIVE_MAGIC:
        case RI_PROGRESSIVE_BOW:
        case RI_PROGRESSIVE_BOMB_BAG:
        case RI_PROGRESSIVE_SWORD:
        case RI_PROGRESSIVE_WALLET:
            Rando::DrawItem(Rando::ConvertItem(randoItemId, randoCheckId), randoCheckId, actor);
            break;
        case RI_SOUL_ENEMY_ALIEN:
        case RI_SOUL_ENEMY_ARMOS:
        case RI_SOUL_ENEMY_BAD_BAT:
        case RI_SOUL_ENEMY_BEAMOS:
        case RI_SOUL_ENEMY_BOE:
        case RI_SOUL_ENEMY_BUBBLE:
        case RI_SOUL_ENEMY_CAPTAIN_KEETA:
        case RI_SOUL_ENEMY_CHUCHU:
        case RI_SOUL_ENEMY_DEATH_ARMOS:
        case RI_SOUL_ENEMY_DEEP_PYTHON:
        case RI_SOUL_ENEMY_DEKU_BABA:
        case RI_SOUL_ENEMY_DEXIHAND:
        case RI_SOUL_ENEMY_DINOLFOS:
        case RI_SOUL_ENEMY_DODONGO:
        case RI_SOUL_ENEMY_DRAGONFLY:
        case RI_SOUL_ENEMY_EENO:
        case RI_SOUL_ENEMY_EYEGORE:
        case RI_SOUL_ENEMY_FREEZARD:
        case RI_SOUL_ENEMY_GARO:
        case RI_SOUL_ENEMY_GEKKO:
        case RI_SOUL_ENEMY_GIANT_BEE:
        case RI_SOUL_ENEMY_GOMESS:
        case RI_SOUL_ENEMY_GUAY:
        case RI_SOUL_ENEMY_HIPLOOP:
        case RI_SOUL_ENEMY_IGOS_DU_IKANA:
        case RI_SOUL_ENEMY_IRON_KNUCKLE:
        case RI_SOUL_ENEMY_KEESE:
        case RI_SOUL_ENEMY_LEEVER:
        case RI_SOUL_ENEMY_LIKE_LIKE:
        case RI_SOUL_ENEMY_MAD_SCRUB:
        case RI_SOUL_ENEMY_NEJIRON:
        case RI_SOUL_ENEMY_OCTOROK:
        case RI_SOUL_ENEMY_PEAHAT:
        case RI_SOUL_ENEMY_PIRATE:
        case RI_SOUL_ENEMY_POE:
        case RI_SOUL_ENEMY_REDEAD:
        case RI_SOUL_ENEMY_SHELLBLADE:
        case RI_SOUL_ENEMY_SKULLFISH:
        case RI_SOUL_ENEMY_SKULLTULA:
        case RI_SOUL_ENEMY_SNAPPER:
        case RI_SOUL_ENEMY_STALCHILD:
        case RI_SOUL_ENEMY_TAKKURI:
        case RI_SOUL_ENEMY_TEKTITE:
        case RI_SOUL_ENEMY_WALLMASTER:
        case RI_SOUL_ENEMY_WART:
        case RI_SOUL_ENEMY_WIZROBE:
        case RI_SOUL_ENEMY_WOLFOS:
            DrawSoul(randoItemId);
            break;
        case RI_SOUL_NPC_ANJU:
        case RI_SOUL_NPC_ANJUS_GRANDMA:
        case RI_SOUL_NPC_BANK_TELLER:
        case RI_SOUL_NPC_BEAN_SELLER:
        case RI_SOUL_NPC_BEAVERS:
        case RI_SOUL_NPC_BOMB_SHOP_LADY:
        case RI_SOUL_NPC_BOMBERS:
        case RI_SOUL_NPC_BUSINESS_SCRUBS:
        case RI_SOUL_NPC_BUTTERFLIES:
        case RI_SOUL_NPC_CARPENTERS:
        case RI_SOUL_NPC_COWS:
        case RI_SOUL_NPC_CREMIA:
        case RI_SOUL_NPC_CUCCOS:
        case RI_SOUL_NPC_CURIOSITY_SHOP_MAN:
        case RI_SOUL_NPC_DAMPE:
        case RI_SOUL_NPC_DARMANI:
        case RI_SOUL_NPC_DEKU_BUTLER:
        case RI_SOUL_NPC_DEKU_KING:
        case RI_SOUL_NPC_DEKU_PRINCESS:
        case RI_SOUL_NPC_DOGS:
        case RI_SOUL_NPC_EVAN:
        case RI_SOUL_NPC_FISHERMAN:
        case RI_SOUL_NPC_FLAT:
        case RI_SOUL_NPC_FROGS:
        case RI_SOUL_NPC_GABORA_AND_ZUBORA:
        case RI_SOUL_NPC_GORMAN_BROS:
        case RI_SOUL_NPC_GORMAN:
        case RI_SOUL_NPC_GORON_ELDER:
        case RI_SOUL_NPC_GORON_ELDERS_SON:
        case RI_SOUL_NPC_GORONS:
        case RI_SOUL_NPC_GROG:
        case RI_SOUL_NPC_GURU_GURU:
        case RI_SOUL_NPC_HONEY_AND_DARLING:
        case RI_SOUL_NPC_KAEPORA_GAEBORA:
        case RI_SOUL_NPC_KAFEI:
        case RI_SOUL_NPC_KAMARO:
        case RI_SOUL_NPC_KEATON:
        case RI_SOUL_NPC_KOTAKE:
        case RI_SOUL_NPC_KOUME:
        case RI_SOUL_NPC_LOTTERY_SHOP_PERSON:
        case RI_SOUL_NPC_LULU:
        case RI_SOUL_NPC_MADAME_AROMA:
        case RI_SOUL_NPC_MAMAMU_YAN:
        case RI_SOUL_NPC_MARINE_RESEARCHER:
        case RI_SOUL_NPC_MAYOR_DOTOUR:
        case RI_SOUL_NPC_MIKAU:
        case RI_SOUL_NPC_MONKEYS:
        case RI_SOUL_NPC_MR_BARTEN:
        case RI_SOUL_NPC_PAMELA_AND_FATHER:
        case RI_SOUL_NPC_PIERRE:
        case RI_SOUL_NPC_PLAYGROUND_SCRUBS:
        case RI_SOUL_NPC_POSTMAN:
        case RI_SOUL_NPC_PROFESSOR_SHIKASHI:
        case RI_SOUL_NPC_ROMANI:
        case RI_SOUL_NPC_ROSA_SISTERS:
        case RI_SOUL_NPC_SAKON:
        case RI_SOUL_NPC_SHARP:
        case RI_SOUL_NPC_SHIRO:
        case RI_SOUL_NPC_SHOOTING_GALLERY_SWAMP:
        case RI_SOUL_NPC_SHOOTING_GALLERY_TOWN:
        case RI_SOUL_NPC_SHOPKEEPER_BOMB:
        case RI_SOUL_NPC_SHOPKEEPER_GORON:
        case RI_SOUL_NPC_SHOPKEEPER_PARTTIMER:
        case RI_SOUL_NPC_SHOPKEEPER_ZORA:
        case RI_SOUL_NPC_SOLDIERS:
        case RI_SOUL_NPC_SPIDER_HOUSE_OCEAN_MAN:
        case RI_SOUL_NPC_SPIDER_HOUSE_SWAMP_MAN:
        case RI_SOUL_NPC_SPIRIT_HOUSE_OWNER:
        case RI_SOUL_NPC_SWORDSMAN:
        case RI_SOUL_NPC_TALKING_GIBDOS:
        case RI_SOUL_NPC_TINGLE:
        case RI_SOUL_NPC_TOILET_HAND:
        case RI_SOUL_NPC_TOTO:
        case RI_SOUL_NPC_TOURIST_GUIDE:
        case RI_SOUL_NPC_TOWNSPEOPLE:
        case RI_SOUL_NPC_TREASURE_CHEST_SHOP_GIRL:
        case RI_SOUL_NPC_ZORAS:
            DrawNpcSoul(randoItemId);
            break;
        case RI_SOUL_BOSS_GOHT:
            DrawGoht();
            break;
        case RI_SOUL_BOSS_GYORG:
            DrawGyorg();
            break;
        case RI_SOUL_BOSS_MAJORA:
            DrawMajora();
            break;
        case RI_SOUL_BOSS_ODOLWA:
            DrawOdolwa();
            break;
        case RI_SOUL_BOSS_TWINMOLD:
            DrawTwinmold();
            break;
        case RI_FROG_BLUE:
        case RI_FROG_CYAN:
        case RI_FROG_PINK:
        case RI_FROG_WHITE:
            DrawMinifrog(randoItemId, actor);
            break;
        case RI_ABILITY_SWIM:
            DrawAbilityItem(randoItemId, actor);
            break;
        case RI_TRIFORCE_PIECE_PREVIOUS:
        case RI_TRIFORCE_PIECE:
            DrawTriforcePiece(randoItemId);
            break;
        case RI_SKELETON_KEY:
            DrawSkeletonKey();
            break;
        case RI_TRAP:
            Rando::DrawItem(Rando::CurrentTrapItem(randoCheckId), randoCheckId, actor);
            break;
        case RI_MAX_TRAP:
            DrawTrapModel();
            break;
        case RI_OCARINA_BUTTON_A:
        case RI_OCARINA_BUTTON_C_DOWN:
        case RI_OCARINA_BUTTON_C_LEFT:
        case RI_OCARINA_BUTTON_C_RIGHT:
        case RI_OCARINA_BUTTON_C_UP:
            DrawOcarinaButtonItem(randoItemId, actor);
            break;
        case RI_NONE:
        case RI_UNKNOWN:
            break;
        default:
            GetItem_Draw(gPlayState, Rando::StaticData::Items[randoItemId].drawId);
            break;
    }

    switch (randoItemId) {
        case RI_NONE:
        case RI_ABILITY_SWIM:
        case RI_PROGRESSIVE_MAGIC:
        case RI_SINGLE_MAGIC:
        case RI_DOUBLE_MAGIC:
        case RI_TIME_PROGRESSIVE:
            DrawSparkles(randoItemId, actor);
            break;
        default:
            break;
    }
}

static RegisterShipInitFunc initializeGICopyDLs(
    []() {
        // Token Flame
        Gfx* baseDL = ResourceMgr_LoadGfxByName(gSkulltulaTokenFlameDL);
        memcpy(gSkulltulaTokenFlameCopyDL, baseDL, sizeof(gSkulltulaTokenFlameCopyDL));
        gSkulltulaTokenFlameCopyDL[5] = gsDPNoOp();
        gSkulltulaTokenFlameCopyDL[6] = gsDPNoOp();
    },
    {});
