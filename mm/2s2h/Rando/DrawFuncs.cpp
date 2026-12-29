#include "DrawFuncs.h"
#include "2s2h/Enhancements/FrameInterpolation/FrameInterpolation.h"
#include "BenPort.h"
#include "libultraship/bridge/consolevariablebridge.h"

#include "2s2h/BenGui/CosmeticEditor.h"

extern "C" {
#include <functions.h>
#include "objects/gameplay_keep/gameplay_keep.h"
#include "objects/object_obj_tokeidai/object_obj_tokeidai.h"

// Soul Effects
#include "src/overlays/actors/ovl_Obj_Moon_Stone/z_obj_moon_stone.h"
#include "assets/objects/object_gi_reserve00/object_gi_reserve00.h"

s32 EnMinifrog_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* enMini);
s32 EnRd_ShouldNotDance(PlayState* play);
Gfx* EnKnight_BuildEmptyDL(GraphicsContext* gfxCtx);

// clang-format off
// Boss Includes
/* Goht */      #include "objects/object_boss_hakugin/object_boss_hakugin.h"
/* Gyorg */     #include "objects/object_boss03/object_boss03.h"
/* Odolwa */    #include "objects/object_boss01/object_boss01.h"
/* Twinmold */  #include "objects/object_boss02/object_boss02.h"
/* Majora */    #include "objects/object_boss07/object_boss07.h"

// Enemy Includes
/* Alien */         #include "assets/objects/object_uch/object_uch.h"
/* Armos */         #include "assets/objects/object_am/object_am.h" 
/* Bad Bat */       #include "assets/objects/object_bat/object_bat.h"
/* Beamos */        #include "assets/objects/object_vm/object_vm.h"
/* Boe */           #include "assets/objects/object_mkk/object_mkk.h"
/* Captain Keeta */ #include "assets/objects/object_bsb/object_bsb.h"
/* Chuchu */        #include "assets/objects/object_slime/object_slime.h"
/* Bubble */        #include "assets/objects/object_bb/object_bb.h"
/* Death Armos */   #include "assets/objects/object_famos/object_famos.h"
/* Deep Python */   #include "assets/objects/object_utubo/object_utubo.h"
/* Deku Baba */     #include "assets/objects/object_dekubaba/object_dekubaba.h"
/* Dexihand */      #include "assets/objects/object_wdhand/object_wdhand.h"
/* Dinolfos */      #include "assets/objects/object_dinofos/object_dinofos.h"
/* Dodongo */       #include "assets/objects/object_dodongo/object_dodongo.h"
/* Dragonfly */     #include "assets/objects/object_grasshopper/object_grasshopper.h"
/* Eeno */          #include "assets/objects/object_snowman/object_snowman.h"
/* Eyegore */       #include "assets/objects/object_eg/object_eg.h"
/* Flying Pot */    #include "assets/objects/gameplay_dangeon_keep/gameplay_dangeon_keep.h"
/* Freezard */      #include "assets/objects/object_fz/object_fz.h"
/* Garo */          #include "assets/objects/object_jso/object_jso.h"
/* Gekko */         #include "overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.h"
/* Giant Bee */     #include "assets/objects/object_bee/object_bee.h"
/* Gomess */        #include "assets/objects/object_death/object_death.h"
/* Guay */          #include "assets/objects/object_crow/object_crow.h"
/* Hiploop */       #include "assets/objects/object_pp/object_pp.h"
/* Igos du Ikana */ #include "assets/objects/object_knight/object_knight.h"
/* Iron Knuckle */  #include "assets/objects/object_ik/object_ik.h"
/* Keese */         #include "assets/objects/object_firefly/object_firefly.h"
/* Leever */        #include "assets/objects/object_rb/object_rb.h"
/* Like Like */     #include "assets/objects/object_rr/object_rr.h"
/* Mad Scrub */     #include "assets/objects/object_dekunuts/object_dekunuts.h"
/* Nejiron */       #include "assets/objects/object_gmo/object_gmo.h"
/* Octorok */       #include "assets/objects/object_okuta/object_okuta.h"
/* Peehat */        #include "assets/objects/object_ph/object_ph.h"
/* Pirate */        #include "assets/objects/object_kz/object_kz.h"
/* Poe */           #include "assets/objects/object_po/object_po.h"
/* Poe */           #include "assets/objects/object_bigpo/object_bigpo.h"
/* Real Bombchu */  #include "assets/objects/object_rat/object_rat.h"
/* Redead */        #include "assets/objects/object_rd/object_rd.h"
/* Shellblade */    #include "assets/objects/object_sb/object_sb.h"
/* Skullfish */     #include "assets/objects/object_pr/object_pr.h"
/* Skulltula */     #include "assets/objects/object_st/object_st.h"
/* Snapper */       #include "assets/objects/object_tl/object_tl.h"
/* Stalchild */     #include "assets/objects/object_skb/object_skb.h"
/* Takkuri */       #include "assets/objects/object_thiefbird/object_thiefbird.h"
/* Tektite */       #include "assets/objects/object_tite/object_tite.h"
/* Wallmaster */    #include "assets/objects/object_wallmaster/object_wallmaster.h"
/* Wart */          #include "assets/objects/object_boss04/object_boss04.h"
/* Wizrobe */       #include "assets/objects/object_wiz/object_wiz.h"
/* Wolfos */        #include "assets/objects/object_wf/object_wf.h"

// Other Actor Includes
/* Minifrog */  #include "objects/object_fr/object_fr.h"
/* Clock */     #include "overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.h"

// NPC Actor Includes
/* Anju */              #include "assets/objects/object_an1/object_an1.h"
/* Anju's Grandma */    #include "assets/objects/object_nb/object_nb.h"
/* Bank Teller */       #include "assets/objects/object_boj/object_boj.h"
/* Bean Salesman */     #include "assets/objects/object_ms/object_ms.h"
/* Beavers */           #include "assets/objects/object_az/object_az.h"
/* Bomb Shop Lady */    #include "assets/objects/object_bba/object_bba.h"
/* Bombers */           #include "assets/objects/object_cs/object_cs.h"
/* Bomber Bandanas */   #include "assets/overlays/ovl_En_Bombers/ovl_En_Bombers.h"
/* Bomber Jim Bandana */ #include "assets/overlays/ovl_En_Bomjima/ovl_En_Bomjima.h"
/* Butterfly */         #include "assets/objects/gameplay_field_keep/gameplay_field_keep.h"
/* Carpenter Muto */    #include "assets/objects/object_toryo/object_toryo.h"
/* Cow */               #include "assets/objects/object_cow/object_cow.h"
/* Cremia */            #include "assets/objects/object_ma2/object_ma2.h"
/* Cucco */             #include "assets/objects/object_niw/object_niw.h"
/* Curiosity Man */     #include "assets/objects/object_fsn/object_fsn.h"
/* Dampe */             #include "assets/objects/object_tk/object_tk.h"
/* Darmani */           #include "assets/objects/object_gg/object_gg.h"
/* Deku Butler */       #include "assets/objects/object_dnj/object_dnj.h"
/* Deku King */         #include "assets/objects/object_dno/object_dno.h"
/* Deku Princess */     #include "assets/objects/object_dnq/object_dnq.h"
/* Deku Guard */        #include "assets/objects/object_dnk/object_dnk.h"
/* Dog */               #include "assets/objects/object_dog/object_dog.h"
/* Evan */              #include "assets/objects/object_zos/object_zos.h"
/* Fisherman */         #include "assets/objects/object_tsn/object_tsn.h"
/* Flat */              #include "assets/objects/object_po_composer/object_po_composer.h"
/* Frog */              #include "assets/objects/object_fr/object_fr.h"
/* Gabora */            #include "assets/objects/object_kgy/object_kgy.h"
/* Gorman Bros */       #include "assets/objects/object_in/object_in.h"
/* Gorman */            #include "assets/objects/object_in2/object_in2.h"
/* Goron Elder */       #include "assets/objects/object_jg/object_jg.h"
/* Goron Elder's Son */ #include "assets/objects/object_gk/object_gk.h"
/* Goron */             #include "assets/objects/object_oF1d_map/object_oF1d_map.h"
/* Grog */              #include "assets/objects/object_hs/object_hs.h"
/* Guru Guru */         #include "assets/objects/object_fu/object_fu.h"
/* Honey and Darling */ #include "assets/objects/object_mu/object_mu.h"
/* Kaepora Gaebora */   #include "assets/objects/object_owl/object_owl.h"
/* Kafei */             #include "assets/objects/object_test3/object_test3.h"
/* Kamaro */            #include "assets/objects/object_yb/object_yb.h"
/* Keaton */            #include "assets/objects/object_kitan/object_kitan.h"
/* Kotake */            #include "assets/objects/object_trt/object_trt.h"
/* Koume */             #include "assets/objects/object_tru/object_tru.h"
/* Lottery Shop Person */ #include "assets/objects/object_kujiya/object_kujiya.h"
/* Madame Aroma */      #include "assets/objects/object_al/object_al.h"
/* Mamamu Yan */        #include "assets/objects/object_aob/object_aob.h"
/* Man in Tree */       #include "assets/objects/object_ani/object_ani.h"
/* Marine Researcher */ #include "assets/objects/object_mk/object_mk.h"
/* Mayor Dotour */      #include "assets/objects/object_dt/object_dt.h"
/* Mikau */             #include "assets/objects/object_zog/object_zog.h"
/* Monkey */            #include "assets/objects/object_mnk/object_mnk.h"
/* Mr. Barten */        #include "assets/objects/object_tab/object_tab.h"
/* Pamela */            #include "assets/objects/object_pamera/object_pamera.h"
/* Pamela's Father */   #include "assets/objects/object_harfgibud/object_harfgibud.h"
/* Pierre */            #include "assets/objects/object_ka/object_ka.h"
/* Playground Scrub */  #include "assets/objects/object_dnt/object_dnt.h"
/* Postman */           #include "assets/objects/object_mm/object_mm.h"
/* Professor Shikashi */ #include "assets/objects/object_bji/object_bji.h"
/* Romani */            #include "assets/objects/object_ma1/object_ma1.h"
/* Rosa Sisters */      #include "assets/objects/object_rz/object_rz.h"
/* Sakon */             #include "assets/objects/object_boj/object_boj.h"
/* Scrub Salesman */    #include "assets/objects/object_dnt/object_dnt.h"
/* Shiro */             #include "assets/objects/object_sdn/object_sdn.h"
/* Shooting Gallery Man */ #include "assets/objects/object_shn/object_shn.h"
/* Shopkeeper Bomb */   #include "assets/objects/object_rsn/object_rsn.h"
/* Shopkeeper Goron */  #include "assets/objects/object_mastergolon/object_mastergolon.h"
/* Shopkeeper Trading */ #include "assets/objects/object_ani/object_ani.h"
/* Shopkeeper Zora */   #include "assets/objects/object_masterzoora/object_masterzoora.h"
/* Soldier Viscen */    #include "assets/objects/object_bai/object_bai.h"
/* Spider House Cursed */ #include "assets/objects/object_ssh/object_ssh.h"
/* Spider House Ocean */ #include "assets/objects/object_sth/object_sth.h"
/* Spider House Ocean */ #include "assets/overlays/ovl_En_Sth/ovl_En_Sth.h"
/* Spirit House Owner */ #include "assets/objects/object_ps/object_ps.h"
/* Swordmaster */       #include "assets/objects/object_js/object_js.h"
// /* Talking Gibdo */     #include "assets/objects/object_rd/object_rd.h"
/* Tingle */            #include "assets/objects/object_bal/object_bal.h"
/* Toilet Hand */       #include "assets/objects/object_bjt/object_bjt.h"
/* Toto */              #include "assets/objects/object_zm/object_zm.h"
// /* Tourist Guide */     #include "assets/objects/object_shn/object_shn.h"
/* Treasure Game Gal */ #include "assets/objects/object_bg/object_bg.h"
/* Zora */              #include "assets/objects/object_zo/object_zo.h"
/* Zora Lulu */         #include "assets/objects/object_zov/object_zov.h"
/* Zubora */            #include "assets/objects/object_kbt/object_kbt.h"

// Clock
void ObjTokeidai_RotateOnMinuteChange(ObjTokeidai* thisx, s32 playSfx);
void ObjTokeidai_RotateOnHourChange(ObjTokeidai* thisx, PlayState* play);
// clang-format on
}

#define SETUP_DRAW(LIMB_MAX)           \
    static bool initialized = false;   \
    static SkelAnime skelAnime;        \
    static Vec3s jointTable[LIMB_MAX]; \
    static Vec3s morphTable[LIMB_MAX]; \
    static u32 lastUpdate = 0;         \
    OPEN_DISPS(gPlayState->state.gfxCtx);

#define SETUP_DRAW_TYPE(LIMB_MAX, SKEL_HEADER, ANIM_HEADER, INIT_TYPE, HEADER_TYPE)                               \
    if (!initialized) {                                                                                           \
        initialized = true;                                                                                       \
        INIT_TYPE(gPlayState, &skelAnime, (HEADER_TYPE*)&SKEL_HEADER, (AnimationHeader*)&ANIM_HEADER, jointTable, \
                  morphTable, LIMB_MAX);                                                                          \
    }                                                                                                             \
    if (gPlayState != NULL && lastUpdate != gPlayState->state.frames) {                                           \
        lastUpdate = gPlayState->state.frames;                                                                    \
        SkelAnime_Update(&skelAnime);                                                                             \
    }

#define SETUP_SKEL(LIMB_MAX, SKEL_HEADER, ANIM_HEADER) \
    SETUP_DRAW_TYPE(LIMB_MAX, SKEL_HEADER, ANIM_HEADER, SkelAnime_Init, SkeletonHeader)

#define SETUP_FLEX_SKEL(LIMB_MAX, SKEL_HEADER, ANIM_HEADER) \
    SETUP_DRAW_TYPE(LIMB_MAX, SKEL_HEADER, ANIM_HEADER, SkelAnime_InitFlex, FlexSkeletonHeader)

// Soul Effects
extern void DrawEnLight(Color_RGB8 flameColor, Vec3f flameSize) {
    Gfx* sp68;
    static s8 unk_144 = (s8)(Rand_ZeroOne() * 255.0f);
    static u32 lastUpdate = 0;

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Matrix_ReplaceRotation(&gPlayState->billboardMtxF);

    gSPSegment(POLY_XLU_DISP++, 0x08,
               (uintptr_t)Gfx_TwoTexScrollEx(gPlayState->state.gfxCtx, 0, 0, 0, 0x10, 0x20, 1, (unk_144 * 2) & 0x3F,
                                             (unk_144 * -6) & 0x7F, 0x10, 0x20, 0, 0, 2, -6));
    sp68 = (Gfx*)gameplay_keep_DL_01ACF0;
    gDPSetPrimColor(POLY_XLU_DISP++, 0xC0, 0xC0, flameColor.r, flameColor.g, flameColor.b, 0);
    gDPSetEnvColor(POLY_XLU_DISP++, flameColor.r, flameColor.g, flameColor.b, 0);
    Matrix_Scale(flameSize.x, flameSize.y, flameSize.z, MTXMODE_APPLY);

    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_XLU_DISP++, sp68);

    CLOSE_DISPS(gPlayState->state.gfxCtx);

    if (gPlayState != NULL && lastUpdate != gPlayState->state.frames) {
        lastUpdate = gPlayState->state.frames;
        unk_144++;
    }
}

void DrawDisplacedEnLight(Color_RGB8 flameColor, f32 flameSize, f32 flameOffset) {
    Matrix_Push();
    Matrix_Translate(0, flameOffset, 0, MTXMODE_APPLY);
    DrawEnLight(flameColor, { flameSize, flameSize, flameSize });
    Matrix_Pop();
}

// Limb Override Functions
void EnMinifrogPostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, Actor* thisx) {
    if ((limbIndex == FROG_LIMB_RIGHT_EYE) || (limbIndex == FROG_LIMB_LEFT_EYE)) {
        OPEN_DISPS(play->state.gfxCtx);

        Matrix_ReplaceRotation(&play->billboardMtxF);
        MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, play->state.gfxCtx);
        gSPDisplayList(POLY_OPA_DISP++, *dList);

        CLOSE_DISPS(play->state.gfxCtx);
    }
}

void DrawEnFirefly_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, Actor* firefly) {
    static Color_RGBA8 auraPrimColor[2] = { { 255, 255, 100, 255 }, { 100, 200, 255, 255 } };
    static Color_RGBA8 auraEnvColor[2] = { { 255, 50, 0, 0 }, { 0, 0, 255, 0 } };
    static uint32_t dustUpdate = 0;
    static bool auraColor = false;
    static Vec3f auraVelocity = { 0, 0.5f, 0 };
    static Vec3f auraAccel = { 0, 0.5f, 0 };
    static Vec3f auraPos;
    if (firefly != NULL) {
        auraPos = firefly->world.pos;
    }

    Matrix_MultZero(&auraPos);
    auraPos.x += Rand_ZeroOne() * 0.5f;
    auraPos.y += Rand_ZeroOne() * 0.5f;
    auraPos.z += Rand_ZeroOne() * 0.5f;

    if (gPlayState != NULL && dustUpdate != gPlayState->state.frames) {
        if (dustUpdate == gPlayState->state.frames - 20) {
            dustUpdate = gPlayState->state.frames;
            auraColor = !auraColor;
        }
    }

    if (limbIndex == FIRE_KEESE_LIMB_HEAD) {
        Gfx* gfx = play->state.gfxCtx->polyXlu.p;
        Scene_SetRenderModeXlu(play, 1, 2);
        MATRIX_FINALIZE_AND_LOAD(gfx++, play->state.gfxCtx);
        gSPDisplayList(gfx++, (Gfx*)&gKeeseRedEyesDL);
    }
    if (limbIndex == FIRE_KEESE_LIMB_LEFT_WING_END || limbIndex == FIRE_KEESE_LIMB_RIGHT_WING_END_ROOT) {
        EffectSsDust_Spawn(gPlayState, 2, &auraPos, &auraVelocity, &auraAccel, &auraPrimColor[auraColor],
                           &auraEnvColor[auraColor], 100, -40, 3, 0);
    }
}

void DrawEnRealBombchu_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, Actor* rat) {
    if (limbIndex == REAL_BOMBCHU_LIMB_TAIL_END) {
        OPEN_DISPS(play->state.gfxCtx);
        Matrix_ReplaceRotation(&play->billboardMtxF);
        MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, play->state.gfxCtx);
        gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gBombCapDL);
        Matrix_RotateZYX(0x4000, 0, 0, MTXMODE_APPLY);
        gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 80, 255);
        gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 10, 0, 40, 255);
        MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, play->state.gfxCtx);
        gSPDisplayList(POLY_OPA_DISP++, (Gfx*)&gBombBodyDL);
        CLOSE_DISPS(play->state.gfxCtx);
    }
}

s32 DrawEnSkb_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    s16 sins;
    if (limbIndex == STALCHILD_LIMB_HEAD) {
        OPEN_DISPS(play->state.gfxCtx);

        sins = fabsf(Math_SinS(play->gameplayFrames * 6000) * 95.0f) + 160.0f;

        gDPPipeSync(POLY_OPA_DISP++);
        gDPSetEnvColor(POLY_OPA_DISP++, sins, sins, sins, 255);

        CLOSE_DISPS(play->state.gfxCtx);
    }
    return false;
}

void DrawEnIk_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, Actor* thisx) {
    if (limbIndex == IRON_KNUCKLE_LIMB_HELMET_ARMOR) {
        OPEN_DISPS(play->state.gfxCtx);

        Gfx* xlu = POLY_XLU_DISP;

        MATRIX_FINALIZE_AND_LOAD(&xlu[0], play->state.gfxCtx);
        gSPDisplayList(&xlu[1], (Gfx*)gIronKnuckleHelmetMarkingDL);
        POLY_XLU_DISP = &xlu[2];

        CLOSE_DISPS(play->state.gfxCtx);
    }
}

void EnKaizoku_TransformLimbDraw(PlayState* play, s32 limbIndex, Actor* thisx) {
    // Even if this does nothing, it must exist, as TransformLimbDrawOpa is not null checked before invocation.
}

// Enemy Soul Draw Functions
extern void DrawAlien() {
    SETUP_DRAW(ALIEN_LIMB_MAX);
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gAlienEyeTex);
    static AnimatedMaterial* sAlienEmptyTexAnim =
        (AnimatedMaterial*)Lib_SegmentedToVirtual((TexturePtr)gAlienEmptyTexAnim);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.007f, 0.007f, 0.007f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(ALIEN_LIMB_MAX, gAlienSkel, gAlienFloatAnim);

    AnimatedMat_Draw(gPlayState, sAlienEmptyTexAnim);
    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gDPSetEnvColor(POLY_OPA_DISP++, 255, 255, 255, 255);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 10, 138, 46 }, { 30.0f, 30.0f, 30.0f });
}

extern void DrawArmos() {
    SETUP_DRAW(OBJECT_AM_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3100, 0, MTXMODE_APPLY);
    SETUP_SKEL(OBJECT_AM_LIMB_MAX, object_am_Skel_005948, gArmosHopAnim);

    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawBat() {
    static u32 lastUpdate = 0;
    static u32 wingAnim = 0;

    OPEN_DISPS(gPlayState->state.gfxCtx);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);

    static Gfx* sWingsDLs[] = {
        (Gfx*)&gBadBatWingsFrame0DL, (Gfx*)&gBadBatWingsFrame1DL, (Gfx*)&gBadBatWingsFrame2DL,
        (Gfx*)&gBadBatWingsFrame3DL, (Gfx*)&gBadBatWingsFrame4DL, (Gfx*)&gBadBatWingsFrame5DL,
        (Gfx*)&gBadBatWingsFrame6DL, (Gfx*)&gBadBatWingsFrame7DL, (Gfx*)&gBadBatWingsFrame8DL,
    };

    Gfx* gfx = POLY_OPA_DISP;

    if (gPlayState != NULL && lastUpdate != gPlayState->state.frames) {
        lastUpdate = gPlayState->state.frames;
        if (wingAnim == 8) {
            wingAnim = 0;
        } else {
            wingAnim++;
        }
    }

    gSPDisplayList(&gfx[0], gSetupDLs[SETUPDL_25]);
    MATRIX_FINALIZE_AND_LOAD(&gfx[1], gPlayState->state.gfxCtx);
    gSPDisplayList(&gfx[2], (Gfx*)&gBadBatSetupDL);
    gSPDisplayList(&gfx[3], (Gfx*)&gBadBatBodyDL);
    gSPDisplayList(&gfx[4], sWingsDLs[wingAnim]);

    POLY_OPA_DISP = &gfx[5];

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 6.0f, 6.0f, 6.0f });
}

extern void DrawBeamos() {
    SETUP_DRAW(BEAMOS_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3200, 0, MTXMODE_APPLY);
    SETUP_SKEL(BEAMOS_LIMB_MAX, gBeamosSkel, gBeamosAnim);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawBoe() {
    static Color_RGBA8 D_80A4F7C4 = { 0, 0, 0, 255 };

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -1200, 0, MTXMODE_APPLY);

    gSPDisplayList(POLY_OPA_DISP++, gSetupDLs[SETUPDL_25]);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0xFF, 0, 0, 0, 255);
    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)gActorSetupOpaDL);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gBlackBoeEndDL);

    gSPDisplayList(POLY_XLU_DISP++, gSetupDLs[SETUPDL_25]);
    gDPSetEnvColor(POLY_XLU_DISP++, 255, 255, 255, 255);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gBlackBoeBodyMaterialDL);
    Matrix_ReplaceRotation(&gPlayState->billboardMtxF);
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gBlackBoeBodyModelDL);
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 0xFF, 245, 97, 0, 255);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gBlackBoeEyesDL);
    Matrix_Scale(0.009f, 0.009f, 0.009f, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 0xFF, 245, 214, 0, 255);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gBlackBoeEyesDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 1000.0f, 1000.0f, 1000.0f });
}

extern void DrawBubble() {
    SETUP_DRAW(BUBBLE_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);
    SETUP_SKEL(BUBBLE_LIMB_MAX, gBubbleSkel, gBubbleFlyingAnim);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawCaptainKeeta() {
    SETUP_DRAW(OBJECT_BSB_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3500.0f, 0, MTXMODE_APPLY);
    SETUP_SKEL(OBJECT_BSB_LIMB_MAX, object_bsb_Skel_00C3E0, object_bsb_Anim_004894);

    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 255, 192, 0 }, { 5.0f, 10.0f, 5.0f });
}

extern void DrawChuchu() {
    static int16_t timer = 25;
    f32 timerFactor = sqrtf(timer) * 0.2f;
    static AnimatedMaterial* sSlimeTexAnim = (AnimatedMaterial*)Lib_SegmentedToVirtual((void*)gChuchuSlimeFlowTexAnim);

    OPEN_DISPS(gPlayState->state.gfxCtx);
    Matrix_Scale(
        0.01f,
        ((((coss(RAD_TO_BINANG(timer * (2.0f * M_PI / 5.0f))) * SHT_MINV) * (0.07f * timerFactor)) + 1.0f) * 0.01f),
        0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -2700.0f, 0, MTXMODE_APPLY);

    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    AnimatedMat_Draw(gPlayState, sSlimeTexAnim);
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 100, 255, 255, 200, 255);
    gDPSetEnvColor(POLY_XLU_DISP++, 255, 180, 0, 255);

    if (timer == 0) {
        timer = 25;
    }

    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    Scene_SetRenderModeXlu(gPlayState, 1, 2);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gChuchuBodyDL);
    gSPSegment(POLY_XLU_DISP++, 9, (uintptr_t)gChuchuEyeOpenTex);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gChuchuEyesDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
    timer--;
}

extern void DrawDeathArmos() {
    SETUP_DRAW(FAMOS_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    AnimatedMat_Draw(gPlayState, (AnimatedMaterial*)gFamosNormalGlowingEmblemTexAnim);
    Matrix_Scale(0.008f, 0.008f, 0.008f, MTXMODE_APPLY);
    Matrix_Translate(0, -4100, 0, MTXMODE_APPLY);
    SETUP_SKEL(FAMOS_LIMB_MAX, gFamosSkel, gFamosIdleAnim);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawDeepPython() {
    SETUP_DRAW(DEEP_PYTHON_LIMB_MAX);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(DEEP_PYTHON_LIMB_MAX, gDeepPythonSkel, gDeepPythonUnusedSideSwayAnim);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawDekuBaba() {
    SETUP_DRAW(DEKUBABA_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);
    SETUP_SKEL(DEKUBABA_LIMB_MAX, gDekuBabaSkel, gDekuBabaFastChompAnim);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 6.0f, 6.0f, 6.0f });
}

extern void DrawDexihand() {
    SETUP_DRAW(DEXIHAND_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.015f, 0.015f, 0.015f, MTXMODE_APPLY);
    Matrix_Translate(0, -1000, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(DEXIHAND_LIMB_MAX, gDexihandSkel, gDexihandIdleAnim);

    Gfx* gfx = POLY_OPA_DISP;
    Vec3f limbPos;

    gSPDisplayList(&gfx[0], gSetupDLs[25]);
    MATRIX_FINALIZE_AND_LOAD(&gfx[1], gPlayState->state.gfxCtx);
    gSPDisplayList(&gfx[2], (Gfx*)gDexihandBaseDL);
    Matrix_MultVecY(300.0f, &limbPos);

    gfx = &gfx[3];
    // Draw a single arm segment
    Matrix_Push();
    MATRIX_FINALIZE_AND_LOAD(gfx++, gPlayState->state.gfxCtx);
    gSPDisplayList(gfx++, (Gfx*)gDexihandArmSegmentDL);
    Matrix_Pop();

    POLY_OPA_DISP = gfx;
    Matrix_Translate(0, 2500, 0, MTXMODE_APPLY);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    Matrix_Translate(0, -1000, 0, MTXMODE_APPLY);
    DrawEnLight({ 155, 155, 70 }, { 6.0f, 6.0f, 6.0f });
}

extern void DrawDinolfos() {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gDinolfosEyeOpenTex);
    SETUP_DRAW(DINOLFOS_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.014f, 0.014f, 0.014f, MTXMODE_APPLY);
    Matrix_Translate(0, -2200.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(DINOLFOS_LIMB_MAX, gDinolfosSkel, gDinolfosIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gDPSetEnvColor(POLY_OPA_DISP++, 20, 40, 40, 255);
    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawDodongo() {
    SETUP_DRAW(OBJECT_DODONGO_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.015f, 0.015f, 0.015f, MTXMODE_APPLY);
    Matrix_Translate(0, -1500.0f, 0, MTXMODE_APPLY);
    SETUP_SKEL(OBJECT_DODONGO_LIMB_MAX, object_dodongo_Skel_008318, object_dodongo_Anim_004C20);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawDragonfly() {
    SETUP_DRAW(DRAGONFLY_LIMB_MAX);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -700.0f, 0, MTXMODE_APPLY);
    SETUP_SKEL(DRAGONFLY_LIMB_MAX, gDragonflySkel, gDragonflyFlyAnim);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawEeno() {
    SETUP_DRAW(EENO_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3000.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(EENO_LIMB_MAX, gEenoSkel, gEenoIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 35 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawEyegore() {
    static AnimatedMaterial* sEyegoreEyeLaserTexAnim =
        (AnimatedMaterial*)Lib_SegmentedToVirtual((void*)gEyegoreEyeLaserTexAnim);
    SETUP_DRAW(EYEGORE_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.006f, 0.006f, 0.006f, MTXMODE_APPLY);
    Matrix_Translate(0, -4000.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(EYEGORE_LIMB_MAX, gEyegoreSkel, gEyegoreUnusedWalkAnim);

    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0xFF, 175, 255, 255, 255);
    gDPSetEnvColor(POLY_OPA_DISP++, 255, 115, 155, 255);
    AnimatedMat_Draw(gPlayState, sEyegoreEyeLaserTexAnim);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    POLY_OPA_DISP = Play_SetFog(gPlayState, POLY_OPA_DISP);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 192, 192, 64 }, { 20.0f, 20.0f, 20.0f });
}

extern void DrawFlyingPot() {
    OPEN_DISPS(gPlayState->state.gfxCtx);
    Matrix_Scale(0.3f, 0.3f, 0.3f, MTXMODE_APPLY);
    Matrix_Translate(0, -100.0f, 0, MTXMODE_APPLY);

    Gfx_DrawDListOpa(gPlayState, (Gfx*)gameplay_dangeon_keep_DL_017EA0);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 0.4f, 0.4f, 0.4f });
}

extern void DrawFreezard() {
    OPEN_DISPS(gPlayState->state.gfxCtx);
    Matrix_Scale(0.006f, 0.006f, 0.006f, MTXMODE_APPLY);
    Matrix_Translate(0, -4100.0f, 0, MTXMODE_APPLY);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);

    gSPSegment(POLY_XLU_DISP++, 0x08,
               (uintptr_t)Gfx_TwoTexScrollEx(gPlayState->state.gfxCtx, 0, 0, gPlayState->state.frames % 128, 0x20, 0x20,
                                             1, 0, (gPlayState->state.frames * 2) % 128, 0x20, 0x20, 0, 1, 0, 2));
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, gPlayState->state.gfxCtx);
    gDPSetCombineLERP(POLY_XLU_DISP++, TEXEL1, PRIMITIVE, PRIM_LOD_FRAC, TEXEL0, TEXEL1, TEXEL0, PRIMITIVE, TEXEL0,
                      PRIMITIVE, ENVIRONMENT, COMBINED, ENVIRONMENT, COMBINED, 0, ENVIRONMENT, 0);
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 0x80, 155, 255, 255, 255);
    gDPSetEnvColor(POLY_XLU_DISP++, 200, 200, 200, 255);
    gSPDisplayList(POLY_XLU_DISP++, (Gfx*)gFreezardBodyIntactDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 20.0f, 20.0f, 20.0f });
}

extern void DrawGaro() {
    SETUP_DRAW(GARO_LIMB_MAX);
    Matrix_Scale(0.03f, 0.03f, 0.03f, MTXMODE_APPLY);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(GARO_LIMB_MAX, gGaroSkel, gGaroIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x0C, (uintptr_t)gActorSetupOpaDL);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 150, 255, 150 }, { 8.0f, 8.0f, 8.0f });
}

extern void DrawGekko() {
    SETUP_DRAW(GEKKO_LIMB_MAX);
    Matrix_Scale(0.006f, 0.006f, 0.006f, MTXMODE_APPLY);
    Matrix_Translate(0, -4100.0f, 0, MTXMODE_APPLY);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(GEKKO_LIMB_MAX, gGekkoSkel, gGekkoBoxingStanceAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 150, 100, 255 }, { 20.0f, 20.0f, 20.0f });
}

extern void DrawGiantBee() {
    SETUP_DRAW(OBJECT_BEE_LIMB_MAX);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    SETUP_SKEL(OBJECT_BEE_LIMB_MAX, gBeeSkel, gBeeFlyingAnim);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawGomess() {
    static AnimatedMaterial* bodyMatAnim = (AnimatedMaterial*)Lib_SegmentedToVirtual((void*)&gGomessBodyMatAnim);
    static AnimatedMaterial* coreMatAnim = (AnimatedMaterial*)Lib_SegmentedToVirtual((void*)&gGomessCoreMatAnim);
    SETUP_DRAW(GOMESS_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.005f, 0.005f, 0.005f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(GOMESS_LIMB_MAX, gGomessSkel, gGomessFloatAnim);

    AnimatedMat_DrawStepOpa(gPlayState, bodyMatAnim, 23);
    AnimatedMat_DrawOpa(gPlayState, coreMatAnim);
    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    gDPSetEnvColor(POLY_OPA_DISP++, 30, 30, 0, 255);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 0, 0 }, { 15.0f, 15.0f, 15.0f });
}

extern void DrawGuay() {
    SETUP_DRAW(OBJECT_CROW_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_CROW_LIMB_MAX, gGuaySkel, gGuayFlyAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 6.0f, 6.0f, 6.0f });
}

extern void DrawHiploop() {
    SETUP_DRAW(HIPLOOP_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);
    Matrix_Translate(0, -1400.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(HIPLOOP_LIMB_MAX, gHiploopSkel, gHiploopChargeAnim);

    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawIgosDuIkana() {
    SETUP_DRAW(IGOS_LIMB_MAX);
    gSPSegment(POLY_OPA_DISP++, 0x0A, (uintptr_t)EnKnight_BuildEmptyDL(gPlayState->state.gfxCtx));
    gSPSegment(POLY_XLU_DISP++, 0x0A, (uintptr_t)EnKnight_BuildEmptyDL(gPlayState->state.gfxCtx));
    gSPSegment(POLY_OPA_DISP++, 0x09, (uintptr_t)EnKnight_BuildEmptyDL(gPlayState->state.gfxCtx));
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -2000.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(IGOS_LIMB_MAX, gIgosSkel, gKnightIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    POLY_OPA_DISP = Play_SetFog(gPlayState, POLY_OPA_DISP);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 0, 0, 0 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawIronKnuckle() {
    SETUP_DRAW(IRON_KNUCKLE_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -2900.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(IRON_KNUCKLE_LIMB_MAX, gIronKnuckleSkel, gIronKnuckleWalkAnim);

    Gfx* gfx = POLY_XLU_DISP;
    gSPDisplayList(&gfx[0], gSetupDLs[SETUPDL_25]);
    POLY_XLU_DISP = &gfx[1];
    gfx = POLY_OPA_DISP;
    gSPDisplayList(&gfx[0], gSetupDLs[SETUPDL_25]);
    gSPSegment(&gfx[1], 0x08, (uintptr_t)gIronKnuckleBlackArmorMaterialDL);
    gSPSegment(&gfx[2], 0x09, (uintptr_t)gIronKnuckleBrownArmorMaterialDL);
    gSPSegment(&gfx[3], 0x0A, (uintptr_t)gIronKnuckleBrownArmorMaterialDL);
    POLY_OPA_DISP = &gfx[4];

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                          DrawEnIk_PostLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 12.0f, 12.0f, 12.0f });
}

extern void DrawKeese() {
    SETUP_DRAW(FIRE_KEESE_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -700.0f, 0, MTXMODE_APPLY);
    SETUP_SKEL(FIRE_KEESE_LIMB_MAX, gFireKeeseSkel, gFireKeeseFlyAnim);

    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 0);
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, DrawEnFirefly_PostLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawLeever() {
    SETUP_DRAW(LEEVER_LIMB_MAX);
    // The Leever animation already spins in the same direction as the Get Item animation, which looks really fast.
    // Reverse the animation so that it spins more slowly.
    skelAnime.playSpeed = -1.0f;
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.05f, 0.05f, 0.05f, MTXMODE_APPLY);
    Matrix_Translate(0, -700.0f, 0, MTXMODE_APPLY);
    SETUP_SKEL(LEEVER_LIMB_MAX, gLeeverSkel, gLeeverSpinAnim);

    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0x01, 255, 255, 255, 255);
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 3.0f, 3.0f, 3.0f });
}

extern void DrawLikeLike() {
    static bool initialized = false;
    static u32 lastUpdate = 0;
    static s16 textureScroll = 0;
    static struct {
        f32 unk_08;
        f32 unk_10;
        f32 unk_00;
        Vec3s unk_1A;
    } segments[5];

    if (!initialized) {
        initialized = true;
        for (int i = 0; i < 5; i++) {
            segments[i].unk_08 = 0.8f;
            segments[i].unk_10 = 0.0f;
            segments[i].unk_00 = 0.0f;
            segments[i].unk_1A.x = 0;
            segments[i].unk_1A.y = 0;
            segments[i].unk_1A.z = 0;
        }
    }

    if (gPlayState != NULL && lastUpdate != gPlayState->state.frames) {
        lastUpdate = gPlayState->state.frames;
        textureScroll++;

        f32 phase = gPlayState->state.frames * (2500.0f * (2.0f * M_PI / 65536.0f));

        for (int j = 0; j < 5; j++) {
            f32 segmentPhase = phase + (j * 0x4000) * (2.0f * M_PI / 65536.0f);
            segments[j].unk_10 = cosf(segmentPhase) * 0.15f;
            segments[j].unk_00 = 0.0f;
        }

        for (int j = 1; j < 5; j++) {
            segments[j].unk_1A.x = (s16)(cosf(phase + (j * 0x3000) * (2.0f * M_PI / 65536.0f)) * 2048.0f);
            segments[j].unk_1A.z = (s16)(sinf(phase + (j * 0x1000) * (2.0f * M_PI / 65536.0f)) * 2048.0f);
        }
    }

    Mtx* mtx = (Mtx*)GRAPH_ALLOC(gPlayState->state.gfxCtx, 4 * sizeof(Mtx));
    s32 i;
    f32 temp_f20;

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3000.0f, 0, MTXMODE_APPLY);
    Matrix_Push();

    gSPSegment(POLY_OPA_DISP++, 0x0C, (uintptr_t)mtx);
    gSPSegment(POLY_OPA_DISP++, 0x08,
               (uintptr_t)Gfx_TwoTexScrollEx(gPlayState->state.gfxCtx, 0, (textureScroll * 0) & 0x7F,
                                             (textureScroll * 0) & 0x3F, 0x20, 0x10, 1, (textureScroll * 0) & 0x3F,
                                             (textureScroll * -6) & 0x7F, 0x20, 0x10, 0, 0, 0, -6));

    Matrix_Push();
    Matrix_Scale((1.0f + segments[0].unk_10) * segments[0].unk_08, 1.0f,
                 (1.0f + segments[0].unk_10) * segments[0].unk_08, MTXMODE_APPLY);

    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);

    Matrix_Pop();

    for (i = 1; i < 5; i++) {
        temp_f20 = segments[i].unk_08 * (segments[i].unk_10 + 1.0f);

        Matrix_Translate(0.0f, segments[i].unk_00 + 1000.0f, 0.0f, MTXMODE_APPLY);
        Matrix_RotateZYX(segments[i].unk_1A.x, segments[i].unk_1A.y, segments[i].unk_1A.z, MTXMODE_APPLY);
        Matrix_Push();
        Matrix_Scale(temp_f20, 1.0f, temp_f20, MTXMODE_APPLY);
        Matrix_ToMtx(mtx);
        Matrix_Pop();
        mtx++;
    }

    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLikeLikeDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    Matrix_Pop();
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawMadScrub() {
    SETUP_DRAW(DEKU_SCRUB_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -2300, 0, MTXMODE_APPLY);
    SETUP_SKEL(DEKU_SCRUB_LIMB_MAX, gDekuScrubSkel, gDekuScrubLookAroundAnim);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawNejiron() {
    SETUP_DRAW(NEJIRON_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.015f, 0.015f, 0.015f, MTXMODE_APPLY);
    SETUP_SKEL(NEJIRON_LIMB_MAX, gNejironSkel, gNejironIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 8, (uintptr_t)gNejironEyeOpenTex);
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 13.0f, 13.0f, 13.0f });
}

extern void DrawOctorok() {
    SETUP_DRAW(OCTOROK_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.007f, 0.007f, 0.007f, MTXMODE_APPLY);
    Matrix_Translate(0, -700.0f, 0, MTXMODE_APPLY);
    SETUP_SKEL(OCTOROK_LIMB_MAX, gOctorokSkel, gOctorokFloatAnim);

    Gfx* gfxPtr = POLY_OPA_DISP;
    gSPDisplayList(&gfxPtr[0], gSetupDLs[SETUPDL_25]);
    gSPSegment(&gfxPtr[1], 0x08, (uintptr_t)gActorSetupOpaDL);
    POLY_OPA_DISP = &gfxPtr[2];
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawPeahat() {
    SETUP_DRAW(OBJECT_PH_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    SETUP_SKEL(OBJECT_PH_LIMB_MAX, object_ph_Skel_001C80, object_ph_Anim_0009C4);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawPirate() {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gFighterPirateEyeOpenTex);
    SETUP_DRAW(KAIZOKU_LIMB_MAX);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -2000.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(KAIZOKU_LIMB_MAX, gFighterPirateSkel, gFighterPirateFightingIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, EnKaizoku_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawPoe() {
    SETUP_DRAW(POE_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.0075f, 0.0075f, 0.0075f, MTXMODE_APPLY);
    Matrix_Translate(0, -5000.0f, 0, MTXMODE_APPLY);
    SETUP_SKEL(POE_LIMB_MAX, gPoeSkel, gPoeFloatAnim);

    Gfx* gfx = POLY_OPA_DISP;
    gSPDisplayList(&gfx[0], gSetupDLs[SETUPDL_25]);
    gDPSetEnvColor(&gfx[1], 255, 255, 255, 255);
    gSPSegment(&gfx[2], 0x08, (uintptr_t)gActorSetupOpaDL);
    gfx = SkelAnime_Draw(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL, &gfx[3]);
    POLY_OPA_DISP = gfx;

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawRealBombchu() {
    SETUP_DRAW(REAL_BOMBCHU_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL60_XluNoCD(gPlayState->state.gfxCtx);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);
    Matrix_Translate(0, -1500.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(REAL_BOMBCHU_LIMB_MAX, gRealBombchuSkel, gRealBombchuRunAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                          DrawEnRealBombchu_PostLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 6.0f, 6.0f, 6.0f });
}

extern void DrawRedead() {
    static u32 animUpdate = 0;
    static uint32_t rdAnimID = 0;
    static AnimationHeader* currentAnim = (AnimationHeader*)gGibdoRedeadIdleAnim;
    static std::vector<AnimationHeader*> rdAnims = {
        (AnimationHeader*)gGibdoRedeadSquattingDanceAnim,
        (AnimationHeader*)gGibdoRedeadClappingDanceAnim,
        (AnimationHeader*)gGibdoRedeadPirouetteAnim,
    };
    SETUP_DRAW(REDEAD_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL60_XluNoCD(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -2900.0f, 0, MTXMODE_APPLY);

    if (!initialized) {
        initialized = true;
        SkelAnime_InitFlex(gPlayState, &skelAnime, (FlexSkeletonHeader*)&gRedeadSkel,
                           (AnimationHeader*)gGibdoRedeadPirouetteAnim, jointTable, morphTable, REDEAD_LIMB_MAX);
    }

    if (gPlayState != NULL && lastUpdate != gPlayState->state.frames) {
        if (EnRd_ShouldNotDance(gPlayState)) {
            currentAnim = (AnimationHeader*)gGibdoRedeadIdleAnim;
            Animation_MorphToLoop(&skelAnime, currentAnim, -6.0f);
        } else if (animUpdate != gPlayState->state.frames && animUpdate <= gPlayState->state.frames - 35) {
            animUpdate = gPlayState->state.frames;
            currentAnim = rdAnims[rdAnimID];
            if (rdAnimID >= rdAnims.size() - 1) {
                rdAnimID = 0;
            } else {
                rdAnimID++;
            }
            Animation_MorphToLoop(&skelAnime, currentAnim, -6.0f);
        }
        lastUpdate = gPlayState->state.frames;
        SkelAnime_Update(&skelAnime);
    }

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)gActorSetupOpaDL);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawShellBlade() {
    SETUP_DRAW(OBJECT_SB_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.007f, 0.007f, 0.007f, MTXMODE_APPLY);
    Matrix_Translate(0, -3500.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_SB_LIMB_MAX, object_sb_Skel_002BF0, object_sb_Anim_000194);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawSkullfish() {
    SETUP_DRAW(PR_2_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(PR_2_LIMB_MAX, gSkullFishSkel, gSkullFishSwimAnim);

    gDPPipeSync(POLY_OPA_DISP++);
    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 255, 255, 255, 255);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 5.0f, 5.0f, 5.0f });
}

extern void DrawSkulltula() {
    SETUP_DRAW(OBJECT_ST_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.03f, 0.03f, 0.03f, MTXMODE_APPLY);
    SETUP_SKEL(OBJECT_ST_LIMB_MAX, object_st_Skel_005298, object_st_Anim_000304);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 5.0f, 5.0f, 5.0f });
}

extern void DrawSnapper() {
    SETUP_DRAW(SNAPPER_LIMB_MAX);
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gSnapperEyeOpenTex);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3100.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(SNAPPER_LIMB_MAX, gSnapperSkel, gSnapperIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawStalchild() {
    SETUP_DRAW(STALCHILD_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3200, 0, MTXMODE_APPLY);
    SETUP_SKEL(STALCHILD_LIMB_MAX, gStalchildSkel, gStalchildIdleAnim);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, DrawEnSkb_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawTakkuri() {
    SETUP_DRAW(TAKKURI_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(TAKKURI_LIMB_MAX, gTakkuriSkel, gTakkuriFlyAnim);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawTektite() {
    static TexturePtr D_80896B24[2][3] = {
        { (TexturePtr*)&object_tite_Tex_001300, (TexturePtr*)&object_tite_Tex_001700,
          (TexturePtr*)&object_tite_Tex_001900 },
        { (TexturePtr*)&object_tite_Tex_001B00, (TexturePtr*)&object_tite_Tex_001F00,
          (TexturePtr*)&object_tite_Tex_002100 },
    };
    SETUP_DRAW(OBJECT_TITE_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -2900.0f, 0, MTXMODE_APPLY);
    SETUP_SKEL(OBJECT_TITE_LIMB_MAX, object_tite_Skel_003A20, object_tite_Anim_0012E4);

    Gfx* gfx = POLY_OPA_DISP;

    gSPDisplayList(&gfx[0], gSetupDLs[SETUPDL_25]);

    gSPSegment(&gfx[1], 0x08, (uintptr_t)D_80896B24[0][0]);
    gSPSegment(&gfx[2], 0x09, (uintptr_t)D_80896B24[0][1]);
    gSPSegment(&gfx[3], 0x0A, (uintptr_t)D_80896B24[0][2]);

    POLY_OPA_DISP = &gfx[4];

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawWallmaster() {
    SETUP_DRAW(WALLMASTER_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3500.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(WALLMASTER_LIMB_MAX, gWallmasterSkel, gWallmasterIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawWart() {
    SETUP_DRAW(WART_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(WART_LIMB_MAX, gWartSkel, gWartIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    POLY_OPA_DISP = Play_SetFog(gPlayState, POLY_OPA_DISP);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

extern void DrawWizrobe() {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gWizrobeEyeTex);
    SETUP_DRAW(WIZROBE_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Translate(0.0f, -20.0f, 0.0f, MTXMODE_APPLY);
    Matrix_Scale(0.006f, 0.006f, 0.006f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(WIZROBE_LIMB_MAX, gWizrobeSkel, gWizrobeIdleAnim);

    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gDPSetEnvColor(POLY_OPA_DISP++, 255, 255, 255, 255);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 15.0f, 15.0f, 15.0f });
}

extern void DrawWolfos() {
    SETUP_DRAW(WOLFOS_NORMAL_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    Matrix_Translate(0, -3000.0f, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(WOLFOS_NORMAL_LIMB_MAX, gWolfosNormalSkel, gWolfosWaitAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)&gWolfosNormalEyeOpenTex);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 155, 155, 155 }, { 10.0f, 10.0f, 10.0f });
}

// Boss Souls
extern void DrawGoht() {
    SETUP_DRAW(GOHT_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Translate(0.0f, -20.0f, 0.0f, MTXMODE_APPLY);
    Matrix_Scale(0.005f, 0.005f, 0.005f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(GOHT_LIMB_MAX, gGohtSkel, gGohtRunAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)gGohtMetalPlateWithCirclePatternTex);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 10, 138, 46 }, { 30.0f, 30.0f, 30.0f });
}

extern void DrawGyorg() {
    SETUP_DRAW(GYORG_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Translate(0.0f, -20.0f, 0.0f, MTXMODE_APPLY);
    Matrix_Scale(0.05f, 0.05f, 0.05f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(GYORG_LIMB_MAX, gGyorgSkel, gGyorgGentleSwimmingAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 19, 99, 165 }, { 3.0f, 3.0f, 3.0f });
}

extern void DrawOdolwa() {
    SETUP_DRAW(ODOLWA_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Matrix_Translate(0.0f, -20.0f, 0.0f, MTXMODE_APPLY);
    Matrix_Scale(0.005f, 0.005f, 0.005f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(ODOLWA_LIMB_MAX, gOdolwaSkel, gOdolwaReadyAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 145, 20, 133 }, { 25.0f, 25.0f, 25.0f });
}

extern void DrawTwinmold() {
    SETUP_DRAW(TWINMOLD_HEAD_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(0.06f, 0.06f, 0.06f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(TWINMOLD_HEAD_LIMB_MAX, gTwinmoldHeadSkel, gTwinmoldHeadFlyAnim);

    Mtx* mtxHead = (Mtx*)GRAPH_ALLOC(gPlayState->state.gfxCtx, 23 * sizeof(Mtx));
    gSPSegment(POLY_OPA_DISP++, 0x0D, (uintptr_t)mtxHead);
    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)gTwinmoldBlueSkinTex);
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 168, 180, 20 }, { 3.0f, 3.0f, 3.0f });
}

extern void DrawMajora() {
    SETUP_DRAW(MAJORAS_MASK_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Matrix_Scale(0.05f, 0.05f, 0.05f, MTXMODE_APPLY);
    Matrix_ReplaceRotation(&gPlayState->billboardMtxF);
    SETUP_SKEL(MAJORAS_MASK_LIMB_MAX, gMajorasMaskSkel, gMajorasMaskFloatingAnim);

    gSPSegment(POLY_OPA_DISP++, 8, (uintptr_t)gMajorasMaskWithNormalEyesTex);
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gMajorasMaskTentacleMaterialDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 232, 128, 21 }, { 3.0f, 3.0f, 3.0f });
}

// Other Actors
extern void DrawMinifrog(RandoItemId randoItemId, Actor* actor) {
    SETUP_DRAW(FROG_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Translate(0.0f, -20.0f, 0.0f, MTXMODE_APPLY);
    Matrix_Scale(0.03f, 0.03f, 0.03f, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(FROG_LIMB_MAX, gFrogSkel, gFrogIdleAnim);
    Color_RGBA8 envColor = { 200, 170, 0, 255 }; // FROG_YELLOW

    switch (randoItemId) {
        case RI_FROG_BLUE:
            envColor = { 120, 130, 230, 255 };
            break;
        case RI_FROG_CYAN:
            envColor = { 0, 170, 200, 255 };
            break;
        case RI_FROG_PINK:
            envColor = { 210, 120, 100, 255 };
            break;
        case RI_FROG_WHITE:
            envColor = { 190, 190, 190, 255 };
            break;
        default: // Keeps the FROG_YELLOW default above.
            break;
    }

    gDPSetEnvColor(POLY_OPA_DISP++, envColor.r, envColor.g, envColor.b, envColor.a);

    Mtx* mtxHead = (Mtx*)GRAPH_ALLOC(gPlayState->state.gfxCtx, 23 * sizeof(Mtx));
    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)gFrogIrisOpenTex);
    gSPSegment(POLY_OPA_DISP++, 0x09, (uintptr_t)gFrogIrisOpenTex);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, FROG_LIMB_MAX,
                          EnMinifrog_OverrideLimbDraw, EnMinifrogPostLimbDraw, actor);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

extern void DrawClock(RandoItemId randoItemId, Actor* actor) {
    OPEN_DISPS(gPlayState->state.gfxCtx);

    ObjTokeidai* clockActor = (ObjTokeidai*)actor;
    static u32 lastUpdate = 0;
    static f32 yTranslation = 0;
    static f32 xRotation = 0;
    static int16_t minuteRingOrExteriorGearRotation = 0;
    static f32 clockFaceZTranslation = 0;
    static int16_t clockFaceRotation = 0;
    static int16_t sunMoonPanelRotation = 0;

    switch (randoItemId) {
        case RI_TIME_DAY_1:
        case RI_TIME_DAY_2:
        case RI_TIME_DAY_3:
            clockFaceRotation = 0xC000;
            sunMoonPanelRotation = 0;
            break;
        case RI_TIME_NIGHT_1:
        case RI_TIME_NIGHT_2:
        case RI_TIME_NIGHT_3:
            clockFaceRotation = 0;
            sunMoonPanelRotation = 0x8000;
            break;
        case RI_TIME_PROGRESSIVE:
            clockFaceRotation = gSaveContext.save.isNight ? 0 : 0xC000;
            sunMoonPanelRotation = gSaveContext.save.isNight ? 0x8000 : 0;
            break;
        default: // Leaves the rotations at whatever the clock actor last set them to.
            break;
    }

    if (clockActor != nullptr && clockActor->actor.id == ACTOR_OBJ_TOKEIDAI) {
        clockActor->clockTime = gSaveContext.save.time;

        if (gPlayState != NULL && lastUpdate != gPlayState->state.frames) {
            lastUpdate = gPlayState->state.frames;
            ObjTokeidai_RotateOnMinuteChange(clockActor, true);
            ObjTokeidai_RotateOnHourChange(clockActor, gPlayState);
            yTranslation = clockActor->yTranslation;
            xRotation = clockActor->xRotation;
            minuteRingOrExteriorGearRotation = clockActor->minuteRingOrExteriorGearRotation;
            clockFaceZTranslation = clockActor->clockFaceZTranslation;
            clockFaceRotation = clockActor->clockFaceRotation;
            sunMoonPanelRotation = clockActor->sunMoonPanelRotation;
        }
    }

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Translate(0.0f, yTranslation, 0.0f, MTXMODE_APPLY);
    Matrix_Scale(0.015f, 0.015f, 0.015f, MTXMODE_APPLY);
    Matrix_Translate(0.0f, 0.0f, -1791.0f, MTXMODE_APPLY);
    Matrix_RotateXS(-xRotation, MTXMODE_APPLY);
    Matrix_Translate(0.0f, 0.0f, 1791.0f, MTXMODE_APPLY);

    Matrix_Push();
    Matrix_RotateZS(-minuteRingOrExteriorGearRotation, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gClockTowerMinuteRingDL);
    Matrix_Pop();

    Matrix_Translate(0.0f, 0.0f, clockFaceZTranslation, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gClockTowerClockCenterAndHandDL);

    Matrix_RotateZS(-clockFaceRotation * 2, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gClockTowerClockFaceDL);

    Matrix_Translate(0.0f, -1112.0f, -19.6f, MTXMODE_APPLY);
    Matrix_RotateYS(sunMoonPanelRotation, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gClockTowerSunAndMoonPanelDL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void Shared_TransformLimbDraw(PlayState* play, s32 limbIndex, Actor* thisx) {
    // Even if this does nothing, it must exist, as TransformLimbDrawOpa is not null checked before invocation.
    // Used for any NPC soul that needs it.
}

extern void DrawAnju() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 1200.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gAnju1EyeComfortTex);
    static uintptr_t mouthTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gAnju1MouthHappyTex);
    SETUP_DRAW(ANJU1_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(ANJU1_LIMB_MAX, gAnju1Skel, gAnju1IdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, mouthTexture);

    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawAnjusGrandma() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 1200.0f;
    SETUP_DRAW(NB_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(NB_LIMB_MAX, gNbSkel, gNbIdleAnim);

    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnGinkoMan_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == OBJECT_BOJ_LIMB_0F) {
        *dList = (Gfx*)object_boj_DL_00B1D8;
    }
    return false;
}

extern void DrawBankTeller() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 1200.0f;
    SETUP_DRAW(OBJECT_BOJ_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_BOJ_LIMB_MAX, object_boj_Skel_00C240, object_boj_Anim_0043F0);

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 50, 80, 0, 0));
    gSPSegment(POLY_OPA_DISP++, 0x09, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 50, 80, 0, 0));
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnGinkoMan_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawBeanSeller() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 1200.0f;
    SETUP_DRAW(BEAN_SALESMAN_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BEAN_SALESMAN_LIMB_MAX, gBeanSalesmanSkel, gBeanSalesmanEatingAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawBeavers() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 1200.0f;
    SETUP_DRAW(BEAVER_OLDER_BROTHER_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BEAVER_OLDER_BROTHER_LIMB_MAX, gBeaverOlderBrotherSkel, gBeaverIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnBaba_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == BOMB_SHOP_LADY_LIMB_BAG) {
        *dList = NULL;
    }
    return false;
}

extern void DrawBombShopLady() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 1200.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBombShopLadyEyeTex);
    SETUP_DRAW(BOMB_SHOP_LADY_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BOMB_SHOP_LADY_LIMB_MAX, gBombShopLadySkel, gBombShopLadyIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                                   EnBaba_OverrideLimbDraw, NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 Shared_BombersOverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == OBJECT_CS_LIMB_0F || limbIndex == OBJECT_CS_LIMB_13 || limbIndex == OBJECT_CS_LIMB_14) {
        *dList = NULL;
    }
    return false;
}

void DrawBomberGeneric(uintptr_t shirtTexture, uintptr_t bandanaTexture) {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBomberEyeOpenTex);
    SETUP_DRAW(OBJECT_CS_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(OBJECT_CS_LIMB_MAX, gBomberSkel, gBomberIdleAnim);
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, shirtTexture);
    gSPSegment(POLY_OPA_DISP++, 0x0A, bandanaTexture);
    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          Shared_BombersOverrideLimbDraw, NULL, NULL);
    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

extern void DrawBombers() {
    static uintptr_t jimShirtTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBomberNumber1Tex);
    static uintptr_t jimBandanaTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBomberJimRedBandanaDL);
    static uintptr_t guardShirtTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBomberWhiteShirtBackTex);
    static Gfx guardSetPrimColorDL[] = {
        gsDPSetPrimColor(0, 0xFF, 198, 140, 0, 255),
        gsSPEndDisplayList(),
    };
    static uintptr_t guardBandanaTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)&guardSetPrimColorDL);
    static uintptr_t blueShirtTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBomberNumber2Tex);
    static uintptr_t blueBandanaTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBomberBlueBandanaDL);
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 1200.0f;
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);

    // Each bomber uses the same skeleton and animation, but different textures.
    // Jim in front
    Matrix_Push();
    Matrix_Translate(0, 0, 700.0f, MTXMODE_APPLY);
    Matrix_RotateYS(0, MTXMODE_APPLY);
    DrawBomberGeneric(jimShirtTexture, jimBandanaTexture);
    Matrix_Pop();
    // Guard to the right
    Matrix_Push();
    Matrix_Translate(606.0f, 0, -350.0f, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(120.0f), MTXMODE_APPLY);
    DrawBomberGeneric(guardShirtTexture, guardBandanaTexture);
    Matrix_Pop();
    // Blue hat to the left
    Matrix_Push();
    Matrix_Translate(-606.0f, 0, -350.0f, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(-120.0f), MTXMODE_APPLY);
    DrawBomberGeneric(blueShirtTexture, blueBandanaTexture);
    Matrix_Pop();

    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawButterflies() {
    f32 scale = 0.025f;
    f32 yTrans = -500.0f;
    f32 flameScale = 4.0f;
    SETUP_DRAW(BUTTERFLY_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_SKEL(BUTTERFLY_LIMB_MAX, gameplay_field_keep_Skel_002FA0, gameplay_field_keep_Anim_001D20);

    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 0, 255, 0 }, { flameScale, flameScale, flameScale });
}

extern void DrawCarpenter() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(OBJECT_TORYO_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_TORYO_LIMB_MAX, object_toryo_Skel_007150, object_toryo_Anim_000E50);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnPoComposer_Flat_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot,
                                       Actor* thisx) {
    if (limbIndex == POE_COMPOSER_LIMB_LANTERN) {
        *dList = NULL;
    } else if (limbIndex == POE_COMPOSER_LIMB_HEAD) {
        *dList = (Gfx*)gPoeComposerFlatHeadDL;
    }
    return false;
}

extern void DrawComposerFlat() {
    uintptr_t clothingColor1 = (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 80, 110, 90, 255);
    uintptr_t clothingColor2 = (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 100, 90, 100, 255);
    f32 scale = 0.008f;
    f32 yTrans = -2600.0f;
    f32 flameScale = 12.0f;
    SETUP_DRAW(POE_COMPOSER_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(POE_COMPOSER_LIMB_MAX, gPoeComposerSkel, gPoeComposerIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 255, 255, 210, 0));
    gSPSegment(POLY_OPA_DISP++, 0x0A, clothingColor1);
    gSPSegment(POLY_OPA_DISP++, 0x0B, clothingColor2);
    gSPSegment(POLY_OPA_DISP++, 0x0C, (uintptr_t)gActorSetupOpaDL);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnPoComposer_Flat_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 0, 255, 0 }, { flameScale, flameScale, flameScale });
}

s32 EnPoComposer_Sharp_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot,
                                        Actor* thisx) {
    if (limbIndex == POE_COMPOSER_LIMB_LANTERN) {
        *dList = NULL;
    }
    return false;
}

extern void DrawComposerSharp() {
    uintptr_t clothingColor1 = (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 75, 20, 25, 255);
    uintptr_t clothingColor2 = (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 90, 85, 50, 255);
    f32 scale = 0.008f;
    f32 yTrans = -2600.0f;
    f32 flameScale = 12.0f;
    SETUP_DRAW(POE_COMPOSER_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(POE_COMPOSER_LIMB_MAX, gPoeComposerSkel, gPoeComposerIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 255, 255, 210, 0));
    gSPSegment(POLY_OPA_DISP++, 0x0A, clothingColor1);
    gSPSegment(POLY_OPA_DISP++, 0x0B, clothingColor2);
    gSPSegment(POLY_OPA_DISP++, 0x0C, (uintptr_t)gActorSetupOpaDL);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnPoComposer_Sharp_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawEnLight({ 0, 255, 0 }, { flameScale, flameScale, flameScale });
}

extern void DrawCow() {
    f32 scale = 0.006f;
    f32 yTrans = -5400.0f;
    f32 flameScale = 18.0f;
    SETUP_DRAW(COW_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(COW_LIMB_MAX, gCowSkel, gCowChewAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 2400.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawCremia() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t mouthTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gCremiaMouthSlightSmileTex);
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gCremiaEyeHappyTex);
    SETUP_DRAW(CREMIA_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(CREMIA_LIMB_MAX, gCremiaSkel, gCremiaIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x09, mouthTexture);
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawCucco() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(NIW_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(NIW_LIMB_MAX, gNiwSkel, gNiwIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnFsn_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == FSN_LIMB_TOUPEE) {
        *dList = NULL;
    }
    return false;
}

void EnFsn_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, Actor* thisx) {
    if (limbIndex == FSN_LIMB_HEAD) {
        OPEN_DISPS(play->state.gfxCtx);
        gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gFsnGlassesFrameDL);
        gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gFsnGlassesLensesDL);
        CLOSE_DISPS(play->state.gfxCtx);
    }
}

extern void DrawCuriosityShopMan() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gFsnEyeOpenTex);
    SETUP_DRAW(FSN_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(FSN_LIMB_MAX, gFsnSkel, gFsnIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnFsn_OverrideLimbDraw, EnFsn_PostLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawDampe() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_tk_Tex_004390);
    SETUP_DRAW(OBJECT_TK_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_TK_LIMB_MAX, object_tk_Skel_00B9E8, object_tk_Anim_0030A4);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawDarmani() {
    f32 scale = 0.01f;
    f32 yTrans = -4000.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 2000.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_gg_Tex_009260);
    SETUP_DRAW(OBJECT_GG_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_GG_LIMB_MAX, object_gg_Skel_00F6C0, object_gg_Anim_00F578);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);

    Matrix_Push();
    Matrix_Translate(0, flameOffset, 0, MTXMODE_APPLY);
    DrawEnLight({ 0, 255, 0 }, { flameScale, flameScale, flameScale });
    Matrix_Pop();
}

s32 EnDno_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == DEKU_BUTLER_LIMB_PARASOL_HANDLE || limbIndex == DEKU_BUTLER_LIMB_PARASOL_UPPER_PETALS ||
        limbIndex == DEKU_BUTLER_LIMB_PARASOL_LOWER_PETALS || limbIndex == DEKU_BUTLER_LIMB_PARASOL_MIDDLE_PETALS) {
        *dList = NULL;
    }
    return false;
}

extern void DrawDekuButler() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(DEKU_BUTLER_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(DEKU_BUTLER_LIMB_MAX, gDekuButlerSkel, gDekuButlerIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnDno_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawDekuKing() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(DEKU_KING_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(DEKU_KING_LIMB_MAX, gDekuKingSkel, gDekuKingIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawDekuPrincess() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gDekuPrincessEyeOpenTex);
    SETUP_DRAW(DEKU_PRINCESS_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(DEKU_PRINCESS_LIMB_MAX, gDekuPrincessSkel, gDekuPrincessIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawDekus() {
    f32 scale = 0.01f;
    f32 yTrans = -2200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gDekuPalaceGuardEyeOpenTex);
    SETUP_DRAW(DEKU_PALACE_GUARD_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_SKEL(DEKU_PALACE_GUARD_LIMB_MAX, gDekuPalaceGuardSkel, gDekuPalaceGuardWaitAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawDog() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(DOG_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(DOG_LIMB_MAX, gDogSkel, gDogWalkAnim);

    gDPSetEnvColor(POLY_OPA_DISP++, 255, 255, 255, 0);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawEvan() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gEvanEyeOpenTex);
    SETUP_DRAW(EVAN_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(EVAN_LIMB_MAX, gEvanSkel, gEvanTalkHandsOnHipsAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawFisherman() {
    f32 scale = 0.009f;
    f32 yTrans = -3600.0f;
    f32 flameScale = 11.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_tsn_Tex_0073B8);
    SETUP_DRAW(OBJECT_TSN_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_TSN_LIMB_MAX, object_tsn_Skel_008AB8, object_tsn_Anim_0092FC);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1600.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawFrog() {
    f32 scale = 0.015f;
    f32 yTrans = -2200.0f;
    f32 flameScale = 6.0f;
    static Color_RGBA8 envColor = { 200, 170, 0, 255 };
    static uintptr_t eyeTexture = (uintptr_t)gFrogIrisOpenTex;
    SETUP_DRAW(FROG_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(FROG_LIMB_MAX, gFrogSkel, gFrogIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);
    gDPSetEnvColor(POLY_OPA_DISP++, envColor.r, envColor.g, envColor.b, envColor.a);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 800.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnKbt_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == OBJECT_KBT_LIMB_0E) {
        *dList = NULL;
    }
    return false;
}

void DrawZubora() {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_kbt_Tex_00B5B8);
    static uintptr_t mouthTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_kbt_Tex_00A5B8);
    SETUP_DRAW(OBJECT_KBT_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(OBJECT_KBT_LIMB_MAX, object_kbt_Skel_00DEE8, object_kbt_Anim_000670);
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, mouthTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnKbt_OverrideLimbDraw, NULL, NULL);
    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

s32 EnKgy_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == OBJECT_KGY_LIMB_11 || limbIndex == OBJECT_KGY_LIMB_10) {
        *dList = NULL;
    }
    return false;
}

void DrawGabora() {
    SETUP_DRAW(OBJECT_KGY_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(OBJECT_KGY_LIMB_MAX, object_kgy_Skel_00F910, object_kgy_Anim_004B98);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnKgy_OverrideLimbDraw, NULL, NULL);
    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

extern void DrawGaboraAndZubora() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 12.0f;
    f32 flameOffset = 800.0f;
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);

    Matrix_Push();
    Matrix_Scale(0.6f, 0.6f, 0.6f, MTXMODE_APPLY);
    Matrix_Translate(0, 0, -1000.0f, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(90.0f), MTXMODE_APPLY);
    DrawGabora();
    Matrix_Pop();

    Matrix_Push();
    Matrix_Translate(0, 0, 1000.0f, MTXMODE_APPLY);
    DrawZubora();
    Matrix_Pop();
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

// Clothing colors on the two Gorman brothers depend on the step used in an animated material. Without an appropriate
// way to smuggle information through the skeleton, this seems like a better alternative to duplicating the contents of
// this function for each brother.
s32 EnIn_OverrideLimbDraw(PlayState* play, s32 limbIndex, u32 animStep) {
    static uintptr_t unkTexture1 = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_in_Tex_0035E0);
    static uintptr_t unkTexture2 = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_in_Tex_003520);
    static AnimatedMaterial* gormanAnim =
        (AnimatedMaterial*)Lib_SegmentedToVirtual((TexturePtr)object_in_Matanimheader_001C30);
    OPEN_DISPS(play->state.gfxCtx);

    if (limbIndex == OBJECT_IN_LIMB_10) {
        gSPSegment(POLY_OPA_DISP++, 0x08, unkTexture1);
        gSPSegment(POLY_OPA_DISP++, 0x09, unkTexture2);
    } else {
        AnimatedMat_DrawStep(play, gormanAnim, animStep);
    }

    CLOSE_DISPS(play->state.gfxCtx);
    return false;
}

s32 EnIn_YellowShirtOverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot,
                                     Actor* thisx) {
    return EnIn_OverrideLimbDraw(play, limbIndex, 0);
}

s32 EnIn_BlueShirtOverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    return EnIn_OverrideLimbDraw(play, limbIndex, 1);
}

extern void DrawGormanBros() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 12.0f;
    SETUP_DRAW(OBJECT_IN_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_IN_LIMB_MAX, object_in_Skel_014EA8, object_in_Anim_015918);

    gDPPipeSync(POLY_OPA_DISP++);
    Matrix_Push();
    Matrix_Translate(1100.0f, 0, 0, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(90.0f), MTXMODE_APPLY);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnIn_YellowShirtOverrideLimbDraw, NULL, NULL);
    Matrix_Pop();

    gDPPipeSync(POLY_OPA_DISP++);
    Matrix_Push();
    Matrix_Translate(-1100.0f, 0, 0, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(-90.0f), MTXMODE_APPLY);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnIn_BlueShirtOverrideLimbDraw, NULL, NULL);
    Matrix_Pop();

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawGorman() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_in2_Tex_0054A8);
    SETUP_DRAW(OBJECT_IN2_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_IN2_LIMB_MAX, object_in2_Skel_0078B0, object_in2_Anim_00C03C);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawGoronElder() {
    f32 scale = 0.008f;
    f32 yTrans = -4000.0f;
    f32 flameScale = 12.0f;
    f32 flameOffset = 1600.0f;
    SETUP_DRAW(GORON_ELDER_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(GORON_ELDER_LIMB_MAX, gGoronElderSkel, gGoronElderIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnGk_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == OBJECT_GK_LIMB_10) {
        Matrix_Translate(CVarGetFloat(CVAR_COSMETIC("Silly.GoronNeckLength"), 0.0f), 0.0f, 0.0f, MTXMODE_APPLY);
    }
    return false;
}

extern void DrawGoronEldersSon() {
    f32 scale = 0.007f;
    f32 yTrans = -2400.0f - 2000.0f;
    f32 flameScale = 14.0f;
    f32 flameOffset = 1800.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_gk_Tex_00F720);
    SETUP_DRAW(OBJECT_GK_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_GK_LIMB_MAX, object_gk_Skel_0079C0, object_gk_Anim_00787C);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                                   EnGk_OverrideLimbDraw, NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

void EnGo_TransfromLimbDraw(PlayState* play, s32 limbIndex, Actor* thisx) {
    if (limbIndex == GORON_LIMB_HEAD) {
        Matrix_Translate(CVarGetFloat(CVAR_COSMETIC("Silly.GoronNeckLength"), 0), 0, 0, MTXMODE_APPLY);
    }
}

extern void DrawGoron() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gGoronEyeOpenTex);
    SETUP_DRAW(GORON_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(GORON_LIMB_MAX, gGoronSkel, gGoronStandingIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, EnGo_TransfromLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnHs_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == HS_LIMB_HIDDEN_HAIR) {
        *dList = NULL;
    }
    return false;
}

extern void DrawGrog() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(OBJECT_HS_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_HS_LIMB_MAX, gHsSkel, gHsIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnHs_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawGuruGuru() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gGuruGuruEyeClosedTex);
    static uintptr_t mouthTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gGuruGuruMouthOpenTex);
    SETUP_DRAW(GURU_GURU_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(GURU_GURU_LIMB_MAX, gGuruGuruSkel, gGuruGuruPlayStillAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, SEGMENTED_TO_K0(eyeTexture));
    gSPSegment(POLY_OPA_DISP++, 0x09, SEGMENTED_TO_K0(mouthTexture));
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawHoneyAndDarling() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(HONEY_AND_DARLING_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(HONEY_AND_DARLING_LIMB_MAX, gHoneyAndDarlingSkel, gHoneyAndDarlingIdleAnim);

    gDPPipeSync(POLY_OPA_DISP++);
    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 0, 50, 160, 0));
    gSPSegment(POLY_OPA_DISP++, 0x09, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 255, 255, 255, 0));

    Matrix_Push();
    Matrix_RotateYS(DEG_TO_BINANG(90.0f), MTXMODE_APPLY);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    Matrix_Pop();

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawKaeporaGaebora() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gOwlEyeOpenTex);
    SETUP_DRAW(OWL_PERCHING_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OWL_PERCHING_LIMB_MAX, gOwlPerchingSkel, gOwlPerchAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawKafei() {
    f32 scale = 0.01f;
    f32 yTrans = -2400.0f - 2000.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 2600.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gKafeiEyesOpenTex);
    static uintptr_t mouthTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gKafeiMouthClosedTex);
    static Vec3s sPlayerSkeletonBaseTransl = { -57, 3377, 0 };
    // Modification to the SETUP_DRAW macro, as Kafei is different from other NPCs.
    static bool initialized = false;
    static SkelAnime skelAnime;
    static SkelAnime skelAnimeUpper;
    static u8 jointTable[PLAYER_LIMB_BUF_SIZE];
    static u8 morphTable[PLAYER_LIMB_BUF_SIZE];
    static u8 jointTableUpper[PLAYER_LIMB_BUF_SIZE];
    static u8 morphTableUpper[PLAYER_LIMB_BUF_SIZE];
    static u32 lastUpdate = 0;
    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    // Modification to the SETUP_FLEX_SKEL macro, as Kafei uses Player skeleton functions.
    if (!initialized) {
        initialized = true;
        SkelAnime_InitPlayer(gPlayState, &skelAnime, (FlexSkeletonHeader*)&gKafeiSkel,
                             (PlayerAnimationHeader*)&gPlayerAnim_link_normal_wait_free, 1 | 8, jointTable, morphTable,
                             KAFEI_LIMB_MAX);
        skelAnime.baseTransl = sPlayerSkeletonBaseTransl;
        SkelAnime_InitPlayer(gPlayState, &skelAnimeUpper, (FlexSkeletonHeader*)&gKafeiSkel,
                             (PlayerAnimationHeader*)&gPlayerAnim_link_normal_wait_free, 1 | 8, jointTableUpper,
                             morphTableUpper, KAFEI_LIMB_MAX);
        skelAnimeUpper.baseTransl = sPlayerSkeletonBaseTransl;
    }
    if (gPlayState != NULL && lastUpdate != gPlayState->state.frames) {
        lastUpdate = gPlayState->state.frames;
        // Instead of SkelAnime_Update(), because Kafei.
        PlayerAnimation_Update(gPlayState, &skelAnime);
    }

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, mouthTexture);
    SkelAnime_DrawFlexLod(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL,
                          0);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawKamaro() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(YB_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    // Unravelled SETUP_FLEX_SKEL to play animation properly.
    if (!initialized) {
        initialized = true;
        SkelAnime_InitFlex(gPlayState, &skelAnime, (FlexSkeletonHeader*)&gYbSkel,
                           (AnimationHeader*)&object_yb_Anim_000200, (Vec3s*)((uintptr_t)jointTable & ~0xF),
                           (Vec3s*)((uintptr_t)morphTable & ~0xF), YB_LIMB_MAX);
        Animation_PlayLoop(&skelAnime, (AnimationHeader*)&object_yb_Anim_000200);
        PlayerAnimation_Change(gPlayState, &skelAnime, (PlayerAnimationHeader*)&gPlayerAnim_link_normal_wait_free, 1.0f,
                               1.0f, Animation_GetLastFrame((PlayerAnimationHeader*)&gPlayerAnim_link_normal_wait_free),
                               ANIMMODE_LOOP, 0.0f);
    }
    if (gPlayState != 0 && lastUpdate != gPlayState->state.frames) {
        lastUpdate = gPlayState->state.frames;
        PlayerAnimation_Update(gPlayState, &skelAnime);
    }

    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawKeaton() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(KEATON_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(KEATON_LIMB_MAX, gKeatonSkel, gKeatonIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawKotake() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gKotakeEyeOpenTex);
    SETUP_DRAW(KOTAKE_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(KOTAKE_LIMB_MAX, gKotakeSkel, gKotakeIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawKoume() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gKoumeEyeOpenTex);
    SETUP_DRAW(KOUME_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(KOUME_LIMB_MAX, gKoumeSkel, gKoumeIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawLotteryShopPerson() {
    f32 scale = 0.025f;
    f32 yTrans = -1300.0f;
    f32 flameScale = 4.0f;
    static AnimatedMaterial* lotteryAnim = (AnimatedMaterial*)Lib_SegmentedToVirtual((TexturePtr)gLotteryShopTexAnim);

    AnimatedMat_Draw(gPlayState, lotteryAnim);

    OPEN_DISPS(gPlayState->state.gfxCtx);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);

    Matrix_Push();
    Matrix_RotateYS(DEG_TO_BINANG(180.0f), MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopCylinderDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopBackSignDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopOpenBoxDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopScrollingEffectsDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopRedRupeesDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopGreenRupeesDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopBlueRupeesDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopTargetArrowAndSignDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopScrollingArrowDL);
    gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gLotteryShopMaskDL);
    Matrix_Pop();

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 500.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawLulu() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t mouthTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gLuluMouthClosedTex);
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gLuluEyeOpenTex);
    SETUP_DRAW(LULU_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(LULU_LIMB_MAX, gLuluSkel, gLuluLookDownAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, mouthTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawMadameAroma() {
    f32 scale = 0.01f;
    f32 yTrans = -3600.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(MADAME_AROMA_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(MADAME_AROMA_LIMB_MAX, gMadameAromaSkel, object_al_Anim_00CA28);

    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1600.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnAob01_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gMamamuYanEyeOpenTex);

    if (limbIndex == MAMAMU_YAN_LIMB_HEAD) {
        OPEN_DISPS(gPlayState->state.gfxCtx);

        *dList = (Gfx*)gMamamuYanHeadDL;

        gSPSegment(POLY_OPA_DISP++, 0x0A, eyeTexture);

        CLOSE_DISPS(gPlayState->state.gfxCtx);
    }

    return false;
}

extern void DrawMamamuYan() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(MAMAMU_YAN_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(MAMAMU_YAN_LIMB_MAX, gMamamuYanSkel, gMamamuYanIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 50, 80, 0, 0));
    gSPSegment(POLY_OPA_DISP++, 0x09, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 50, 80, 0, 0));
    gDPPipeSync(POLY_OPA_DISP++);

    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                                   EnAob01_OverrideLimbDraw, NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawMarineResearcher() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(MARINE_RESEARCHER_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(MARINE_RESEARCHER_LIMB_MAX, gMarineResearcherSkel, gMarineResearcherIdleAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnDt_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == OBJECT_DT_LIMB_0E) {
        *dList = NULL;
    }
    return false;
}

extern void DrawMayorDotour() {
    f32 scale = 0.01f;
    f32 yTrans = -2100.0f - 2000.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 2100.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gDotourEyeOpenTex);
    static uintptr_t eyebrowTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gDotourEyebrowMidTex);
    SETUP_DRAW(OBJECT_DT_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Gfx_SetupDL25_Xlu(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_DT_LIMB_MAX, object_dt_Skel_00B0CC, gDotourUprightAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyebrowTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnDt_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawMikau() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t unkTexture1 = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_zog_Tex_024750);
    static uintptr_t unkTexture2 = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_zog_Tex_025F50);
    SETUP_DRAW(OBJECT_ZOG_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_ZOG_LIMB_MAX, object_zog_Skel_029170, object_zog_Anim_008EB8);

    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    gSPSegment(POLY_OPA_DISP++, 0x08, unkTexture1);
    gSPSegment(POLY_OPA_DISP++, 0x09, unkTexture2);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawMonkey() {
    f32 scale = 0.015f;
    f32 yTrans = -2100.0f;
    f32 flameScale = 7.0f;
    static uintptr_t faceTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_mnk_Tex_015020);
    SETUP_DRAW(OBJECT_MNK_2_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_MNK_2_LIMB_MAX, gMonkeySkel, object_mnk_Anim_0105DC);

    gSPSegment(POLY_OPA_DISP++, 0x08, faceTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 900.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawMrBarten() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBartenEyeOpenTex);
    SETUP_DRAW(BARTEN_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BARTEN_LIMB_MAX, gBartenSkel, gBartenIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

void DrawPamela() {
    static uintptr_t unkTexture1 = (uintptr_t)object_pamera_Tex_0066E8;
    static uintptr_t unkTexture2 = (uintptr_t)object_pamera_Tex_0072E8;
    static uintptr_t unkTexture3 = (uintptr_t)object_pamera_Tex_0074E8;
    SETUP_DRAW(PAMELA_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(PAMELA_LIMB_MAX, gPamelaSkel, object_pamera_Anim_0005BC);
    gSPSegment(POLY_OPA_DISP++, 0x08, SEGMENTED_TO_K0(unkTexture1));
    gSPSegment(POLY_OPA_DISP++, 0x09, SEGMENTED_TO_K0(unkTexture2));
    gSPSegment(POLY_OPA_DISP++, 0x0A, SEGMENTED_TO_K0(unkTexture3));
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void EnHgo_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* pos, Actor* thisx) {
    if (limbIndex == PAMELAS_FATHER_HUMAN_LIMB_HEAD) {
        OPEN_DISPS(play->state.gfxCtx);
        gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gPamelasFatherHumanEyebrowsDL);
        CLOSE_DISPS(play->state.gfxCtx);
    }
}

void DrawPamelasFather() {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gPamelasFatherHumanEyeOpenTex);
    SETUP_DRAW(PAMELAS_FATHER_HUMAN_LIMB_MAX);
    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(PAMELAS_FATHER_HUMAN_LIMB_MAX, gPamelasFatherHumanSkel, gPamelasFatherArmsFoldedAnim);
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                          EnHgo_PostLimbDraw, NULL);
    MATRIX_FINALIZE_AND_LOAD(POLY_OPA_DISP++, gPlayState->state.gfxCtx);
    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

extern void DrawPamelaAndFather() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    f32 flameOffset = 1200.0f;

    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);

    Matrix_Push();
    Matrix_Translate(0, 0, -1000.0f, MTXMODE_APPLY);
    DrawPamelasFather();
    Matrix_Pop();

    Matrix_Push();
    Matrix_Translate(0, 0, 1000.0f, MTXMODE_APPLY);
    DrawPamela();
    Matrix_Pop();

    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawPierre() {
    f32 scale = 0.009f;
    f32 yTrans = -3600.0f;
    f32 flameScale = 11.0f;
    f32 flameOffset = 1600.0f;
    SETUP_DRAW(OBJECT_KA_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_KA_LIMB_MAX, object_ka_Skel_0065B0, object_ka_Anim_000214);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnLiftNuts_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if ((limbIndex == BUSINESS_SCRUB_LIMB_RIGHT_HAND_HAT) || (limbIndex == BUSINESS_SCRUB_LIMB_RIGHT_HAND_BAG) ||
        (limbIndex == BUSINESS_SCRUB_LIMB_LEFT_HAND_BAG) || (limbIndex == BUSINESS_SCRUB_LIMB_SCALP) ||
        (limbIndex == BUSINESS_SCRUB_LIMB_HAIR) || (limbIndex == BUSINESS_SCRUB_LIMB_LEFT_HAND_BAG) ||
        (limbIndex == BUSINESS_SCRUB_LIMB_LEFT_ARM_BAG)) {
        *dList = NULL;
    }

    if (limbIndex == BUSINESS_SCRUB_LIMB_EYES) {
        *dList = (Gfx*)gBusinessScrubEyesDL;
    }
    return false;
}

extern void DrawPlaygroundScrub() {
    f32 scale = 0.008f;
    f32 yTrans = -4000.0f;
    f32 flameScale = 12.0f;
    SETUP_DRAW(BUSINESS_SCRUB_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BUSINESS_SCRUB_LIMB_MAX, gBusinessScrubSkel, gBusinessScrubStandingAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnLiftNuts_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1600.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawPostman() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t unkTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_mm_Tex_002950);
    SETUP_DRAW(OBJECT_MM_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_MM_LIMB_MAX, object_mm_Skel_0096E8, object_mm_Anim_002238);

    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    gSPSegment(POLY_OPA_DISP++, 0x08, unkTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawProfessorShikashi() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_bji_Tex_0049F0);
    SETUP_DRAW(SHIKASHI_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(SHIKASHI_LIMB_MAX, gShikashiSkel, object_bji_Anim_000FDC);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawRomani() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)gRomaniEyeHappyTex;
    static uintptr_t mouthTexture = (uintptr_t)gRomaniMouthHappyTex;
    SETUP_DRAW(ROMANI_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(ROMANI_LIMB_MAX, gRomaniSkel, gRomaniIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, SEGMENTED_TO_K0(eyeTexture));
    gSPSegment(POLY_OPA_DISP++, 0x09, SEGMENTED_TO_K0(mouthTexture));
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawRosaSisters() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_rz_Tex_00BC50);
    static AnimatedMaterial* rosaAnim =
        (AnimatedMaterial*)Lib_SegmentedToVirtual((TexturePtr)object_rz_Matanimheader_00D768);
    SETUP_DRAW(OBJECT_RZ_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_RZ_LIMB_MAX, object_rz_Skel_00D8D8, gRosaSistersStandingAnim);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);

    AnimatedMat_DrawStepOpa(gPlayState, rosaAnim, 0);
    Matrix_Push();
    Matrix_Translate(1000.0f, 0, 0, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(90.0f), MTXMODE_APPLY);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    Matrix_Pop();

    AnimatedMat_DrawStepOpa(gPlayState, rosaAnim, 1);
    Matrix_Push();
    Matrix_Translate(-1000.0f, 0, 0, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(-90.0f), MTXMODE_APPLY);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    Matrix_Pop();

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnSuttari_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == OBJECT_BOJ_LIMB_0F) {
        *dList = (Gfx*)object_boj_DL_00AF90;
    }
    return false;
}

extern void DrawSakon() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(OBJECT_BOJ_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_BOJ_LIMB_MAX, object_boj_Skel_00C240, object_boj_Anim_00071C);

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 255, 255, 255, 0));
    gSPSegment(POLY_OPA_DISP++, 0x09, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 55, 55, 255, 0));
    gDPPipeSync(POLY_OPA_DISP++);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                                   EnSuttari_OverrideLimbDraw, NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnScopenuts_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    switch (limbIndex) {
        case BUSINESS_SCRUB_LIMB_RIGHT_HAND_HAT:
        case BUSINESS_SCRUB_LIMB_RIGHT_HAND_BAG:
        case BUSINESS_SCRUB_LIMB_LEFT_HAND_BAG:
            *dList = NULL;
            break;
    }
    return false;
}

extern void DrawScrubSalesman() {
    f32 scale = 0.008f;
    f32 yTrans = -4000.0f;
    f32 flameScale = 12.0f;
    SETUP_DRAW(BUSINESS_SCRUB_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BUSINESS_SCRUB_LIMB_MAX, gBusinessScrubSkel, gBusinessScrubThinkAnim);

    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                                   EnScopenuts_OverrideLimbDraw, NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1600.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawShiro() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(SOLDIER_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(SOLDIER_LIMB_MAX, gSoldierSkel, gSoldierSitAndReachAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawShootingGallerySwamp() {
    f32 scale = 0.007f;
    f32 yTrans = -2600.0f - 2000.0f;
    f32 flameScale = 14.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gSwampShootingGalleryManEyeOpenTex);
    SETUP_DRAW(BURLY_GUY_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BURLY_GUY_LIMB_MAX, gBurlyGuySkel, gBurlyGuyChinScratchAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 2000.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnSyatekiMan_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == BURLY_GUY_LIMB_HEAD) {
        *dList = (Gfx*)gTownShootingGalleryManHeadDL;
    }
    return false;
}

extern void DrawShootingGalleryTown() {
    f32 scale = 0.007f;
    f32 yTrans = -2600.0f - 2000.0f;
    f32 flameScale = 14.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gTownShootingGalleryManEyeOpenTex);
    SETUP_DRAW(BURLY_GUY_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BURLY_GUY_LIMB_MAX, gBurlyGuySkel, gBurlyGuyHeadScratchLoopAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x09, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnSyatekiMan_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 2000.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawShopkeeperBomb() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gBombShopkeeperEyeTex);
    SETUP_DRAW(BOMB_SHOPKEEPER_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BOMB_SHOPKEEPER_LIMB_MAX, gBombShopkeeperSkel, gBombShopkeeperSwayAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnSob1_GoronShopkeeper_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot,
                                            Actor* thisx) {
    if (limbIndex == GORON_LIMB_HEAD) {
        Matrix_Translate(CVarGetFloat(CVAR_COSMETIC("Silly.GoronNeckLength"), 0.0f), 0.0f, 0.0f, MTXMODE_APPLY);
    }
    return false;
}

extern void DrawShopkeeperGoron() {
    f32 scale = 0.01f;
    f32 yTrans = -3600.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gGoronEyeOpenTex);
    SETUP_DRAW(GORON_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(GORON_LIMB_MAX, gGoronSkel, gGoronShopkeeperAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnSob1_GoronShopkeeper_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1600.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnOssan_PartTimer_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot,
                                       Actor* thisx) {
    if (limbIndex == ANI_LIMB_HEAD) {
        Matrix_Translate(CVarGetFloat(CVAR_COSMETIC("Silly.GoronNeckLength"), 0.0f), 0.0f, 0.0f, MTXMODE_APPLY);
    }
    return false;
}

extern void DrawShopkeeperPartTimer() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gAniOpenEyeTex);
    SETUP_DRAW(ANI_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(ANI_LIMB_MAX, gAniSkel, gAniStandingNormalAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnOssan_PartTimer_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

Gfx* EnSob1_EndDList(GraphicsContext* gfxCtx) {
    Gfx* gfxHead = (Gfx*)GRAPH_ALLOC(gfxCtx, sizeof(Gfx));
    Gfx* gfx = gfxHead;

    gSPEndDisplayList(gfx++);

    return gfxHead;
}

extern void DrawShopkeeperZora() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gZoraEyeOpenTex);
    SETUP_DRAW(ZORA_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(ZORA_LIMB_MAX, gZoraSkel, gZoraShopkeeperAnim);

    gSPSegment(POLY_OPA_DISP++, 0x0C, (uintptr_t)EnSob1_EndDList(gPlayState->state.gfxCtx));
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawSoldier() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(OBJECT_BAI_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_BAI_LIMB_MAX, object_bai_Skel_007908, object_bai_Anim_0011C0);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnSth_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == STH_LIMB_HEAD) {
        *dList = (Gfx*)gEnSthHeadDL;
    }
    return false;
}

void EnSth_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, Actor* thisx) {
    if (limbIndex == STH_LIMB_HEAD) {
        OPEN_DISPS(play->state.gfxCtx);

        gSPDisplayList(POLY_OPA_DISP++, (Gfx*)gEnSthExtraHairDL);

        CLOSE_DISPS(play->state.gfxCtx);
    }
}

extern void DrawSpiderHouseOceanMan() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(STH_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(STH_LIMB_MAX, gSthSkel, gEnSthWaitAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 0, 180, 110, 255));
    gSPSegment(POLY_OPA_DISP++, 0x09, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 90, 100, 130, 255));
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnSth_OverrideLimbDraw, EnSth_PostLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawSpiderHouseSwampMan() {
    f32 scale = 0.025f;
    f32 yTrans = 0.0f;
    f32 flameScale = 4.0f;
    f32 flameOffset = -800.0f;
    static uintptr_t eyeTexture = (uintptr_t)object_ssh_Tex_001970;
    SETUP_DRAW(OBJECT_SSH_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_SKEL(OBJECT_SSH_LIMB_MAX, object_ssh_Skel_006470, object_ssh_Anim_001494);

    gSPSegment(POLY_OPA_DISP++, 0x08, SEGMENTED_TO_K0(eyeTexture));
    SkelAnime_DrawOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    Matrix_Push();
    Matrix_Translate(0, flameOffset, 0, MTXMODE_APPLY);
    DrawEnLight({ 0, 255, 0 }, { flameScale, flameScale, flameScale });
    Matrix_Pop();
}

extern void DrawSpiritHouseOwner() {
    f32 scale = 0.007f;
    f32 yTrans = -4000.0f;
    f32 zTrans = -2000.0f;
    f32 flameScale = 14.0f;
    f32 flameOffset = 1200.0f;
    SETUP_DRAW(OBJECT_PS_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_PS_LIMB_MAX, object_ps_Skel_007230, object_ps_Anim_00049C);

    Matrix_Push();
    Matrix_Translate(0, 0, zTrans, MTXMODE_APPLY);
    gDPSetEnvColor(POLY_OPA_DISP++, 255, 255, 255, 255);
    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);
    Matrix_Pop();

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawSwordsman() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(OBJECT_JS_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_JS_LIMB_MAX, gSwordmasterSkel, gSwordmasterDefaultAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawTalkingGibdo() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    SETUP_DRAW(GIBDO_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(GIBDO_LIMB_MAX, gGibdoSkel, gGibdoRedeadConvulsionAnim);

    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 255);
    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)gActorSetupOpaDL);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnBal_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == TINGLE_LIMB_BALLOON_ROOT || limbIndex == TINGLE_LIMB_BALLOON) {
        *dList = NULL;
    }
    return false;
}

extern void DrawTingle() {
    f32 scale = 0.02f;
    f32 yTrans = -1600.0f;
    f32 flameScale = 5.0f;
    f32 flameOffset = 600.0f;
    static uintptr_t eyeTexture = (uintptr_t)gTingleEyeOpenTex;
    SETUP_DRAW(TINGLE_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(TINGLE_LIMB_MAX, gTingleSkel, gTingleIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, SEGMENTED_TO_K0(eyeTexture));
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                          EnBal_OverrideLimbDraw, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawToiletHand() {
    f32 scale = 0.017f;
    f32 yTrans = -1900.0f;
    f32 flameScale = 6.0f;
    SETUP_DRAW(TOILET_HAND_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(TOILET_HAND_LIMB_MAX, gToiletHandSkel, gToiletHandThumbsUpAnim);

    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 800.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawToto() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gTotoEyesOpenTex);
    SETUP_DRAW(OBJECT_ZM_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(OBJECT_ZM_LIMB_MAX, object_zm_Skel_00A978, object_zm_Anim_00C880);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    Scene_SetRenderModeXlu(gPlayState, 0, 1);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

s32 EnShn_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, Actor* thisx) {
    if (limbIndex == BURLY_GUY_LIMB_HEAD) {
        *dList = (Gfx*)gSwampGuideHeadDL;
    }
    return false;
}

extern void DrawTouristGuide() {
    f32 scale = 0.007f;
    f32 yTrans = -2600.0f - 2000.0f;
    f32 flameScale = 14.0f;
    SETUP_DRAW(BURLY_GUY_LIMB_MAX);

    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(BURLY_GUY_LIMB_MAX, gBurlyGuySkel, gBurlyGuyChinScratchAnim);

    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount,
                                   EnShn_OverrideLimbDraw, NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 2000.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

void DrawTownspeopleReceptionist() {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_bg_Tex_00F8F0);
    SETUP_DRAW(OBJECT_BG_2_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(OBJECT_BG_2_LIMB_MAX, object_bg_Skel_011B60, object_bg_Anim_009890);
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawTownspeopleJuggler() {
    static uintptr_t unkTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)object_boj_Tex_0062B0);
    SETUP_DRAW(OBJECT_BOJ_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(OBJECT_BOJ_LIMB_MAX, object_boj_Skel_00C240, object_boj_Anim_005CE4);
    gSPSegment(POLY_OPA_DISP++, 0x08, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 200, 0, 80, 0));
    gSPSegment(POLY_OPA_DISP++, 0x09, (uintptr_t)Gfx_EnvColor(gPlayState->state.gfxCtx, 255, 255, 255, 0));
    gSPSegment(POLY_OPA_DISP++, 0x0A, unkTexture);
    gDPPipeSync(POLY_OPA_DISP++);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

void DrawTownspeopleTreeMan() {
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gAniOpenEyeTex);
    SETUP_DRAW(ANI_LIMB_MAX);

    Matrix_Translate(0, 0, -1000.0f, MTXMODE_APPLY);
    Gfx_SetupDL37_Opa(gPlayState->state.gfxCtx);
    SETUP_FLEX_SKEL(ANI_LIMB_MAX, gAniSkel, gAniStandingNormalAnim);
    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
}

extern void DrawTownspeople() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);

    Matrix_Push();
    Matrix_Translate(0, 0, 1000.0f, MTXMODE_APPLY);
    Matrix_RotateYS(0, MTXMODE_APPLY);
    DrawTownspeopleReceptionist();
    Matrix_Pop();

    Matrix_Push();
    Matrix_Translate(866.0f, 0, -500.0f, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(120.0f), MTXMODE_APPLY);
    DrawTownspeopleJuggler();
    Matrix_Pop();

    Matrix_Push();
    Matrix_Translate(-866.0f, 0, -500.0f, MTXMODE_APPLY);
    Matrix_RotateYS(DEG_TO_BINANG(-120.0f), MTXMODE_APPLY);
    DrawTownspeopleTreeMan();
    Matrix_Pop();

    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

extern void DrawTreasureChestShopGirl() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gTreasureChestShopGalEyeOpenUpTex);
    SETUP_DRAW(TREASURE_CHEST_SHOP_GAL_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(TREASURE_CHEST_SHOP_GAL_LIMB_MAX, gTreasureChestShopGalSkel, object_bg_Anim_009890);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    SkelAnime_DrawTransformFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL,
                                   NULL, Shared_TransformLimbDraw, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}

Gfx* func_80B99580(GraphicsContext* gfxCtx) {
    Gfx* gfxHead = (Gfx*)GRAPH_ALLOC(gfxCtx, sizeof(Gfx));
    Gfx* gfx = gfxHead;

    gSPEndDisplayList(gfx++);

    return gfxHead;
}

extern void DrawZora() {
    f32 scale = 0.01f;
    f32 yTrans = -3200.0f;
    f32 flameScale = 10.0f;
    static uintptr_t eyeTexture = (uintptr_t)Lib_SegmentedToVirtual((TexturePtr)gZoraEyeOpenTex);
    SETUP_DRAW(ZORA_LIMB_MAX);

    Gfx_SetupDL25_Opa(gPlayState->state.gfxCtx);
    Matrix_Scale(scale, scale, scale, MTXMODE_APPLY);
    Matrix_Translate(0, yTrans, 0, MTXMODE_APPLY);
    SETUP_FLEX_SKEL(ZORA_LIMB_MAX, gZoraSkel, gZoraIdleAnim);

    gSPSegment(POLY_OPA_DISP++, 0x08, eyeTexture);
    gSPSegment(POLY_OPA_DISP++, 0x0C, (uintptr_t)func_80B99580(gPlayState->state.gfxCtx));
    SkelAnime_DrawFlexOpa(gPlayState, skelAnime.skeleton, skelAnime.jointTable, skelAnime.dListCount, NULL, NULL, NULL);

    CLOSE_DISPS(gPlayState->state.gfxCtx);
    f32 flameOffset = 1200.0f;
    DrawDisplacedEnLight({ 0, 255, 0 }, flameScale, flameOffset);
}
