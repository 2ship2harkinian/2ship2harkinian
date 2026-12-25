#include "Rando/Rando.h"
#include "ActorBehavior.h"

extern "C" {
#include "variables.h"
#include "functions.h"
#include "overlays/actors/ovl_En_Elf/z_en_elf.h"
}

#define BIG_FAIRY_CHECK_OFFSET RC_CUCCO_SHACK_BIG_GOSSIP_FAIRY - RC_CUCCO_SHACK_GOSSIP_FAIRY

// clang-format off
std::map<std::tuple<s16, s16, s16>, std::tuple<RandoCheckId, Vec3f>> enElfMap = {
    { { SCENE_F01C,              0, 95 }, { RC_CUCCO_SHACK_GOSSIP_FAIRY,                            { -3551.0f,  172.0f,  -927.0f } } },
    { { SCENE_F01_B,             0, 95 }, { RC_DOGGY_RACETRACK_GOSSIP_FAIRY,                        { -4747.0f,  202.0f,  2516.0f } } },
    { { SCENE_30GYOSON,          0, 70 }, { RC_GREAT_BAY_COAST_GOSSIP_FAIRY,                        {  1530.0f,   63.0f, -2246.0f } } },
    { { SCENE_IKANA,             0, 74 }, { RC_IKANA_CANYON_GOSSIP_FAIRY_DOCK,                      {   176.0f, -465.0f,  3778.0f } } },
    { { SCENE_IKANA,             4, 76 }, { RC_IKANA_CANYON_GOSSIP_FAIRY_LEDGE,                     {  3323.0f, -120.0f,  3940.0f } } },
    { { SCENE_IKANA,             0, 75 }, { RC_IKANA_CANYON_GOSSIP_FAIRY_POE_HOUSE,                 { -1352.0f,  840.0f,   100.0f } } },
    { { SCENE_ROMANYMAE,         0, 95 }, { RC_MILK_ROAD_GOSSIP_FAIRY,                              { -4467.0f,    0.0f,  1238.0f } } },
    { { SCENE_LAST_DEKU,         0,  2 }, { RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_CLOSEST_1,              {   761.0f,   40.0f, -1144.0f } } },
    { { SCENE_LAST_DEKU,         0,  3 }, { RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_CLOSEST_2,              {   780.0f,   40.0f,     0.0f } } },
    { { SCENE_LAST_DEKU,         0,  4 }, { RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_MIDDLE_1,               {  1710.0f,   40.0f, -1140.0f } } },
    { { SCENE_LAST_DEKU,         0,  5 }, { RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_MIDDLE_2,               {  1800.0f,   40.0f,   120.0f } } },
    { { SCENE_LAST_DEKU,         0,  6 }, { RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_NEAR_HEART_PIECE,       {  3048.0f,   40.0f,   284.0f } } },
    { { SCENE_LAST_GORON,        0,  4 }, { RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_DUAL_BRIDGE_1,         { -2985.0f,  190.0f, -2490.0f } } },
    { { SCENE_LAST_GORON,        0,  3 }, { RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_DUAL_BRIDGE_2,         { -3195.0f,  190.0f, -2490.0f } } },
    { { SCENE_LAST_GORON,        0,  2 }, { RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_NEAR_HEART_PIECE,      { -6780.0f,  220.0f, -1560.0f } } },
    { { SCENE_LAST_GORON,        0,  6 }, { RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_QUAD_BRIDGE_1,         { -4785.0f,  160.0f, -2280.0f } } },
    { { SCENE_LAST_GORON,        0,  5 }, { RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_QUAD_BRIDGE_2,         { -4995.0f,  160.0f, -2280.0f } } },
    { { SCENE_LAST_LINK,         6,  2 }, { RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_DINOLFOS,               {     0.0f,   40.0f, -1120.0f } } },
    { { SCENE_LAST_LINK,         4,  6 }, { RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_FINAL,                  {     0.0f,  380.0f, -3720.0f } } },
    { { SCENE_LAST_LINK,         7,  3 }, { RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_GARO,                   {     0.0f,  200.0f, -2280.0f } } },
    { { SCENE_LAST_LINK,         3,  4 }, { RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_IRON_KNUCKLE_1,         {  -210.0f,  380.0f, -3180.0f } } },
    { { SCENE_LAST_LINK,         3,  5 }, { RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_IRON_KNUCKLE_2,         {   210.0f,  380.0f, -3180.0f } } },
    { { SCENE_LAST_ZORA,         0,  2 }, { RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_1,                      {  9377.0f,  -20.0f, -3555.0f } } },
    { { SCENE_LAST_ZORA,         0,  3 }, { RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_2,                      {  9377.0f,  -20.0f, -2901.0f } } },
    { { SCENE_LAST_ZORA,         0,  4 }, { RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_3,                      {  9377.0f,  -20.0f, -1788.0f } } },
    { { SCENE_LAST_ZORA,         0,  5 }, { RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_4,                      {  9377.0f,  -20.0f, -1221.0f } } },
    { { SCENE_LAST_ZORA,         0,  6 }, { RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_5,                      {  9377.0f,  -20.0f,  -666.0f } } },
    { { SCENE_10YUKIYAMANOMURA2, 0, 95 }, { RC_MOUNTAIN_VILLAGE_SPRING_GOSSIP_FAIRY_GRASS,          {  -805.0f,   44.0f,  1346.0f } } },
    { { SCENE_10YUKIYAMANOMURA2, 1, 94 }, { RC_MOUNTAIN_VILLAGE_SPRING_GOSSIP_FAIRY_PATH,           {  3685.0f,  877.0f, -1101.0f } } },
    { { SCENE_13HUBUKINOMITI,    0, 95 }, { RC_PATH_TO_MOUNTAIN_VILLAGE_GOSSIP_FAIRY,               {   266.0f, -629.0f,  6567.0f } } },
    { { SCENE_IKANAMAE,          0, 33 }, { RC_ROAD_TO_IKANA_GOSSIP_FAIRY,                          {  1084.0f,  301.0f, -1560.0f } } },
    { { SCENE_24KEMONOMITI,      0, 95 }, { RC_ROAD_TO_SOUTHERN_SWAMP_GOSSIP_FAIRY,                 {  1907.0f, -142.0f,  2392.0f } } },
    { { SCENE_F01,               0, 95 }, { RC_ROMANI_RANCH_GOSSIP_FAIRY_BARN,                      {  -568.0f,  290.0f, -1887.0f } } },
    { { SCENE_F01,               0, 93 }, { RC_ROMANI_RANCH_GOSSIP_FAIRY_ENTRANCE,                  {  2597.0f,   43.0f,  1053.0f } } },
    { { SCENE_F01,               0, 94 }, { RC_ROMANI_RANCH_GOSSIP_FAIRY_TREE,                      { -1008.0f,  137.0f,  1960.0f } } },
    { { SCENE_20SICHITAI2,       2, 96 }, { RC_SOUTHERN_SWAMP_CLEARED_GOSSIP_FAIRY,                 {  4170.0f,   63.0f, -1657.0f } } },
    { { SCENE_20SICHITAI,        2, 96 }, { RC_SOUTHERN_SWAMP_POISON_GOSSIP_FAIRY,                  {  4170.0f,   63.0f, -1657.0f } } },
    { { SCENE_KINSTA1,           5, 94 }, { RC_SWAMP_SKULLTULA_TREE_ROOM_GOSSIP_FAIRY,              {     0.0f,  160.0f, -2416.0f } } },
    { { SCENE_00KEIKOKU,         0, 90 }, { RC_TERMINA_FIELD_GOSSIP_FAIRY_ASTRAL_OBSERVATORY,       {  4497.0f,  294.0f,  1255.0f } } },
    { { SCENE_00KEIKOKU,         0, 91 }, { RC_TERMINA_FIELD_GOSSIP_FAIRY_EAST,                     {  3217.0f,   84.0f, -2551.0f } } },
    { { SCENE_00KEIKOKU,         0, 95 }, { RC_TERMINA_FIELD_GOSSIP_FAIRY_MILK_ROAD,                { -2875.0f, -182.0f,  3566.0f } } },
    { { SCENE_00KEIKOKU,         0, 93 }, { RC_TERMINA_FIELD_GOSSIP_FAIRY_NORTH,                    {    59.0f, -236.0f, -4215.0f } } },
    { { SCENE_00KEIKOKU,         0, 92 }, { RC_TERMINA_FIELD_GOSSIP_FAIRY_SOUTH,                    {  1080.0f, -182.0f,  4198.0f } } },
    { { SCENE_00KEIKOKU,         0, 94 }, { RC_TERMINA_FIELD_GOSSIP_FAIRY_WEST,                     { -2595.0f,   88.0f, -2200.0f } } },
    { { SCENE_KAKUSIANA,         1, 64 }, { RC_TERMINA_FIELD_GOSSIP_STONE_GROTTO_1_GOSSIP_FAIRY,    {   524.0f,  -20.0f,  -438.0f } } },
    { { SCENE_KAKUSIANA,         3, 64 }, { RC_TERMINA_FIELD_GOSSIP_STONE_GROTTO_2_GOSSIP_FAIRY,    {  1788.0f,   35.0f,  -454.0f } } },
    { { SCENE_KAKUSIANA,         0, 64 }, { RC_TERMINA_FIELD_GOSSIP_STONE_GROTTO_3_GOSSIP_FAIRY,    {    48.0f,    4.0f,  -466.0f } } },
    { { SCENE_KAKUSIANA,         2, 64 }, { RC_TERMINA_FIELD_GOSSIP_STONE_GROTTO_4_GOSSIP_FAIRY,    {  1320.0f,   30.0f,  -455.0f } } },
    { { SCENE_31MISAKI,          0, 95 }, { RC_ZORA_CAPE_GOSSIP_FAIRY,                              {  2867.0f,   28.0f,  1936.0f } } },
};
// clang-format on

bool TryGiveFairyCheck(EnElf* enElf) {
    RandoCheckId randoCheckId = Rando::ActorBehavior::GetObjectRandoCheckId(enElf);
    if (randoCheckId != RC_UNKNOWN) {
        RandoSaveCheck& randoSaveCheck = RANDO_SAVE_CHECKS[randoCheckId];
        if (randoSaveCheck.shuffled && !randoSaveCheck.cycleObtained) {
            return randoSaveCheck.eligible = true;
        }
    }
    return false;
}

void EnElf_DrawCustom(Actor* thisx, PlayState* play) {
    EnElf* enElf = (EnElf*)thisx;
    Matrix_Scale(40.0f, 40.0f, 40.0f, MTXMODE_APPLY);

    RandoCheckId randoCheckId = Rando::ActorBehavior::GetObjectRandoCheckId(thisx);

    if (randoCheckId == RC_UNKNOWN) {
        return;
    }

    RandoSaveCheck randoSaveCheck = RANDO_SAVE_CHECKS[randoCheckId];

    Rando::DrawItem(Rando::ConvertItem(randoSaveCheck.randoItemId, randoCheckId), randoCheckId, thisx);
}

void Rando::SpawnRandoFairy(f32 posX, f32 posY, f32 posZ, RandoCheckId randoCheckId, s32 fairyType) {
    // Give the fairy a bogus collectible flag to differentiate between Rando and normal fairies
    Actor* actor = Actor_Spawn(&gPlayState->actorCtx, gPlayState, ACTOR_EN_ELF, posX, posY, posZ, 0, 0, 0,
                               FAIRY_PARAMS(fairyType, false, 0x1));
    if (randoCheckId != RC_UNKNOWN && RANDO_SAVE_CHECKS[randoCheckId].shuffled &&
        !RANDO_SAVE_CHECKS[randoCheckId].cycleObtained) {
        Rando::ActorBehavior::SetObjectRandoCheckId(actor, randoCheckId);
        actor->draw = EnElf_DrawCustom;
    }
}

void Rando::ActorBehavior::InitEnElfBehavior() {
    bool shouldRegister = IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_MISC_FAIRIES];

    COND_VB_SHOULD(VB_COLLECT_ELF, shouldRegister, {
        EnElf* enElf = va_arg(args, EnElf*);
        if (TryGiveFairyCheck(enElf)) {
            *should = false;
            Actor_Kill(&enElf->actor);
        }
    });

    // We don't do any modifications or spawning here because the fairies don't have enough information to be uniquely
    // identified. We wait for the switch flag set by the gossip stone to do rando spawns.
    COND_ID_HOOK(ShouldActorInit, ACTOR_EN_ELF, shouldRegister, [](Actor* actor, bool* should) {
        // When playing for a gossip stone
        if (gPlayState->msgCtx.ocarinaMode == OCARINA_MODE_EVENT && !FAIRY_GET_COLLECTIBLE_FLAG(actor)) {
            *should = false;
        } else if (FAIRY_GET_TYPE(actor) == FAIRY_TYPE_4) {
            // Fairy Fountain spawning
            *should = false;
            RandoCheckId randoCheckId = RC_BENEATH_THE_WELL_FOUNTAIN_FAIRY_1;
            Vec3f pos = actor->world.pos;
            pos.y -= 30.0f;
            for (s32 i = 0; i < 8; i++) {
                SpawnRandoFairy(pos.x, pos.y, pos.z, (RandoCheckId)(randoCheckId + i), FAIRY_TYPE_6);
            }
        }
    });

    COND_HOOK(OnSceneFlagSet, shouldRegister, [](s16 sceneId, FlagType flagType, u32 flag) {
        if (flagType == FLAG_CYCL_SCENE_SWITCH) {
            auto it = enElfMap.find({ sceneId, gPlayState->roomCtx.curRoom.num, flag });
            if (it == enElfMap.end()) {
                return;
            }
            RandoCheckId randoCheckId = std::get<RandoCheckId>(it->second);
            Vec3f& pos = std::get<Vec3f>(it->second);
            s32 fairyType = FAIRY_TYPE_2;
            if (gPlayState->msgCtx.lastPlayedSong == OCARINA_SONG_STORMS) {
                randoCheckId = (RandoCheckId)(randoCheckId + BIG_FAIRY_CHECK_OFFSET);
                fairyType = FAIRY_TYPE_7;
            }
            SpawnRandoFairy(pos.x, pos.y, pos.z, randoCheckId, fairyType);
        }
    });
}