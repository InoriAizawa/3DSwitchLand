#pragma once

#include "Types.hpp"

namespace al { namespace NrvFallMapParts { class FallMapPartsNrvAppear; } }
namespace al { namespace NrvFallMapParts { class FallMapPartsNrvEnd; } }
namespace al { namespace NrvFallMapParts { class FallMapPartsNrvFall; } }
namespace al { namespace NrvFallMapParts { class FallMapPartsNrvFallSign; } }
namespace al { namespace NrvFallMapParts { class FallMapPartsNrvWait; } }

namespace al { s32 isMsg52(u32 a1); } // 001E13A8

extern al::NrvFallMapParts::FallMapPartsNrvAppear sFallMapPartsNrvAppear;
extern al::NrvFallMapParts::FallMapPartsNrvWait sFallMapPartsNrvWait;
extern al::NrvFallMapParts::FallMapPartsNrvFallSign sFallMapPartsNrvFallSign;
extern al::NrvFallMapParts::FallMapPartsNrvFall sFallMapPartsNrvFall;
extern al::NrvFallMapParts::FallMapPartsNrvEnd sFallMapPartsNrvEnd;
