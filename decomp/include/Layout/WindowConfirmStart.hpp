#pragma once

#include "Item/ItemType.hpp"
#include "Types.hpp"

namespace al { class LayoutActor; }

namespace rp { void startWindowConfirm(al::LayoutActor* window, const char* messageLabel); } // 002CD5D8
namespace rp { const char* getItemAppearSeName(ItemType itemType, s32 kind); } // 002CD6DC
