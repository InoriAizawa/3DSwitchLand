#pragma once

#include "Types.hpp"

class MysteryBoxStreetPass;
namespace al { class LayoutActor; }

namespace rp { void sendMysteryBox(MysteryBoxStreetPass* streetPass); } // 00257808
namespace rp { void setTimerNumber(al::LayoutActor* layout, s32 seconds); } // 00257858
namespace rp { bool isLastCastleCleared(); } // 002578AC
