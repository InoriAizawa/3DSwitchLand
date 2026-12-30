#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class PunpunStateDown;
class PunpunStateDownNrvDown;
class PunpunStateDownParam;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
class PunpunStateDownParam
{
public:
    s32 mInterval; // 0
};

// 0x14 bytes
class PunpunStateDown : public al::NerveStateBase
{
public:
    PunpunStateDown(al::LiveActor* actor, const al::ActorInitInfo& info); // 00190604
    virtual void appear(); // 0027B4D0 v10
    void startPressDown(); // 00190530
    void startInAir(); // 0019053C
    void startByDeathArea(); // 001905A0

    al::LiveActor* mActor; // C
    PunpunStateDownParam* mParam; // 10
};

extern PunpunStateDownNrvDown sPunpunStateDownNrvDown;
