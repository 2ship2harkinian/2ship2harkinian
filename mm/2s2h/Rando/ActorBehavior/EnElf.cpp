#include "Rando/Rando.h"
#include "ActorBehavior.h"

extern "C" {
#include "variables.h"
#include "functions.h"
#include "overlays/actors/ovl_En_Elf/z_en_elf.h"
#include "overlays/actors/ovl_En_Gs/z_en_gs.h"
}

#define BIG_FAIRY_CHECK_OFFSET RC_CUCCO_SHACK_BIG_GOSSIP_FAIRY - RC_CUCCO_SHACK_GOSSIP_FAIRY

struct RandoGossipFairy {
    int32_t gossipRoom;
    int32_t gossipSwitch;
    RandoCheckId randoCheckId;
};

// clang-format off
std::map <SceneId, std::vector<RandoGossipFairy>> gossipCheckMap = {
    { SCENE_F01C, {                 { 0, 95, RC_CUCCO_SHACK_GOSSIP_FAIRY } } },
    { SCENE_F01_B, {                { 0, 95, RC_DOGGY_RACETRACK_GOSSIP_FAIRY } } },
    { SCENE_30GYOSON, {             { 0, 70, RC_GREAT_BAY_COAST_GOSSIP_FAIRY } } },
    { SCENE_IKANA, {                { 0, 74, RC_IKANA_CANYON_GOSSIP_FAIRY_DOCK},
                                    { 4, 76, RC_IKANA_CANYON_GOSSIP_FAIRY_LEDGE},
                                    { 0, 75, RC_IKANA_CANYON_GOSSIP_FAIRY_POE_HOUSE} } },
    { SCENE_ROMANYMAE, {            { 0, 95, RC_MILK_ROAD_GOSSIP_FAIRY } } },
    { SCENE_LAST_DEKU, {            { 0, 2, RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_CLOSEST_1},
                                    { 0, 3, RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_CLOSEST_2},
                                    { 0, 4, RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_MIDDLE_1},
                                    { 0, 5, RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_MIDDLE_2},
                                    { 0, 6, RC_MOON_TRIAL_DEKU_GOSSIP_FAIRY_NEAR_HEART_PIECE} } },
    { SCENE_LAST_GORON, {           { 0, 4, RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_DUAL_BRIDGE_1},
                                    { 0, 3, RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_DUAL_BRIDGE_2},
                                    { 0, 2, RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_NEAR_HEART_PIECE},
                                    { 0, 6, RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_QUAD_BRIDGE_1},
                                    { 0, 5, RC_MOON_TRIAL_GORON_GOSSIP_FAIRY_QUAD_BRIDGE_2} } },
    { SCENE_LAST_LINK, {            { 6, 2, RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_DINOLFOS},
                                    { 4, 6, RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_FINAL},
                                    { 7, 3, RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_GARO},
                                    { 3, 4, RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_IRON_KNUCKLE_1},
                                    { 3, 5, RC_MOON_TRIAL_LINK_GOSSIP_FAIRY_IRON_KNUCKLE_2} } },
    { SCENE_LAST_ZORA, {            { 0, 2, RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_1},
                                    { 0, 3, RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_2},
                                    { 0, 4, RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_3},
                                    { 0, 5, RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_4},
                                    { 0, 6, RC_MOON_TRIAL_ZORA_GOSSIP_FAIRY_5} } },
    { SCENE_10YUKIYAMANOMURA2, {    { 0, 95, RC_MOUNTAIN_VILLAGE_SPRING_GOSSIP_FAIRY_GRASS},
                                    { 1, 94, RC_MOUNTAIN_VILLAGE_SPRING_GOSSIP_FAIRY_PATH} } },
    { SCENE_13HUBUKINOMITI, {       { 0, 95, RC_PATH_TO_MOUNTAIN_VILLAGE_GOSSIP_FAIRY } } },
    { SCENE_IKANAMAE, {             { 0, 33, RC_ROAD_TO_IKANA_GOSSIP_FAIRY } } },
    { SCENE_24KEMONOMITI, {         { 0, 95, RC_ROAD_TO_SOUTHERN_SWAMP_GOSSIP_FAIRY } } },
    { SCENE_F01, {                  { 0, 95, RC_ROMANI_RANCH_GOSSIP_FAIRY_BARN},
                                    { 0, 93, RC_ROMANI_RANCH_GOSSIP_FAIRY_ENTRANCE},
                                    { 0, 94, RC_ROMANI_RANCH_GOSSIP_FAIRY_TREE} } },
    { SCENE_20SICHITAI2, {          { 2, 96, RC_SOUTHERN_SWAMP_CLEARED_GOSSIP_FAIRY } } },
    { SCENE_20SICHITAI, {           { 2, 96, RC_SOUTHERN_SWAMP_POISON_GOSSIP_FAIRY } } },
    { SCENE_KINSTA1, {              { 5, 94, RC_SWAMP_SKULLTULA_TREE_ROOM_GOSSIP_FAIRY } } },
    { SCENE_00KEIKOKU, {            { 0, 90, RC_TERMINA_FIELD_GOSSIP_FAIRY_ASTRAL_OBSERVATORY },
                                    { 0, 91, RC_TERMINA_FIELD_GOSSIP_FAIRY_EAST },
                                    { 0, 95, RC_TERMINA_FIELD_GOSSIP_FAIRY_MILK_ROAD },
                                    { 0, 93, RC_TERMINA_FIELD_GOSSIP_FAIRY_NORTH },
                                    { 0, 92, RC_TERMINA_FIELD_GOSSIP_FAIRY_SOUTH },
                                    { 0, 94, RC_TERMINA_FIELD_GOSSIP_FAIRY_WEST } } },
    { SCENE_KAKUSIANA, {            { 1, 64, RC_TERMINA_FIELD_GOSSIP_STONE_GROTTO_1_GOSSIP_FAIRY },
                                    { 3, 64, RC_TERMINA_FIELD_GOSSIP_STONE_GROTTO_2_GOSSIP_FAIRY },
                                    { 0, 64, RC_TERMINA_FIELD_GOSSIP_STONE_GROTTO_3_GOSSIP_FAIRY },
                                    { 2, 64, RC_TERMINA_FIELD_GOSSIP_STONE_GROTTO_4_GOSSIP_FAIRY } } },
    { SCENE_31MISAKI, {             { 0, 95, RC_ZORA_CAPE_GOSSIP_FAIRY } } },
};
// clang-format on

std::map<RandoCheckId, Vec3f> fairySpawnMap;

RandoGossipFairy IdentifyGossipStoneFairy(u8 flag) {
    RandoGossipFairy randoGossipFairy;
    randoGossipFairy.randoCheckId = RC_UNKNOWN;

    std::vector<RandoGossipFairy> gossip = gossipCheckMap.at((SceneId)gPlayState->sceneId);

    for (auto& gossipData : gossip) {
        if (gossipData.gossipRoom == gPlayState->roomCtx.curRoom.num && gossipData.gossipSwitch == flag) {
            randoGossipFairy = gossipData;
        }
    }

    return randoGossipFairy;
}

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

void Rando::SpawnRandoFairy(Vec3f position, RandoCheckId randoCheckId, s32 fairyType) {
    // Give the fairy a bogus collectible flag to differentiate between Rando and normal fairies
    Actor* actor = Actor_Spawn(&gPlayState->actorCtx, gPlayState, ACTOR_EN_ELF, position.x, position.y, position.z, 0,
                               0, 0, FAIRY_PARAMS(fairyType, false, 0x1));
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
                SpawnRandoFairy(pos, (RandoCheckId)(randoCheckId + i), FAIRY_TYPE_6);
            }
        }
    });

    COND_HOOK(OnSceneFlagSet, shouldRegister, [](s16 sceneId, FlagType flagType, u32 flag) {
        if (flagType == FLAG_CYCL_SCENE_SWITCH) {
            RandoGossipFairy randoGossipFairy = IdentifyGossipStoneFairy(flag);

            if (randoGossipFairy.randoCheckId == RC_UNKNOWN) {
                return;
            }

            Vec3f spawnLocation = fairySpawnMap.at(randoGossipFairy.randoCheckId);
            bool spawnBigFairy = gPlayState->msgCtx.lastPlayedSong == OCARINA_SONG_STORMS;

            SpawnRandoFairy(spawnLocation,
                            spawnBigFairy ? (RandoCheckId)(randoGossipFairy.randoCheckId + BIG_FAIRY_CHECK_OFFSET)
                                          : randoGossipFairy.randoCheckId,
                            spawnBigFairy ? FAIRY_TYPE_7 : FAIRY_TYPE_2);
        }
    });

    COND_ID_HOOK(OnActorInit, ACTOR_EN_GS, shouldRegister, [](Actor* actor) {
        EnGs* stone = (EnGs*)actor;

        // Is a smaller grotto gossip stone
        if (stone->actor.params == ENGS_2) {
            return;
        }

        RandoGossipFairy randoGossipFairy = IdentifyGossipStoneFairy(stone->switchFlag);

        if (randoGossipFairy.randoCheckId == RC_UNKNOWN) {
            return;
        }

        Vec3f pos = actor->world.pos;
        pos.y += 40.0f;
        fairySpawnMap[randoGossipFairy.randoCheckId] = pos;
    });

    COND_HOOK(OnSceneInit, shouldRegister, [](s16 sceneId, s8 spawnNum) { fairySpawnMap.clear(); });
}