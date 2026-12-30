#include "ActorBehavior.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "Rando/ActorBehavior/NpcSouls.h"

extern "C" {
#include "overlays/actors/ovl_En_Gm/z_en_gm.h"

MsgScript* EnGm_GetMsgScript(EnGm* enGm, PlayState* play);
}

void Rando::ActorBehavior::InitEnGmBehavior() {
    COND_VB_SHOULD(VB_EN_GM_START_CONVERSATION, IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS], {
        EnGm* enGm = va_arg(args, EnGm*);
        u8 scheduleResult = enGm->scheduleResult;
        if (scheduleResult == 1) {
            // Talking to the Mayor's receptionist.
            *should = !IsNpcSoulMissing(RI_SOUL_NPC_TOWNSPEOPLE);
        } else if (scheduleResult == 2) {
            // Talking to Madame Aroma and Toto.
            *should = !IsNpcSoulMissing(RI_SOUL_NPC_MADAME_AROMA) && !IsNpcSoulMissing(RI_SOUL_NPC_TOTO);
        } else if (scheduleResult == 3) {
            // Talking to Mr. Barten.
            *should = !IsNpcSoulMissing(RI_SOUL_NPC_MR_BARTEN);
        }
        if (!*should) {
            // "Bah! Bother! Bother! I'm Busy!"
            enGm->scheduleResult = 6;
            enGm->msgScript = EnGm_GetMsgScript(enGm, gPlayState);
            enGm->scheduleResult = scheduleResult;
        }
    });
}