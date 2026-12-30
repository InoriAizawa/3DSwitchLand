#pragma once

#include "Types.hpp"

class MysteryBoxData;

namespace rp { bool isMysteryBoxOrPresentEmpty(s32 serialIndex); } // 0016BE68
namespace rp { MysteryBoxData* openMysteryBox(s32 serialIndex); } // 0016BEF4
