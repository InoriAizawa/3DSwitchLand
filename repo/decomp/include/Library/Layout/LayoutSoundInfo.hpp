#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }

namespace al { bool tryGetLayoutSoundInfo(const al::ByamlIter& initInfo, const char**name, s32* maxSound); } // 001E795C
