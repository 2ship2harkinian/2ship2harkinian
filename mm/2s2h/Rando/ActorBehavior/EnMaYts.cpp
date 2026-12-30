#include "ActorBehavior.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "Rando/ActorBehavior/NpcSouls.h"

extern "C" {
#include "variables.h"
#include "overlays/actors/ovl_En_Ma_Yts/z_en_ma_yts.h"

void EnMaYts_SetFaceExpression(EnMaYts* enMaYts, s16 overrideEyeTexIndex, s16 mouthTexIndex);
void EnMaYts_DoNothing(EnMaYts* enMaYts, PlayState* play);
void EnMaYts_ChooseNextDialogue(EnMaYts* enMaYts, PlayState* play);
}

void modified_EnMaYts_DialogueHandler(EnMaYts* enMaYts, PlayState* play);
void modified_EnMaYts_StartDialogue(EnMaYts* enMaYts, PlayState* play);

void modified_EnMaYts_DialogueHandler(EnMaYts* enMaYts, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT: // End message block
            EnMaYts_ChooseNextDialogue(enMaYts, play);
            break;
        case TEXT_STATE_DONE: // End conversation
            if (Message_ShouldAdvance(play)) {
                EnMaYts_SetFaceExpression(enMaYts, 0, 0);
                enMaYts->actionFunc = modified_EnMaYts_StartDialogue;
            }
            break;

        case TEXT_STATE_NONE:
        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
        case TEXT_STATE_CHOICE:
        default:
            break;
    }
}

void modified_EnMaYts_StartDialogue(EnMaYts* enMaYts, PlayState* play) {
    if (!IsNpcSoulMissing(RI_SOUL_NPC_CREMIA)) {
        // Cremia's soul was picked up in the presence of Romani. Return to normal behavior.
        enMaYts->actionFunc = EnMaYts_DoNothing;
        return;
    }
    s16 sp26 = enMaYts->actor.shape.rot.y - enMaYts->actor.yawTowardsPlayer;

    if (Actor_TalkOfferAccepted(&enMaYts->actor, &play->state)) {
        // This set of dialogue seemed the most appropriate of the options EnMaYts is already set up to handle.
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_65_80)) {
            // "Cremia went to town."
            SET_WEEKEVENTREG(WEEKEVENTREG_65_80);
            EnMaYts_SetFaceExpression(enMaYts, 0, 0);
            Message_StartTextbox(play, 0x335F, &enMaYts->actor);
            enMaYts->textId = 0x335F;
        } else {
            // "Pretend you did not hear that."
            EnMaYts_SetFaceExpression(enMaYts, 4, 3);
            Message_StartTextbox(play, 0x3362, &enMaYts->actor);
            enMaYts->textId = 0x3362;
        }
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI);
        enMaYts->actionFunc = modified_EnMaYts_DialogueHandler;
    } else if (ABS_ALT(sp26) < 0x4000) {
        Actor_OfferTalk(&enMaYts->actor, play, 120.0f);
    }
}

void Rando::ActorBehavior::InitEnMaYtsBehavior() {
    COND_ID_HOOK(OnActorInit, ACTOR_EN_MA_YTS, IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS], [](Actor* actor) {
        EnMaYts* enMaYts = (EnMaYts*)actor;
        if (enMaYts->type == MA_YTS_TYPE_ENDCREDITS) {
            return;
        }

        // Make Romani interactable on her own, but allow normal behavior when she's alone with Cremia's soul anyway.
        if (IsNpcSoulMissing(RI_SOUL_NPC_CREMIA) && !(CURRENT_DAY == 2 && gSaveContext.save.isNight == 1)) {
            EnMaYts_SetFaceExpression(enMaYts, 0, 0);
            enMaYts->actionFunc = modified_EnMaYts_StartDialogue;
        }
    });
}