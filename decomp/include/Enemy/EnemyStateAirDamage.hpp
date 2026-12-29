#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class EnemyStateAirDamageParam;
namespace al { class LiveActor; }

// An enemy that is trampled or hit in the air: it falls, bounces and lands.
// 0x14 bytes
class EnemyStateAirDamage : public al::NerveStateBase
{
public:
    EnemyStateAirDamage(al::LiveActor* actor); // 0025CC64
    virtual void appear(); // 00198AA4 v10
    virtual const char* getStartActionName() { return NULL; } // v20
    virtual const char* getFallActionName() { return NULL; } // v24
    virtual const char* getLandActionName() { return NULL; } // v28
    virtual bool isFallEnd(); // 0032D974 v2C
    virtual bool isTrampled(); // 0032D964 v30
    virtual bool isDie(); // 0032D96C v34
    bool tryLand(); // 00198BD8

    al::LiveActor* mActor; // C
    EnemyStateAirDamageParam* mParam; // 10
};
