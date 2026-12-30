#pragma once

#include "Types.hpp"

namespace nngx { class DirtyFlags; }

namespace nngx { void markFramebufferDirty(s32* dirtyFlags); } // 00108684
namespace nngx { void writeDefaultRegisters(s32* dirtyFlags); } // 00108690
namespace nngx { void resetLightingState(nngx::DirtyFlags* state); } // 00108F74
