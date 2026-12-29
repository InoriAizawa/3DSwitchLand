#include "Enemy/BrosStateAppear.hpp"

#include "Boss/KoopaCameras.hpp"
#include "Enemy/BrosStateAppearParam.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BrosStateAppearNrvJump.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void BrosStateAppear::kill()
{
    if (!mIsInvalidClipping) al::validateClipping(mActor);
    al::IUseStageSwitch* actor = (al::IUseStageSwitch*)(void*)mActor;
    if (actor) actor = (al::IUseStageSwitch*)((u8*)actor + 0xC);
    al::tryOnStageSwitchB(actor);
    mIsDead = true;
}

BrosStateAppear::BrosStateAppear(al::LiveActor* actor, const al::ActorInitInfo& info, al::LiveActor* weapon, sead::Vector3f* connectedTrans, bool isConnected)
{
    mActor = actor;
    mParam = NULL;
    mWeapon = weapon;
    mConnectedTrans = connectedTrans;
    mInitTrans = *&sead::Vector3f::zero;
    unk28 = 0.0f;
    mIsConnected = isConnected;
    mIsInvalidClipping = false;
    initNerve(&sBrosStateAppearNrvJump, 0);
    sead::Vector3f* trans = &al::getTrans(mActor);
    f32 x5 = trans->x;
    f32 y = trans->y;
    mInitTrans.z = trans->z;
    mInitTrans.x = x5;
    mInitTrans.y = y;
    void* p = operator new(4);
    if (p) {
        void* param = p;
        p = param;
        field<s32>(param, 0x0) = (s32)al::getActorParamF32(mActor, "\217\157\214\273\227\216\211\272\221\254\223\170" /* 出現落下速度 */);
    }
    mParam = (BrosStateAppearParam*)p;
}

void BrosStateAppear::appear()
{
    mIsDead = false;
    al::LiveActor* weapon = mWeapon;
    weapon->appear();
    al::invalidateClipping(mActor);
}
