#include "ActorBehavior.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "Rando/ActorBehavior/NpcSouls.h"

extern "C" {
#include "variables.h"
#include "overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.h"

void EnMaYto_PostMilkRunEnd(EnMaYto* enMaYto, PlayState* play);
void EnMaYto_InitFaceExpression(EnMaYto* enMaYto);
void EnMaYto_SetupDinnerWait(EnMaYto* enMaYto);
void EnMaYto_SetupDefaultWait(EnMaYto* enMaYto);
void EnMaYto_SetTalkedFlag(void);
void EnMaYto_SetupBarnWait(EnMaYto* enMaYto);
void EnMaYto_ChangeAnim(EnMaYto* enMaYto, s32 animIndex);
void EnMaYto_SetFaceExpression(EnMaYto* enMaYto, s16 overrideEyeTexIndex, s16 mouthIndex);
}

void modified_EnMaYto_SetupWait(EnMaYto* enMaYto);
void modified_EnMaYto_Wait(EnMaYto* enMaYto, PlayState* play);
void modified_EnMaYto_DialogueHandler(EnMaYto* enMaYto, PlayState* play);

void modified_EnMaYto_SetupWait(EnMaYto* enMaYto) {
    switch (enMaYto->type) {
        case MA_YTO_TYPE_DEFAULT:
            if (enMaYto->actor.shape.rot.y == enMaYto->actor.home.rot.y) {
                enMaYto->animIndex = 11;
                EnMaYto_ChangeAnim(enMaYto, 11);
            } else {
                enMaYto->animIndex = 1;
                EnMaYto_ChangeAnim(enMaYto, 1);
            }
            enMaYto->unk31E = 2;
            break;
        case MA_YTO_TYPE_DINNER:
            if ((CURRENT_DAY == 1) || CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
                enMaYto->unk31E = 0;
            } else {
                enMaYto->unk31E = 2;
            }
            break;
        case MA_YTO_TYPE_BARN:
            if (CURRENT_DAY == 1 || CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
                EnMaYto_ChangeAnim(enMaYto, 13);
                enMaYto->unk31E = 0;
            } else {
                enMaYto->unk320 = 0;
                EnMaYto_ChangeAnim(enMaYto, 9);
                enMaYto->unk31E = 2;
            }
            break;
    }
    EnMaYto_InitFaceExpression(enMaYto);
    enMaYto->actionFunc = modified_EnMaYto_Wait;
}

void modified_EnMaYto_Wait(EnMaYto* enMaYto, PlayState* play) {
    if (!IsNpcSoulMissing(RI_SOUL_NPC_ROMANI)) {
        switch (enMaYto->type) {
            case MA_YTO_TYPE_DEFAULT:
                EnMaYto_SetupDefaultWait(enMaYto);
                break;
            case MA_YTO_TYPE_DINNER:
                EnMaYto_SetupDinnerWait(enMaYto);
                break;
            case MA_YTO_TYPE_BARN:
                EnMaYto_SetupBarnWait(enMaYto);
                break;
        }
        return;
    }

    if (Actor_TalkOfferAccepted(&enMaYto->actor, &play->state)) {
        if (CURRENT_DAY == 1 || CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
            // Welcomes the player to the farm.
            EnMaYto_SetTalkedFlag();
            EnMaYto_SetFaceExpression(enMaYto, 3, 1);
            Message_StartTextbox(play, 0x3393, &enMaYto->actor);
            enMaYto->textId = 0x3393;
        } else {
            // Cremia lamenting.
            EnMaYto_SetTalkedFlag();
            Message_StartTextbox(play, 0x33A6, &enMaYto->actor);
            enMaYto->textId = 0x33A6;
        }
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA);
        enMaYto->unk31E = 0;
        enMaYto->actionFunc = modified_EnMaYto_DialogueHandler;
    } else {
        // Removed the angle requirement to make Cremia easier to talk to in the Barn with cows present.
        Actor_OfferTalk(&enMaYto->actor, play, 120.0f);
    }
}

void modified_EnMaYto_DialogueHandler(EnMaYto* enMaYto, PlayState* play) {
    // Modified Cremia behavior only serves end points of dialogue, so we only need to worry about TEXT_STATE_DONE.
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                modified_EnMaYto_SetupWait(enMaYto);
            }
            break;

        case TEXT_STATE_NONE:
        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
        default:
            break;
    }
}

// This interaction is skipped by the SkipLearningSongOfHealing and forced on for rando for now, this file simply
// handles queuing up the checks to be given.
void Rando::ActorBehavior::InitEnMaYtoBehavior() {
    COND_VB_SHOULD(VB_GIVE_ROMANI_MASK, IS_RANDO, {
        EnMaYto* enMaYto = va_arg(args, EnMaYto*);
        *should = false;
        enMaYto->unk310 = 3;
        enMaYto->actionFunc = EnMaYto_PostMilkRunEnd;
    });

    COND_VB_SHOULD(VB_HAVE_ROMANI_MASK, IS_RANDO, { *should = RANDO_SAVE_CHECKS[RC_CREMIA_ESCORT].cycleObtained; });

    COND_VB_SHOULD(VB_PLAY_TRANSITION_CS, IS_RANDO, {
        if (gSaveContext.save.cutsceneIndex == 0x0 && gSaveContext.save.entrance == ENTRANCE(TERMINA_FIELD, 13) &&
            !RANDO_SAVE_CHECKS[RC_CREMIA_ESCORT].cycleObtained) {
            if (RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS] == RO_GENERIC_NO ||
                !IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
                RANDO_SAVE_CHECKS[RC_CREMIA_ESCORT].eligible = true;
                Message_BombersNotebookQueueEvent(gPlayState, BOMBERS_NOTEBOOK_EVENT_RECEIVED_ROMANIS_MASK);
                Message_BombersNotebookQueueEvent(gPlayState, BOMBERS_NOTEBOOK_EVENT_ESCORTED_CREMIA);
            }
            SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
            Message_BombersNotebookQueueEvent(gPlayState, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA);
        }
    });

    COND_ID_HOOK(OnActorInit, ACTOR_EN_MA_YTO, IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS], [](Actor* actor) {
        EnMaYto* enMaYto = (EnMaYto*)actor;
        s32 type = enMaYto->type;
        if (actor->child != NULL && IsNpcSoulMissing(RI_SOUL_NPC_ROMANI) &&
            (type == MA_YTO_TYPE_DEFAULT || type == MA_YTO_TYPE_DINNER || type == MA_YTO_TYPE_BARN)) {
            modified_EnMaYto_SetupWait(enMaYto);
        }
    });
}
