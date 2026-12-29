#pragma once

#include "Demo/StartEvent.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoSceneObjHolder;
class SoundListenerChanger;
class StartEventBattleShip;
class StartEventBattleShipNrvDemo;
class StartEventBattleShipNrvEnd;
class StartEventBattleShipNrvStandBy;
class StartEventBattleShipNrvWipeClose;
namespace al { class ActorInitInfo; }
namespace al { class WipeSimple; }

// The short scenes on and around the airships: a demo between two wipes, chosen by the object's name.
// 0x80 bytes
class StartEventBattleShip : public StartEvent
{
public:
    StartEventBattleShip(const sead::SafeString& a1); // 00154664
    virtual void init(const al::ActorInitInfo& info); // 00154438 v04
    virtual void appear(); // 00154628 v0C
    virtual bool isUseCinemaFrame(); // 003286C0 v64
    virtual bool isDrawPlayerShadowFirst(); // 003286C8 v70

    DemoSceneObjHolder* mDemoObjHolder; // 60
    al::WipeSimple* mWipeUpper; // 64
    al::WipeSimple* mWipeLower; // 68
    SoundListenerChanger* mSoundListenerChanger; // 6C
    s32 mBgmType; // 70
    s32 mStageSeType; // 74
    const char* mSoundListenerName; // 78
    bool mIsDrawPlayerShadowFirst; // 7C
    bool mIsUseFog; // 7D
    u8 unk7E[0x2];
};

namespace al { void validateFog(); } // 001D7AC0

extern StartEventBattleShipNrvStandBy sStartEventBattleShipNrvStandBy;
extern StartEventBattleShipNrvDemo sStartEventBattleShipNrvDemo;
extern StartEventBattleShipNrvWipeClose sStartEventBattleShipNrvWipeClose;
extern StartEventBattleShipNrvEnd sStartEventBattleShipNrvEnd;
