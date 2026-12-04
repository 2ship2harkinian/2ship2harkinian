#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/ShipInit.hpp"

#define CVAR_NAME "gEnhancements.Songs.FierceDeityOcarina"
#define CVAR CVarGetInteger(CVAR_NAME, 0)

void RegisterOcarinaAsFierceDeity() {
    // Granular access to ocarina for Fierce Deity.
    COND_VB_SHOULD(VB_ITEM_BE_RESTRICTED, CVAR, {
        ItemId* itemId = va_arg(args, ItemId*);
        if (GET_PLAYER_FORM == PLAYER_FORM_FIERCE_DEITY && *itemId == ITEM_OCARINA_OF_TIME) {
            *should = false;
        }
    });

    // Fierce Deity also gets a Link statue that is separate from Link's. Just prevent elegy from doing anything for
    // Fierce Deity.
    COND_VB_SHOULD(VB_PROCESS_ELEGY, CVAR, {
        if (GET_PLAYER_FORM == PLAYER_FORM_FIERCE_DEITY) {
            *should = false;
        }
    });
}

static RegisterShipInitFunc initFunc(RegisterOcarinaAsFierceDeity, { CVAR_NAME });