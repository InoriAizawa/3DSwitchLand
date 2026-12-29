#pragma once

#include "Types.hpp"

struct S_00279C84;
namespace al { class IUseAudioKeeper; }
namespace al { class IUseNerve; }

// 0x4 bytes, as far as is known
struct S_00279C84
{
    s32* unk0; // 0
};

namespace al { f32 calcNerveRate(al::IUseNerve* user, s32 startStep, s32 endStep); } // 00279C84
namespace al { f32 calcNerveValue(al::IUseNerve* user, s32 stepNum, f32 start, f32 end); } // 00279CE8
namespace al { bool isStep(al::IUseNerve* user, s32 step); } // 00279D0C
namespace al { void resetSeEmitterPosition(al::IUseAudioKeeper* user); } // 00279D34
