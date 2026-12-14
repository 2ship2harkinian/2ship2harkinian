#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/ShipInit.hpp"

#include "2s2h/Rando/Logic/Logic.h"

using namespace Rando::Logic;

// clang-format off
static RegisterShipInitFunc initFunc([]() {
	Regions[RR_OPENING_DUNGEON] = RandoRegion{ .sceneId = SCENE_OPENINGDAN,
		.checks = {
			CHECK(RC_OPENING_DUNGEON_CHEST, CAN_BE_DEKU),
		},
		.exits = { //     TO                                         FROM
			EXIT(ENTRANCE(CLOCK_TOWER_INTERIOR, 0),         ENTRANCE(OPENING_DUNGEON, 1), true),
		},
	};
}, {});
// clang-format on