#include "ActorBehavior.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "Rando/ActorBehavior/NpcSouls.h"

extern "C" {
#include "overlays/actors/ovl_En_Dt/z_en_dt.h"

void EnDt_SetupFinalNightState(EnDt* enDt, PlayState* play);
void EnDt_ChangeAnim(EnDt* enDt, s32 animIndex);
void EnDt_UpdateHeadRotate(EnDt* enDt);
void EnDt_SetupCutsceneNpcs(EnDt* enDt, PlayState* play);
}

void modified_EnDt_SetupState(EnDt* enDt, PlayState* play);
void modified_EnDt_OfferTalk(EnDt* enDt, PlayState* play);
void modified_EnDt_TriggerTalkEvent(EnDt* enDt, PlayState* play);

void modified_EnDt_SetupState(EnDt* enDt, PlayState* play) {
    EnDt_ChangeAnim(enDt, 3); // EN_DT_ANIMATION_TAP_DESK
    enDt->disableBlinking = true;
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_MAYOR_NIGHT_3)) {
        enDt->actor.textId = 0x2AD2;
    } else {
        enDt->actor.textId = 0x2AD3;
    }
    enDt->eyeTexIndex = 3; // EN_DT_EYE_TEXTURE_LOOK_DOWN
    enDt->state = 4;       // EN_DT_NPC_STATE_WAIT_FINAL_NIGHT_TALK
    enDt->actionFunc = modified_EnDt_OfferTalk;
}

void modified_EnDt_OfferTalk(EnDt* enDt, PlayState* play) {
    if (!IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS) && !IsNpcSoulMissing(RI_SOUL_NPC_SOLDIERS)) {
        enDt->actionFunc = EnDt_SetupCutsceneNpcs;
        return;
    }
    EnDt_UpdateHeadRotate(enDt);

    if (Actor_TalkOfferAccepted(&enDt->actor, &play->state)) {
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_PERSON_MAYOR_DOTOUR);
        enDt->state = 5; // EN_DT_NPC_STATE_DONE_FINAL_NIGHT_TALK
        enDt->actionFunc = modified_EnDt_TriggerTalkEvent;
    }

    Actor_OfferTalk(&enDt->actor, play, 150.0f);
}

void modified_EnDt_TriggerTalkEvent(EnDt* enDt, PlayState* play) {
    EnDt_UpdateHeadRotate(enDt);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_MAYOR_NIGHT_3)) {
            Message_ContinueTextbox(play, 0x2AD4);
            SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_MAYOR_NIGHT_3);
        } else {
            modified_EnDt_SetupState(enDt, play);
        }
    }
}

void Rando::ActorBehavior::InitEnDtBehavior() {
    COND_ID_HOOK(OnActorInit, ACTOR_EN_DT, IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS], [](Actor* actor) {
        EnDt* enDt = (EnDt*)actor;
        if (IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS) || IsNpcSoulMissing(RI_SOUL_NPC_SOLDIERS)) {
            modified_EnDt_SetupState(enDt, gPlayState);
        }
    });
}