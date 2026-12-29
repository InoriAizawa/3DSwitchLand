#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class ButtonBase;
namespace al { class LayoutActor; }

namespace rp { ButtonBase* createButton(al::LayoutActor* layout, const char* paneName, const char* name, bool isNoTouch, bool isStartAppear); } // 00195D5C

extern u8 data_003CEF50[];
