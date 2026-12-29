#pragma once


class TreeANrvRollingAttack;
class TreeANrvRollingAttackCoin;
class TreeANrvShake;
class TreeANrvWait;
class TreeAPlayerBinderNrvLand;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

namespace rp { void initItemPatapataWing(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0011C518
namespace rp { void initItemFireFlowerAndKinokoSuper(al::LiveActor* actor, const al::ActorInitInfo& info); } // 002D0D24
namespace rp { void initItemBoomerangFlowerAndKinokoSuper(al::LiveActor* actor, const al::ActorInitInfo& info); } // 002D1378

extern TreeANrvWait sTreeANrvWait;
extern TreeANrvRollingAttack sTreeANrvRollingAttack;
extern TreeANrvShake sTreeANrvShake;
extern TreeANrvRollingAttackCoin sTreeANrvRollingAttackCoin;
extern TreeAPlayerBinderNrvLand sTreeAPlayerBinderNrvLand;
