#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class LayoutActor; }
namespace al { class LayoutInitInfo; }

namespace rp { void addButton(ButtonGroup* group, al::LayoutActor* layout, const char* paneName, const char* name, s32 id, const char* seName); } // 0027E280
namespace rp { ButtonGroup* createButtonGroup(al::LayoutInitInfo* info); } // 0027E2F0
