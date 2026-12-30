#pragma once

#include "Raw.hpp"

class StartEvent;

namespace rp { StartEvent* createStartEventBattleShip(const char* name); } // 0039AEAC
namespace rp { StartEvent* createStartEventDoor(const char* name); } // 0039AEE4
namespace rp { StartEvent* createStartEventHurryUp(const char* name); } // 0039AF1C
namespace rp { StartEvent* createStartEventFirstStage(const char* name); } // 0039AF54
namespace rp { StartEvent* createStartEventLuigiPrison(const char* name); } // 0039AF8C
