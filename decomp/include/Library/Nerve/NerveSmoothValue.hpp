#pragma once

#include "Types.hpp"

namespace al { class IUseNerve; }
namespace al { class JointScaler; }
namespace al { class LiveActor; }

namespace al { f32 calcNerveSmoothValue(al::IUseNerve* user, s32 startStep, s32 endStep, f32 start, f32 end); } // 001E3128
namespace rp { void createSceneResourceHeap(const char* stageName); } // 001E3150
namespace al { al::JointScaler* initJointScaler(al::LiveActor* actor, bool* isValid, s32 maxJointNum); } // 001E3220
