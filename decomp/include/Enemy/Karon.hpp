#pragma once

#include "Enemy/IThrowable.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateJumpOut;
class Karon;
class KaronNrvBreak;
class KaronNrvChase;
class KaronNrvDown;
class KaronNrvLava;
class KaronNrvRecovery;
class KaronNrvTurn;
class KaronNrvWait;
class KaronNrvWander;
struct S_C_003D2434_70;
class WalkerStateChase;
class WalkerStateWander;
namespace al { class ActorInitInfo; }
namespace al { class AreaObj; }
namespace al { class AreaObjGroup; }
namespace al { class HitSensor; }

// 0xc bytes, as far as is known
struct S_C_003D2434_70
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// A dry bones: walks around, turns to a player it sees and chases them; what breaks it only breaks it for a while.
// 0x90 bytes
class Karon : public al::MapObjActor, public IThrowable
{
public:
    Karon(const sead::SafeString& name); // 002F81B0
    virtual void init(const al::ActorInitInfo& info); // 002F7F9C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002F7D40 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F7B04 v34
    virtual bool isEnableThrow(); // v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // v64
    void initNerveStates(); // 002F8080
    void updateVelocity(); // 002144DC
    bool isFaceToPlayer(); // 002F7E9C

    WalkerStateChase* mChaseState; // 64
    EnemyStateJumpOut* mJumpOutState; // 68
    WalkerStateWander* mWanderState; // 6C
    al::AreaObjGroup* mAreaObjGroup; // 70
    al::AreaObj* mAreaObj; // 74
    sead::Vector3f unk78; // 78
    sead::Vector3f mAreaNearestPos; // 84
};

extern KaronNrvWander sKaronNrvWander;
extern KaronNrvWait sKaronNrvWait;
extern KaronNrvTurn sKaronNrvTurn;
extern KaronNrvChase sKaronNrvChase;
extern KaronNrvBreak sKaronNrvBreak;
extern KaronNrvLava sKaronNrvLava;
extern KaronNrvRecovery sKaronNrvRecovery;
extern KaronNrvDown sKaronNrvDown;
