#pragma once

#include "Types.hpp"

namespace al { class IUseAudioKeeper; }
namespace al { class IUseNerve; }
namespace al { class IUseStageSwitch; }
namespace al { class LiveActor; }

namespace al { bool isIntervalStep(al::IUseNerve* user, s32 interval); } // 00256B50
namespace al { f32 calcNerveSmoothValue(al::IUseNerve* user, s32 stepNum, f32 start, f32 end); } // 00256B80
namespace al { void startHitReactionAppear(al::LiveActor* actor); } // 00256BA8
namespace al { f32 calcNerveEaseValue(al::IUseNerve* user, s32 stepMax, f32 start, f32 end); } // 00256BB8
namespace al { void onStageSwitchA(al::IUseStageSwitch* user); } // 00256BE0
namespace al { bool isValidAudioKeeper(al::IUseAudioKeeper* user); } // 00256C28
