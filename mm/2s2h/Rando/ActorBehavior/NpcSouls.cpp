#include "ActorBehavior.h"
#include "NpcSouls.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/CustomMessage/CustomMessage.h"
#include "2s2h/ShipInit.hpp"
#include "2s2h/ObjectExtension/ActorListIndex.h"

extern "C" {
#include "variables.h"
#include "functions.h"

#include "overlays/actors/ovl_Obj_Sound/z_obj_sound.h"
#include "overlays/actors/ovl_En_Gm/z_en_gm.h"
#include "overlays/actors/ovl_En_Al/z_en_al.h"
#include "overlays/actors/ovl_En_Baba/z_en_baba.h"
#include "overlays/actors/ovl_En_Door/z_en_door.h"
#include "overlays/actors/ovl_En_Toto/z_en_toto.h"
#include "overlays/actors/ovl_Obj_Um/z_obj_um.h"
#include "overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.h"
#include "overlays/actors/ovl_En_Po_Composer/z_en_po_composer.h"
#include "overlays/actors/ovl_En_Horse/z_en_horse.h"
}

#define CVAR_NAME "gEnhancements.Cutscenes.SkipStoryCutscenes"
#define CVAR CVarGetInteger(CVAR_NAME, 0)
// Used for actors that should only exist if a certain NPC exists.
#define PREVENT_RELATED_ACTOR_UPDATE(id, condition)                                      \
    COND_ID_HOOK(ShouldActorDraw, id, shouldRegister, [](Actor* actor, bool* should) {   \
        if (condition) {                                                                 \
            *should = false;                                                             \
            actor->shape.shadowDraw = nullptr;                                           \
        }                                                                                \
    });                                                                                  \
    COND_ID_HOOK(ShouldActorUpdate, id, shouldRegister, [](Actor* actor, bool* should) { \
        if (condition) {                                                                 \
            *should = false;                                                             \
            actor->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;                               \
        } else if (!actor->flags & ACTOR_FLAG_ATTENTION_ENABLED) {                       \
            actor->flags |= ACTOR_FLAG_ATTENTION_ENABLED;                                \
        }                                                                                \
    });

// clang-format off
// This is a mapping of actors that should never initialize or update without their respective souls. Multiple actor
// ID's map to the same soul item as they are functionally the same character in-game.
std::unordered_map<int16_t, RandoItemId> npcSoulMap = {
    // Anju
    { ACTOR_EN_AN,           RI_SOUL_NPC_ANJU },
    // Anju's Grandmother
    { ACTOR_EN_NB,           RI_SOUL_NPC_ANJUS_GRANDMA },
    // Bankteller
    { ACTOR_EN_GINKO_MAN,    RI_SOUL_NPC_BANK_TELLER },
    // Bean Seller
    { ACTOR_EN_MS,           RI_SOUL_NPC_BEAN_SELLER },
    // Beaver Brothers
    { ACTOR_EN_AZ,           RI_SOUL_NPC_BEAVERS },
    // Bomb Shop Lady
    { ACTOR_EN_BABA,         RI_SOUL_NPC_BOMB_SHOP_LADY },
    // Jim and the Bombers
    { ACTOR_EN_BOMBERS,      RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMBERS2,     RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMJIMA,      RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMJIMB,      RI_SOUL_NPC_BOMBERS },
    // Business Scrubs
    { ACTOR_EN_SCOPENUTS,    RI_SOUL_NPC_BUSINESS_SCRUBS },
    { ACTOR_EN_AKINDONUTS,   RI_SOUL_NPC_BUSINESS_SCRUBS },
    { ACTOR_EN_SELLNUTS,     RI_SOUL_NPC_BUSINESS_SCRUBS },
    // Butterflies
    { ACTOR_EN_BUTTE,        RI_SOUL_NPC_BUTTERFLIES },
    // Town and Milk Road Carpenters
    { ACTOR_EN_DAIKU,        RI_SOUL_NPC_CARPENTERS },
    { ACTOR_EN_DAIKU2,       RI_SOUL_NPC_CARPENTERS },
    { ACTOR_EN_MUTO,         RI_SOUL_NPC_CARPENTERS },
    // Cows
    { ACTOR_EN_COW,          RI_SOUL_NPC_COWS },
    // Cremia and Cremia's Cart
    { ACTOR_EN_MA_YTO,       RI_SOUL_NPC_CREMIA },
    { ACTOR_OBJ_UM,          RI_SOUL_NPC_CREMIA },
    // Cuccos and Chicks
    { ACTOR_EN_NIW,          RI_SOUL_NPC_CUCCOS },
    { ACTOR_EN_NWC,          RI_SOUL_NPC_CUCCOS },
    // Curiosity Shop Man
    { ACTOR_EN_FSN,          RI_SOUL_NPC_CURIOSITY_SHOP_MAN },
    // Dampe
    { ACTOR_EN_TK,           RI_SOUL_NPC_DAMPE },
    // Darmani's Ghost
    { ACTOR_EN_GG,           RI_SOUL_NPC_DARMANI },
    // Deku Butler
    { ACTOR_EN_DNO,          RI_SOUL_NPC_DEKU_BUTLER },
    // Deku King
    { ACTOR_EN_DNQ,          RI_SOUL_NPC_DEKU_KING },
    // Deku Princess
    { ACTOR_EN_DNP,          RI_SOUL_NPC_DEKU_PRINCESS },
    // Deku Guards
    { ACTOR_EN_HIDDEN_NUTS,  RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_DNS,          RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_LOOK_NUTS,    RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_GUARD_NUTS,   RI_SOUL_NPC_DEKUS },
    // Dogs
    { ACTOR_EN_RACEDOG,      RI_SOUL_NPC_DOGS },
    { ACTOR_EN_DG,           RI_SOUL_NPC_DOGS },
    // Evan
    { ACTOR_EN_ZOS,          RI_SOUL_NPC_EVAN },
    // Fisherman
    { ACTOR_EN_TSN,          RI_SOUL_NPC_FISHERMAN },
    // Frogs
    { ACTOR_EN_MINIFROG,     RI_SOUL_NPC_FROGS },
    // Gabora and Zubora
    { ACTOR_EN_KGY,          RI_SOUL_NPC_GABORA_AND_ZUBORA },
    { ACTOR_EN_KBT,          RI_SOUL_NPC_GABORA_AND_ZUBORA },
    // Gorman Brothers
    { ACTOR_EN_IN,           RI_SOUL_NPC_GORMAN_BROS },
    // Gorman
    { ACTOR_EN_GM,           RI_SOUL_NPC_GORMAN },
    // Goron Elder
    { ACTOR_EN_JG,           RI_SOUL_NPC_GORON_ELDER },
    // Goron Elder's Son
    { ACTOR_EN_GK,           RI_SOUL_NPC_GORON_ELDERS_SON },
    // Gorons - Medigoron, Don Gero Mask Goron, Racing Gorons, Generic Gorons
    { ACTOR_EN_GEG,          RI_SOUL_NPC_GORONS },
    { ACTOR_EN_S_GORO,       RI_SOUL_NPC_GORONS },
    { ACTOR_EN_IG,           RI_SOUL_NPC_GORONS },
    { ACTOR_EN_RG,           RI_SOUL_NPC_GORONS },
    { ACTOR_EN_GO,           RI_SOUL_NPC_GORONS },
    // Grog
    { ACTOR_EN_HS,           RI_SOUL_NPC_GROG },
    // Guru Guru
    { ACTOR_EN_GURUGURU,     RI_SOUL_NPC_GURU_GURU },
    // Honey and Darling
    { ACTOR_EN_FU,           RI_SOUL_NPC_HONEY_AND_DARLING },
    // Kaepora Gaebora
    { ACTOR_EN_OWL,          RI_SOUL_NPC_KAEPORA_GAEBORA },
    // Kafei
    { ACTOR_EN_TEST3,        RI_SOUL_NPC_KAFEI },
    // Kamaro
    { ACTOR_EN_YB,           RI_SOUL_NPC_KAMARO },
    // Keaton
    { ACTOR_EN_KITAN,        RI_SOUL_NPC_KEATON },
    // Kotake - Flying and Shop
    { ACTOR_EN_TRT,          RI_SOUL_NPC_KOTAKE },
    { ACTOR_EN_TRT2,         RI_SOUL_NPC_KOTAKE },
    // Koume - Flying and Tourist Hut
    { ACTOR_EN_DNH,          RI_SOUL_NPC_KOUME },
    { ACTOR_EN_TRU,          RI_SOUL_NPC_KOUME },
    // Lottery Shop Stall
    { ACTOR_EN_KUJIYA,       RI_SOUL_NPC_LOTTERY_SHOP_PERSON },
    // Lulu
    { ACTOR_EN_ZOV,          RI_SOUL_NPC_LULU },
    // Madame Aroma
    { ACTOR_EN_AL,           RI_SOUL_NPC_MADAME_AROMA },
    // Mamamu Yan
    { ACTOR_EN_AOB_01,       RI_SOUL_NPC_MAMAMU_YAN },
    // Marine Researcher
    { ACTOR_EN_MK,           RI_SOUL_NPC_MARINE_RESEARCHER },
    // Mayour Dotour
    { ACTOR_EN_DT,           RI_SOUL_NPC_MAYOR_DOTOUR },
    // Mikau
    { ACTOR_EN_ZOG,          RI_SOUL_NPC_MIKAU },
    // Monkeys
    { ACTOR_EN_MNK,          RI_SOUL_NPC_MONKEYS },
    // Mr Barten
    { ACTOR_EN_TAB,          RI_SOUL_NPC_MR_BARTEN },
    // Pamela and Pamela's Father
    { ACTOR_EN_HGO,          RI_SOUL_NPC_PAMELA_AND_FATHER },
    { ACTOR_EN_PAMERA,       RI_SOUL_NPC_PAMELA_AND_FATHER },
    // Pierre the Scarecrow
    { ACTOR_EN_KAKASI,       RI_SOUL_NPC_PIERRE },
    // Playground Scrubs
    { ACTOR_EN_LIFT_NUTS,    RI_SOUL_NPC_PLAYGROUND_SCRUBS },
    // Postman - Moving and Counting Game
    { ACTOR_EN_PM,           RI_SOUL_NPC_POSTMAN },
    { ACTOR_EN_MM3,          RI_SOUL_NPC_POSTMAN },
    // Professor Shikashi
    { ACTOR_EN_BJI_01,       RI_SOUL_NPC_PROFESSOR_SHIKASHI },
    // Romani
    { ACTOR_EN_MA4,          RI_SOUL_NPC_ROMANI },
    { ACTOR_EN_MA_YTS,       RI_SOUL_NPC_ROMANI },
    // Rosa Sisters
    { ACTOR_EN_RZ,           RI_SOUL_NPC_ROSA_SISTERS },
    // Sakon
    { ACTOR_EN_SUTTARI,      RI_SOUL_NPC_SAKON },
    // Shiro
    { ACTOR_EN_STONE_HEISHI, RI_SOUL_NPC_SHIRO },
    // Soldiers
    { ACTOR_EN_STOP_HEISHI,  RI_SOUL_NPC_SOLDIERS },
    { ACTOR_EN_HEISHI,       RI_SOUL_NPC_SOLDIERS },
    { ACTOR_EN_BAISEN,       RI_SOUL_NPC_SOLDIERS },
    // Spirit House Owner
    { ACTOR_EN_GB2,          RI_SOUL_NPC_SPIRIT_HOUSE_OWNER },
    // Swordsman
    { ACTOR_EN_KENDO_JS,     RI_SOUL_NPC_SWORDSMAN },
    // Talking Gibdos
    { ACTOR_EN_TALK_GIBUD,   RI_SOUL_NPC_TALKING_GIBDOS },
    // Tingle
    { ACTOR_EN_BAL,          RI_SOUL_NPC_TINGLE },
    // Toilet Hand
    { ACTOR_EN_BJT,          RI_SOUL_NPC_TOILET_HAND },
    // Toto
    { ACTOR_EN_TOTO,         RI_SOUL_NPC_TOTO },
    // Tourist Guide
    { ACTOR_EN_SHN,          RI_SOUL_NPC_TOURIST_GUIDE },
    // Townspeople - Mayor's Receptionist, Jugglers, Man in Tree, and Anju's Mother
    { ACTOR_EN_ANI,          RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_AH,           RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_JA,           RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_RECEPGIRL,    RI_SOUL_NPC_TOWNSPEOPLE },
    // Treasure Chest Shop Girl
    { ACTOR_EN_TAKARAYA,     RI_SOUL_NPC_TREASURE_CHEST_SHOP_GIRL },
    // Zoras - Pot Game, Lulu Fan, Stage Lights, and Band
    { ACTOR_EN_ZOT,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EN_ZOB,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EN_ZOD,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EFF_ZORABAND,    RI_SOUL_NPC_ZORAS },
};
// clang-format on

bool IsNpcSoulMissing(RandoItemId randoItemId) {
    if (randoItemId != RI_UNKNOWN) {
        return !Flags_GetRandoInf(NPC_SOUL_RI_TO_RANDO_INF(randoItemId));
    }
    return false;
}

bool IsSpecialCaseActor(Actor* actor, RandoItemId randoItemId) {
    s16 sceneId = gPlayState->sceneId;

    switch (randoItemId) {
        case RI_SOUL_NPC_KAFEI:
            if (sceneId == SCENE_IKANA || sceneId == SCENE_SECOM) {
                // Kafei shouldn't know to wait outside Sakon's hideout unless he witnessed Sakon selling to the
                // Curiosity Shop
                return IsNpcSoulMissing(RI_SOUL_NPC_SAKON) || IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY) ||
                       IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN);
            } else if (sceneId == SCENE_ALLEY) {
                // Kafei can't be delivered a letter if there's no postman to bring it.
                return IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN) && CURRENT_DAY == 2 && CURRENT_TIME > CLOCK_TIME(15, 0);
            }
            break;
        case RI_SOUL_NPC_SAKON:
            if (sceneId == SCENE_AYASHIISHOP || sceneId == SCENE_ICHIBA) {
                // Sakon can't sell the Bigger Bomb Bag without someone to steal from and sell to.
                return IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN) || IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY);
            } else if (sceneId == SCENE_BACKTOWN) {
                // Sakon doesn't wait on Bomb Shop Lady if she doesn't exist.
                return IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY);
            } else if (sceneId == SCENE_IKANA) {
                // Sakon doesn't open his hideout unless he can steal/sell Bigger Bomb Bag.
                return CURRENT_DAY == 3 && CURRENT_TIME >= CLOCK_TIME(18, 0) &&
                       (IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY) ||
                        IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN));
            }
            break;
        case RI_SOUL_NPC_BOMB_SHOP_LADY:
            if (sceneId == SCENE_BACKTOWN) {
                // For simplicity, she doesn't walk through North Clock Town if there's no one to steal from her.
                return IsNpcSoulMissing(RI_SOUL_NPC_SAKON);
            }
            break;
        case RI_SOUL_NPC_POSTMAN:
            if ((sceneId == SCENE_YADOYA || sceneId == SCENE_ICHIBA || sceneId == SCENE_CLOCKTOWER ||
                 sceneId == SCENE_TOWN) &&
                CURRENT_DAY == 1 && CURRENT_TIME >= CLOCK_TIME(13, 0) && CURRENT_TIME <= CLOCK_TIME(15, 0)) {
                // Postman can't deliver a letter if it was never mailed, or the recipient doesn't exist.
                return IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) || IsNpcSoulMissing(RI_SOUL_NPC_ANJU);
            }
            break;
        case RI_SOUL_NPC_CARPENTERS:
        case RI_SOUL_NPC_SOLDIERS:
            if (sceneId == SCENE_SONCHONOIE) {
                // Prevents crashing dialogue
                return IsNpcSoulMissing(RI_SOUL_NPC_MAYOR_DOTOUR) || IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS) ||
                       IsNpcSoulMissing(RI_SOUL_NPC_SOLDIERS);
            }
            break;
    }

    return false;
}

RandoItemId GetNpcSoulItem(ActorId actorId) {
    auto it = npcSoulMap.find(actorId);
    if (it != npcSoulMap.end()) {
        return it->second;
    }
    return RI_UNKNOWN;
}

bool ShouldPreventNpcUpdate(Actor* actor, RandoItemId randoItemId) {
    return randoItemId != RI_UNKNOWN && (IsNpcSoulMissing(randoItemId) || IsSpecialCaseActor(actor, randoItemId));
}

// Aliens appear as multiple other NPCs, and should not be drawn if the respective soul isn't had.
bool ShouldPreventEnInvadepohInit(Actor* actor) {
    u8 type = EN_INVADEPOH_GET_TYPE(actor);
    switch (type) {
        case EN_INVADEPOH_TYPE_ROMANI_SILENT:
        case EN_INVADEPOH_TYPE_ROMANI_NIGHT_1:
        case EN_INVADEPOH_TYPE_ROMANI_BARN:
        case EN_INVADEPOH_TYPE_ROMANI_REWARD:
        case EN_INVADEPOH_TYPE_ROMANI_NIGHT_3:
            return IsNpcSoulMissing(RI_SOUL_NPC_ROMANI);
        case EN_INVADEPOH_TYPE_DOG:
            return IsNpcSoulMissing(RI_SOUL_NPC_DOGS);
        case EN_INVADEPOH_TYPE_CREMIA_NIGHT_3:
            return IsNpcSoulMissing(RI_SOUL_NPC_CREMIA);
    }
    return false;
}

// All shops have the ACTOR_EN_OSSAN id, and need to be handled differently than most souls.
bool ShouldPreventShopkeepersInit(Actor* actor) {
    s16 sceneId = gPlayState->sceneId;
    if (sceneId == SCENE_8ITEMSHOP) {
        if (CURRENT_DAY != 3 && CURRENT_TIME < CLOCK_TIME(21, 0)) {
            return IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN);
        }
        return IsNpcSoulMissing(RI_SOUL_NPC_SHOPKEEPER_PARTTIMER);
    } else if (sceneId == SCENE_BOMYA) {
        return IsNpcSoulMissing(RI_SOUL_NPC_SHOPKEEPER_BOMB);
    } else if (sceneId == SCENE_GORONSHOP) {
        return IsNpcSoulMissing(RI_SOUL_NPC_SHOPKEEPER_GORON);
    } else if (sceneId == SCENE_BANDROOM) {
        return IsNpcSoulMissing(RI_SOUL_NPC_SHOPKEEPER_ZORA);
    }
}

bool ShouldPreventDekuFlowerInit(Actor* actor) {
    s16 sceneId = gPlayState->sceneId;
    s16 actorListIndex = GetActorListIndex(actor);
    if (sceneId == SCENE_CLOCKTOWER ||
        (sceneId == SCENE_20SICHITAI || sceneId == SCENE_20SICHITAI2) && actorListIndex == 5 ||
        sceneId == SCENE_11GORONNOSATO || sceneId == SCENE_11GORONNOSATO2 || sceneId == SCENE_BANDROOM ||
        sceneId == SCENE_IKANA && actorListIndex == 2) {
        return IsNpcSoulMissing(RI_SOUL_NPC_BUSINESS_SCRUBS);
    } else if (sceneId == SCENE_DEKUTES && (actorListIndex == 0 || actorListIndex == 1)) {
        return IsNpcSoulMissing(RI_SOUL_NPC_PLAYGROUND_SCRUBS);
    }
    return false;
}

bool ShouldPreventEnHorseInit(Actor* actor) {
    EnHorse* enHorse = (EnHorse*)actor;
    if (gPlayState->sceneId == SCENE_F01 && enHorse->type == HORSE_TYPE_DONKEY &&
        IsNpcSoulMissing(RI_SOUL_NPC_CREMIA)) {
        return true;
    }
    return false;
}

bool ShouldPreventComposerInit(Actor* actor) {
    if (POE_COMPOSER_IS_FLAT(actor)) {
        return IsNpcSoulMissing(RI_SOUL_NPC_FLAT);
    }
    return IsNpcSoulMissing(RI_SOUL_NPC_SHARP);
}

bool ShouldPreventEnSthInit(Actor* actor) {
    if (gPlayState->sceneId == SCENE_KINSTA1) {
        return IsNpcSoulMissing(RI_SOUL_NPC_SPIDER_HOUSE_SWAMP_MAN);
    }
    return IsNpcSoulMissing(RI_SOUL_NPC_SPIDER_HOUSE_OCEAN_MAN);
}

bool ShouldPreventEnSyatekiManInit(Actor* actor) {
    if (gPlayState->sceneId == SCENE_SYATEKI_MIZU) {
        return IsNpcSoulMissing(RI_SOUL_NPC_SHOOTING_GALLERY_TOWN);
    }
    return IsNpcSoulMissing(RI_SOUL_NPC_SHOOTING_GALLERY_SWAMP);
}

void Rando::ActorBehavior::InitNpcSoulsBehavior() {
    bool shouldRegister = IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS];

    // Handle actor update suppression

    COND_HOOK(ShouldActorDraw, shouldRegister, [](Actor* actor, bool* should) {
        ActorId actorId = (ActorId)actor->id;
        RandoItemId randoItemId = GetNpcSoulItem(actorId);
        if (ShouldPreventNpcUpdate(actor, randoItemId)) {
            *should = false;
            actor->shape.shadowDraw = nullptr;
        }
    });

    COND_HOOK(ShouldActorUpdate, shouldRegister, [](Actor* actor, bool* should) {
        ActorId actorId = (ActorId)actor->id;
        RandoItemId randoItemId = GetNpcSoulItem(actorId);

        if (randoItemId != RC_UNKNOWN) {
            if (ShouldPreventNpcUpdate(actor, randoItemId)) {
                *should = false;
                actor->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
            } else if (!actor->flags & ACTOR_FLAG_ATTENTION_ENABLED) {
                actor->flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            }
        }
    });

    // Cremia's donkeys shouldn't update if Cremia's soul isn't owned.
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_HORSE, ShouldPreventEnHorseInit(actor));

    // Prevent Alien types that take on the appearance of NPC's if the respective soul isn't owned.
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_INVADEPOH, ShouldPreventEnInvadepohInit(actor));

    // Shopkeepers are special.
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_OSSAN, ShouldPreventShopkeepersInit(actor));

    // Bombers Balloon
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_BOMBAL, IsNpcSoulMissing(RI_SOUL_NPC_BOMBERS));

    // Large Scrub Flowers
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_OBJ_ETCETERA, ShouldPreventDekuFlowerInit(actor));

    // Flat and Sharp
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_PO_COMPOSER, ShouldPreventComposerInit(actor));

    // Cursed Swamp Spider House Man
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_SSH, IsNpcSoulMissing(RI_SOUL_NPC_SPIDER_HOUSE_SWAMP_MAN));

    // Ocean and Swamp Spider House Men
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_STH, ShouldPreventEnSthInit(actor));

    // Shooting Gallery Guys
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_SYATEKI_MAN, ShouldPreventEnSyatekiManInit(actor));

    // Miscellaneous changes to accompany the presence/absense of various NPC's.

    // Modified MuteCarpenterSfx.cpp
    COND_ID_HOOK(ShouldActorInit, ACTOR_OBJ_SOUND, shouldRegister, [](Actor* actor, bool* should) {
        ObjSound* objSound = (ObjSound*)actor;
        s16 sceneId = gPlayState->sceneId;

        if (sceneId != SCENE_CLOCKTOWER && sceneId != SCENE_TOWN || !IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS)) {
            return;
        }

        if ((objSound->actor.params & OBJ_SOUND_ID_MASK) == 16) {
            *should = false;
        }
    });

    // Flat's Tomb relies on having the Flat soul. The tomb is made targetable by an action function, so supressing
    // updates is all that's needed here.
    COND_ID_HOOK(ShouldActorUpdate, ACTOR_BG_HAKA_TOMB, shouldRegister, [](Actor* actor, bool* should) {
        if (IsNpcSoulMissing(RI_SOUL_NPC_FLAT)) {
            *should = false;
        }
    });

    // Some doors should be manually locked if certain NPC souls are not owned. Adopting Dampe's door schedule keeps it
    // perpetually locked.
    COND_ID_HOOK(OnActorInit, ACTOR_EN_DOOR, shouldRegister, [](Actor* actor) {
        EnDoor* enDoor = (EnDoor*)actor;
        s16 sceneId = gPlayState->sceneId;

        if (sceneId == SCENE_33ZORACITY) {
            if (DOOR_GET_TRANSITION_ID(actor) < 4 && IsNpcSoulMissing(RI_SOUL_NPC_ZORAS)) {
                actor->params &= ~0x3FF;
                actor->params |= (ENDOOR_TYPE_SCHEDULE << 7) | ENDOOR_SCH_TYPE_DAMPES_HOUSE;
                enDoor->doorType = ENDOOR_TYPE_SCHEDULE;
                enDoor->typeVar.schType = ENDOOR_SCH_TYPE_DAMPES_HOUSE;
            }
        } else if (sceneId == SCENE_ALLEY) {
            if (CURRENT_DAY == 2 && (IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) || IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN)) ||
                CURRENT_DAY == 3 &&
                    (IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN) || IsNpcSoulMissing(RI_SOUL_NPC_SAKON) ||
                     IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY))) {
                actor->params &= ~0x7F;
                actor->params |= ENDOOR_SCH_TYPE_DAMPES_HOUSE;
                enDoor->typeVar.schType = ENDOOR_SCH_TYPE_DAMPES_HOUSE;
            }
        }
    });

    // Manually locked doors need to be manually unlocked.
    COND_ID_HOOK(OnActorUpdate, ACTOR_EN_DOOR, shouldRegister, [](Actor* actor) {
        EnDoor* enDoor = (EnDoor*)actor;
        EnDoorType doorType = (EnDoorType)ENDOOR_GET_TYPE(actor);
        s16 sceneId = gPlayState->sceneId;

        if (sceneId == SCENE_33ZORACITY) {
            if (DOOR_GET_TRANSITION_ID(actor) < 4 && doorType == ENDOOR_TYPE_SCHEDULE &&
                !IsNpcSoulMissing(RI_SOUL_NPC_ZORAS)) {
                actor->params &= ~0x3FF;
                actor->params |= (ENDOOR_TYPE_WHOLE_DAY << 7) | 0x7F;
                enDoor->doorType = ENDOOR_TYPE_WHOLE_DAY;
                enDoor->typeVar.halfDayCheck = 0x7f;
            }
        } else if (sceneId == SCENE_ALLEY) {
            EnDoorScheduleType scheduleType = (EnDoorScheduleType)ENDOOR_GET_TYPE_VAR(actor);
            if (scheduleType != ENDOOR_SCH_TYPE_LAUNDRY_POOL &&
                (CURRENT_DAY == 2 && !IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) && !IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN) ||
                 CURRENT_DAY == 3 && !IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN) &&
                     !IsNpcSoulMissing(RI_SOUL_NPC_SAKON) && !IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY))) {
                actor->params &= ~0x7F;
                actor->params |= ENDOOR_SCH_TYPE_LAUNDRY_POOL;
                enDoor->typeVar.schType = ENDOOR_SCH_TYPE_LAUNDRY_POOL;
            }
        }
    });

    COND_ID_HOOK(OnActorEntryHalfDaysBits, ACTOR_OBJ_HUGEBOMBIWA, shouldRegister,
                 [](ActorEntry* entry, s32* halfDayBits) {
                     // The Milk Road boulder shouldn't be broken if a carpenter doesn't exist to break it.
                     if (gPlayState->sceneId == SCENE_ROMANYMAE && IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS)) {
                         *halfDayBits = HALFDAYBIT_ALL;
                     }
                 });

    // When the player doesn't have Story Cutscenes skipped.
    COND_VB_SHOULD(VB_FULL_CREMIA_ESCORT, shouldRegister, {
        ObjUm* objUm = va_arg(args, ObjUm*);
        if (IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            *should = false;
            CutsceneManager_Stop(objUm->dyna.actor.csId);
            Audio_SetCutsceneFlag(false);
            // Keep misc Milk Run cutscenes from playing errantly.
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_31_80);
            gSaveContext.nextCutsceneIndex = 0;
            gPlayState->nextEntrance = ENTRANCE(TERMINA_FIELD, 13);
            gPlayState->transitionType = TRANS_TYPE_64;
            gSaveContext.nextTransitionType = TRANS_TYPE_FADE_WHITE;
            gPlayState->transitionTrigger = TRANS_TRIGGER_START;
            if (gSaveContext.save.timeSpeedOffset == -2) {
                gSaveContext.save.time += 0xE0B; // ~1 hour 19 min
            } else {
                gSaveContext.save.time += 0x1471; // ~1 hour 55 min
            }
        }
    });

    COND_ID_HOOK(OnSceneInit, SCENE_00KEIKOKU, shouldRegister, [](s8 sceneId, s8 spawnNum) {
        if (spawnNum == 13 && IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            CustomMessage::StartTextbox("You had an uneventful ride back to town.", { .textboxType = 2 });
        }
    });

    // Prevent Gorman Bros' gates from moving after warding off the aliens.
    COND_VB_SHOULD(VB_MOVE_GORMAN_GATES, shouldRegister, {
        if (IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            *should = false;
        }
    });
}

void RegisterAltSkipMilkCutscenes() {
    // When the player has Story Cutscenes skipped.
    COND_VB_SHOULD(VB_PLAY_TRANSITION_CS, CVAR && IS_RANDO, {
        if (gSaveContext.save.cutsceneIndex == 0x0 && gSaveContext.save.entrance == ENTRANCE(ROMANI_RANCH, 11) &&
            RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS] == RO_GENERIC_YES && IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            gSaveContext.save.cutsceneIndex = 0;
            gSaveContext.save.entrance = ENTRANCE(TERMINA_FIELD, 13);
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_31_80);
            if (gSaveContext.save.timeSpeedOffset == -2) {
                gSaveContext.save.time += 0x1199; // ~1 hour 39 min
            } else {
                gSaveContext.save.time += 0x1F1C; // ~2 hour 55 min
            }
        }
    });
}

static RegisterShipInitFunc initFunc(RegisterAltSkipMilkCutscenes, { CVAR_NAME, "IS_RANDO" });