#pragma once

#include "Types.hpp"

namespace al { class BgmDirectorNrvPlay; }

namespace al { void pauseStageBgm(s32 fadeFrames); } // 001D5718
namespace al { void resumeBeatStageBgm(); } // 001D573C

extern al::BgmDirectorNrvPlay sBgmDirectorNrvPlay;
