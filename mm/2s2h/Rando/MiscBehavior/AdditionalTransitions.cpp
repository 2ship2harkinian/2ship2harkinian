#include "MiscBehavior.h"
#include "overlays/actors/ovl_En_Holl/z_en_holl.h"

extern "C" {
#include "variables.h"
#include "functions.h"
}

bool shouldTransition = false;
Vec3f enHollPos;

bool shouldTransitionActivate(Vec3f overlap, Vec3f variance) {
    if (fabsf(overlap.x) <= variance.x && fabsf(overlap.y) <= variance.y && fabsf(overlap.z) <= variance.z) {
        return true;
    }

    return false;
}

void CheckTransitionTrigger() {
    Player* player = GET_PLAYER(gPlayState);

    switch (gPlayState->sceneId) {
        case SCENE_INSIDETOWER:
            // En_Holl
            Vec3f overlapPos;
            overlapPos = {
                .x = enHollPos.x - player->actor.world.pos.x,
                .y = enHollPos.y - player->actor.world.pos.y,
                .z = enHollPos.z - player->actor.world.pos.z,
            };

            if (shouldTransitionActivate(overlapPos, { 47.0f, 0, 50.0f }) && player->stateFlags1 < 0x1FFE5250) {
                gPlayState->nextEntrance = ENTRANCE(OPENING_DUNGEON, 1);
                gPlayState->transitionTrigger = TRANS_TRIGGER_START;
                gPlayState->transitionType = TRANS_TYPE_FADE_BLACK;
            }
            break;
        default:
            break;
    }
}

void Rando::MiscBehavior::InitAdditionalTransitions() {
    COND_ID_HOOK(OnActorUpdate, ACTOR_EN_HOLL, IS_RANDO, [](Actor* actor) { CheckTransitionTrigger(); })

    COND_ID_HOOK(OnActorInit, ACTOR_EN_HOLL, IS_RANDO, [](Actor* actor) {
        EnHoll* hollActor = (EnHoll*)actor;

        enHollPos = hollActor->actor.world.pos;
    })
}