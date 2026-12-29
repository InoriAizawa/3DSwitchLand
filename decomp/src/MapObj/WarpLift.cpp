#include "MapObj/WarpLift.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void* constructArray(void*, void*, s32, s32);

bool WarpLift::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f puppetTrans;
    sead::Vector3f transWork;
    bool isReceived = rp::isPlayerOnGround();
    if (isReceived) {
        if (rp::isMsgBindStart(msg)) {
            isReceived = true;
        } else {
            isReceived = rp::isMsgBindInit(msg);
            if (isReceived) {
                mPuppet = rp::startPlayerPuppet(self, other);
                transWork.setAdd(al::getTrans(this), mPuppetOffset);
                puppetTrans = transWork;
                rp::setPuppetTrans(mPuppet, puppetTrans);
                isReceived = true;
            }
        }
    }
    return isReceived;
}

void WarpLift::init(const al::ActorInitInfo& info)
{
    al::initNerveAction(this, "Wait", &sWarpLiftNerveActionCollector, 0);
    al::initActor(this, info);
    al::tryGetArg0(&mWaitFrame, info);
    s32 pointNum2 = al::calcLinkChildNum(info) + 1;
    mPointNum = pointNum2;
    void* transes = operator new[](pointNum2 * 0xC);
    if (transes) constructArray(transes, (void*)&constructVector3f, 0xC, pointNum2);
    s32 pointNum = mPointNum;
    mPointTranses = (sead::Vector3f*)transes;
    void* quats = operator new[](pointNum << 4);
    if (quats) constructArray(quats, (void*)&constructQuatf, 16, pointNum);
    mPointQuats = (sead::Quatf*)quats;
    sead::Vector3f* pointTranses = mPointTranses;
    sead::Vector3f* trans = &al::getTrans(this);
    pointTranses->x = trans->x;
    pointTranses->y = trans->y;
    pointTranses->z = trans->z;
    sead::Quatf* pointQuats = mPointQuats;
    sead::Quatf* quat = &al::getQuat(this);
    pointQuats->x = quat->x;
    pointQuats->y = quat->y;
    pointQuats->z = quat->z;
    pointQuats->w = quat->w;
    for (s32 i = 0; mPointNum - 1 > i; i++) {
        al::getLinksTransAndQuat(&mPointTranses[i + 1], &mPointQuats[i + 1], info, i);
    }
    al::invalidateHitSensor(this, "Bind");
    makeActorAppeared();
}

WarpLift::WarpLift(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mPointNum = 0;
    mWaitFrame = 0x1E;
    mPointTranses = NULL;
    mPointQuats = NULL;
    unk74 = 0;
    mPuppetOffset = *&sead::Vector3f::zero;
}
