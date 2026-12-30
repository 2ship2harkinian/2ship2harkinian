#include "ActorBehavior.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "Rando/ActorBehavior/NpcSouls.h"

extern "C" {
#include "variables.h"
#include "overlays/actors/ovl_En_Baba/z_en_baba.h"
void Player_StartTalking(PlayState* play, Actor* actor);
void EnBaba_GaveBlastMask(EnBaba* enBaba, PlayState* play);
void EnBaba_FinishInit(EnBaba* enBaba, PlayState* play);
void EnBaba_Idle(EnBaba* enBaba, PlayState* play);
}

#define BOMB_SHOP_LADY_STATE_END_CONVERSATION 1
#define BOMB_SHOP_LADY_STATE_GAVE_BLAST_MASK 64

void modified_EnBaba_Idle(EnBaba* enBaba, PlayState* play);
void modified_EnBaba_Talk(EnBaba* enBaba, PlayState* play);

void modified_EnBaba_Talk(EnBaba* enBaba, PlayState* play) {
    if (Message_ShouldAdvance(play)) {
        play->msgCtx.msgMode = MSGMODE_TEXT_CLOSING;
        play->msgCtx.stateTimer = 4;
        enBaba->textId = 0;
        enBaba->actionFunc = modified_EnBaba_Idle;
    }
}

void modified_EnBaba_Idle(EnBaba* enBaba, PlayState* play) {
    if (!IsNpcSoulMissing(RI_SOUL_NPC_SHOPKEEPER_BOMB)) {
        enBaba->actionFunc = EnBaba_Idle;
        return;
    }
    if (Actor_TalkOfferAccepted(&enBaba->actor, &play->state)) {
        Player* player = GET_PLAYER(play);
        if (player->transformation == PLAYER_FORM_DEKU) {
            enBaba->textId = 0x2A38;
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECOVERED_STOLEN_BOMB_BAG) &&
                   !IsNpcSoulMissing(RI_SOUL_NPC_SAKON)) {
            enBaba->textId = 0x660;
        } else {
            enBaba->textId = 0x65E;
        }
        Message_StartTextbox(play, enBaba->textId, &enBaba->actor);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_BOMB_SHOP_LADY);
        enBaba->actionFunc = modified_EnBaba_Talk;
    } else if (enBaba->actor.xzDistToPlayer < 100.0f) {
        Actor_OfferTalk(&enBaba->actor, play, 100.0f);
    }
}

// The Bomb Shop Lady's item give is non-scripted, but the catch-all for VB_GIVE_ITEM_FROM_OFFER does not work for
// this case, as Link can move freely once the next textbox appears. This code fixes that.
void Rando::ActorBehavior::InitEnBabaBehavior() {
    COND_VB_SHOULD(VB_GIVE_ITEM_FROM_OFFER, IS_RANDO, {
        GetItemId* item = va_arg(args, GetItemId*);
        Actor* actor = va_arg(args, Actor*);
        // This runs for all actors using Actor_OfferGetItem, so make sure we only do this with the Bomb Shop Lady.
        if (actor->id == ACTOR_EN_BABA) {
            *should = false;
            EnBaba* enBaba = (EnBaba*)actor;
            Player* player = GET_PLAYER(gPlayState);
            enBaba->stateFlags |= BOMB_SHOP_LADY_STATE_GAVE_BLAST_MASK;
            enBaba->actionFunc = EnBaba_GaveBlastMask;
            enBaba->actor.parent = &player->actor;
            player->talkActor = &enBaba->actor;
            player->talkActorDistance = enBaba->actor.xzDistToPlayer;
            player->exchangeItemAction = PLAYER_IA_MINUS1;
            Player_StartTalking(gPlayState, &enBaba->actor);
            RANDO_SAVE_CHECKS[RC_CLOCK_TOWN_NORTH_BOMB_LADY].eligible = true;
        }
    });

    COND_VB_SHOULD(VB_HAVE_BLAST_MASK, IS_RANDO,
                   { *should = RANDO_SAVE_CHECKS[RC_CLOCK_TOWN_NORTH_BOMB_LADY].cycleObtained; });

    COND_ID_HOOK(OnActorInit, ACTOR_EN_BABA, IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS], [](Actor* actor) {
        EnBaba* enBaba = (EnBaba*)actor;
        if (!IsNpcSoulMissing(RI_SOUL_NPC_SHOPKEEPER_BOMB)) {
            return;
        }
        if (gPlayState->sceneId == SCENE_BOMYA) {
            EnBaba_FinishInit(enBaba, gPlayState);
            enBaba->actionFunc = modified_EnBaba_Idle;
        }
    });
}
