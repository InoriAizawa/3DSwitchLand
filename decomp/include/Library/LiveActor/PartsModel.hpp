#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class PartsModel; }

// A model that goes with a joint of another actor, and is hidden when that one is dead or clipped.
// 0x88 bytes
class al::PartsModel : public al::LiveActor
{
public:
    PartsModel(const char* name); // 002627A8
    virtual void makeActorAppeared(); // 001BCA54 v10
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001BC7F8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001BC62C v34
    virtual void control(); // 001BC650 v4C
    void updatePose(); // 001BC720
    void initPartsModel(al::LiveActor* parent, const al::ActorInitInfo& info, const char* archiveName, sead::Matrix34f* parentMtx); // 0027ED24
    void initPartsModelByFixFile(al::LiveActor* parent, const al::ActorInitInfo& info, const char* archiveName, const char* initFileSuffix, const char* fixFileSuffix); // 001BC898
    void initPartsModelBySuffix(al::LiveActor* parent, const al::ActorInitInfo& info, const char* archiveName, const char* initFileSuffix, sead::Matrix34f* parentMtx); // 001BC818

    al::LiveActor* mParentActor; // 60
    sead::Matrix34f* mParentMtx; // 64
    bool mIsUseLocalPose; // 68
    u8 unk69[0x3];
    sead::Vector3f mLocalTrans; // 6C
    sead::Vector3f mLocalRotate; // 78
    bool mIsHiddenWithParent; // 84
    u8 unk85[0x3];
};
