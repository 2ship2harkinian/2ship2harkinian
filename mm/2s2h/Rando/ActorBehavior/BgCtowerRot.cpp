#include "ActorBehavior.h"

#include "overlays/actors/ovl_Bg_Ctower_Rot/z_bg_ctower_rot.h"

extern "C" {
#include "variables.h"
}

void Rando::ActorBehavior::InitBgCtowerRotBehavior() {
    COND_ID_HOOK(ShouldActorInit, ACTOR_BG_CTOWER_ROT, IS_RANDO, [](Actor* actor, bool* should) {
        BgCtowerRot* refActor = (BgCtowerRot*)actor;

        if (RANDO_SAVE_OPTIONS[RO_SHUFFLE_OPENING_DUNGEON_CHEST] == RO_GENERIC_NO) {
            return;
        }

        if (refActor->dyna.actor.params == BGCTOWERROT_CORRIDOR) {
            return;
        }

        *should = false;
    })
}