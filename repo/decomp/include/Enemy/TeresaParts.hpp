#pragma once

#include "Types.hpp"

class TeresaNrvChase;
class TeresaNrvChaseEnd;
class TeresaNrvDie;
class TeresaNrvReaction;
class TeresaNrvReactionAppear;
class TeresaNrvReturnToArea;
class TeresaNrvShyEndWait;
class TeresaNrvShyStart;
class TeresaNrvShyWait;
class TeresaNrvWait;
class TeresaNrvWander;
namespace al { class IUseNerve; }
namespace al { class LiveActor; }

namespace al { f32 calcNerveEaseInRate(al::IUseNerve* user, s32 startStep, s32 endStep); } // 002185C8
namespace rp { void appearCountUpCoinThreeAbove(al::LiveActor* actor); } // 0027D34C

extern TeresaNrvChase sTeresaNrvChase;
extern TeresaNrvChaseEnd sTeresaNrvChaseEnd;
extern TeresaNrvWait sTeresaNrvWait;
extern TeresaNrvWander sTeresaNrvWander;
extern TeresaNrvShyStart sTeresaNrvShyStart;
extern TeresaNrvShyWait sTeresaNrvShyWait;
extern TeresaNrvShyEndWait sTeresaNrvShyEndWait;
extern TeresaNrvReaction sTeresaNrvReaction;
extern TeresaNrvReactionAppear sTeresaNrvReactionAppear;
extern TeresaNrvDie sTeresaNrvDie;
extern TeresaNrvReturnToArea sTeresaNrvReturnToArea;
