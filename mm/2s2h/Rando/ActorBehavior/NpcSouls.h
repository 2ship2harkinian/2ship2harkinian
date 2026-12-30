#ifndef NPCSOULS_H
#define NPCSOULS_H

#include "Rando/Rando.h"

#define NPC_SOUL_RI_TO_RANDO_INF(randoItemId) ((randoItemId - RI_SOUL_NPC_ANJU) + RANDO_INF_OBTAINED_SOUL_OF_NPC_ANJU)

extern bool IsNpcSoulMissing(RandoItemId randoItemId);

#endif // NPCSOULS_H