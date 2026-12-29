#pragma once

#include "Types.hpp"

namespace al { class IUseNerve; }

namespace al { f32 calcNerveUpDownValue(al::IUseNerve* user, s32 upStep, s32 keepStep, s32 downStep, f32 value); } // 00218528
namespace al { bool isMsg10(u32 msg); } // 002185B8
