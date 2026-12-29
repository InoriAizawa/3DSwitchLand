#pragma once

#include "Types.hpp"

namespace al { class SimpleLayoutAppearWaitEndNrvEnd; }
namespace al { class SimpleLayoutAppearWaitEndNrvWait; }

namespace rp { void onSessionFlag(const char* flagName); } // 002744DC
namespace rp { void stopBgm(s32 frames); } // 00274554
namespace rp { void validateGuideView3D(); } // 00274570
namespace rp { void resumeAllBgm(s32 fadeFrames); } // 00274590
namespace rp { void invalidateGuideView3D(); } // 002746D4
namespace rp { bool isPlayerBlinkFigure(); } // 002746F4
namespace rp { bool isPlayerBind(); } // 00274710
namespace rp { bool isPadTriggerStartOrSelect(s32 port); } // 0027472C

extern al::SimpleLayoutAppearWaitEndNrvWait sSimpleLayoutAppearWaitEndNrvWait;
extern al::SimpleLayoutAppearWaitEndNrvEnd sSimpleLayoutAppearWaitEndNrvEnd;
