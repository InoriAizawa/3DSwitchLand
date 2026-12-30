#pragma once

#include "Enemy/IUseEnemyCounter.hpp"
#include "Enemy/TeresaType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyCounter;
namespace al { class ActorInitInfo; }
namespace al { class AreaObj; }
namespace al { class AreaObjGroup; }
namespace al { class HitSensor; }

// All three kinds of Boo that chase the player: its three names in the actor list differ in size and tail; it stays inside its areas, if it has any.
// 0xb4 bytes
class Teresa : public al::MapObjActor, public IUseEnemyCounter
{
public:
    Teresa(const sead::SafeString& name); // 0026D950
    virtual void init(const al::ActorInitInfo& info); // 0030A70C v04
    virtual void appear(); // 0030AA00 v0C
    virtual void kill(); // 0030A92C v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030A568 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030A3C4 v34
    virtual void control(); // 0030AA3C v4C
    virtual void setEnemyCounter(EnemyCounter* counter); // 0030AE34 v60
    virtual bool isEnemyDead(); // v64
    void setAreaGroup(al::AreaObjGroup* areaGroup); // 0030A6EC
    bool tryStayInArea(al::AreaObj* area); // 002185D8
    bool isFindPlayer(); // 002186E8
    void updateVelocity(); // 0021874C
    void exeChase(); // 0030AE44
    void exeWander(); // 0030B2F4

    al::AreaObjGroup* mAreaGroup; // 64
    al::AreaObj* mArea; // 68
    sead::Vector3f mAreaTrans; // 6C
    sead::Vector3f mAreaEdgePos; // 78
    sead::Vector3f mInitTrans; // 84
    sead::Vector3f mPlayerTrans; // 90
    s32 mCoinNum; // 9C
    u8 unkA0[0x4];
    TeresaType mType; // A4
    EnemyCounter* mEnemyCounter; // A8
    s32 mReactionTimer; // AC
    s32 mMoveType; // B0
};
