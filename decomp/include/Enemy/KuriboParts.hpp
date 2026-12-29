#pragma once

#include "Types.hpp"

class KuriboNrvAttack;
class KuriboNrvBlowDown;
class KuriboNrvChase;
class KuriboNrvFind;
class KuriboNrvJumpOut;
class KuriboNrvPressDown;
class KuriboNrvWait;
class KuriboNrvWander;
class WalkerStateParam;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

namespace rp { void initItemCoinCollect(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0011C21C
namespace al { void setVelocityToGravity(al::LiveActor* actor, f32 speed); } // 001DEB94
namespace rp { bool isExistLinkCoinCollect(const al::ActorInitInfo& info); } // 002CF754

extern KuriboNrvWait sKuriboNrvWait;
extern KuriboNrvWander sKuriboNrvWander;
extern KuriboNrvJumpOut sKuriboNrvJumpOut;
extern KuriboNrvAttack sKuriboNrvAttack;
extern KuriboNrvFind sKuriboNrvFind;
extern KuriboNrvChase sKuriboNrvChase;
extern KuriboNrvPressDown sKuriboNrvPressDown;
extern KuriboNrvBlowDown sKuriboNrvBlowDown;
extern WalkerStateParam sKuriboWalkerStateParam;
