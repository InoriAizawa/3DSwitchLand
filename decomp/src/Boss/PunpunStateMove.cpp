#include "Boss/PunpunMovePoint.hpp"

#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunStateMove.hpp"
#include "Boss/PunpunStateMoveJumpStart.hpp"
#include "Boss/PunpunStateMoveParam.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorStateParabolicMove.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateMoveNrvJumpStart.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// A linked object with Arg0 = 0 is never chosen; one with Arg1 set is only enabled later. Without links the boss stays where it is.
void PunpunStateMove::initPoints(const al::ActorInitInfo& info)
{
    s32 arg0;
    s32 arg1[2];
    s32 z;
    s32 linkNum = al::calcLinkChildNum(info);
    if (linkNum <= 0) {
        mPoints.setBuffer(1, operator new[](4));
        void* selfPoint = operator new(32);
        sead::Vector3f* trans = &al::getTrans(mActor);
        s32 x21 = bits(trans->x);
        s32 y = bits(trans->y);
        field<s32>(selfPoint, 0x8) = bits(trans->z);
        field<s32>(selfPoint, 0x0) = x21;
        field<s32>(selfPoint, 0x4) = y;
        sead::Quatf* quat = &al::getQuat(mActor);
        s32 x26 = bits(quat->x);
        s32 y2 = bits(quat->y);
        z = bits(quat->z);
        field<s32>(selfPoint, 0x18) = bits(quat->w);
        field<s32>(selfPoint, 0xC) = x26;
        field<s32>(selfPoint, 0x10) = y2;
        field<s32>(selfPoint, 0x14) = z;
        field<u8>(selfPoint, 0x1C) = 1;
        field<u8>(selfPoint, 0x1D) = 0;
        s32 selfPointNum = mPoints.mPtrNum;
        if (selfPointNum < mPoints.mPtrNumMax) {
            mPoints.mPtrs[selfPointNum] = selfPoint;
            mPoints.mPtrNum++;
        }
        mCurrentPoint = (PunpunMovePoint**)mPoints.mPtrs;
        return;
    }
    mPoints.setBuffer(linkNum, operator new[](linkNum << 2));
    s32 i = 0;
    do {
        al::ByamlIter byamlIter;
        al::getLinksInfoByIndex(&byamlIter, info, i);
        arg0 = -1;
        al::tryGetArg0(&arg0, byamlIter);
        void* point = operator new(32);
        al::getLinksTransAndQuat((sead::Vector3f*)point, (sead::Quatf*)((u8*)point + 0xC), info, i);
        field<u8>(point, 0x1D) = arg0 == 0 ? 1 : 0;
        field<s32>(arg1, 0x0) = -1;
        al::tryGetArg1((s32*)arg1, byamlIter);
        field<u8>(point, 0x1C) = field<s32>(arg1, 0x0) == -1 ? 1 : 0;
        s32 pointNum = mPoints.mPtrNum;
        if (pointNum < mPoints.mPtrNumMax) {
            mPoints.mPtrs[pointNum] = point;
            mPoints.mPtrNum++;
        }
        i++;
    } while (i < linkNum);
    void** ptrs = mPoints.mPtrs;
    void** pointsEnd = &ptrs[mPoints.mPtrNum];
    for (;;) {
        if (ptrs == pointsEnd) return;
        void* enabledPoint = *ptrs;
        if (field<u8>(enabledPoint, 0x1C) != 0 && field<u8>(enabledPoint, 0x1D) == 0) break;
        ptrs = &ptrs[1];
    }
    mCurrentPoint = (PunpunMovePoint**)ptrs;
}

void PunpunStateMove::enableAllPoints()
{
    void** ptrs = mPoints.mPtrs;
    while (ptrs != &mPoints.mPtrs[mPoints.mPtrNum]) {
        void* point = *ptrs;
        ptrs = &ptrs[1];
        field<u8>(point, 0x1C) = 1;
    }
}

void PunpunStateMove::kill()
{
    mIsRecoverShell = false;
    mIsDead = true;
}

void PunpunStateMove::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, mIsRecoverShell ? (al::Nerve*)&sPunpunStateMoveNrvJumpStartRecoverShell : &sPunpunStateMoveNrvJumpStart);
}

PunpunStateMove::PunpunStateMove(al::MapObjActor* actor, const al::ActorInitInfo& info, PunpunBoomerang* boomerang)
{
    mActor = actor;
    mPoints.mPtrNum = 0;
    mPoints.mPtrNumMax = 0;
    mPoints.mPtrs = NULL;
    mCurrentPoint = NULL;
    mParabola = new al::ActorStateParabolicMove(actor, true);
    mIsRecoverShell = false;
    mBoomerang = boomerang;
    initNerve(&sPunpunStateMoveNrvJumpStart, 0);
    void* p3 = operator new(0xC);
    if (p3) {
        al::LiveActor* actor2 = mActor;
        void* p4 = p3;
        field<s32>(p4, 0x0) = (s32)al::getActorParamF32(actor2, "\225\372\225\250\220\374\210\332\223\256[\215\305\221\345\215\202\202\263]" /* 放物線移動[最大高さ] */);
        field<s32>(p4, 0x4) = (s32)al::getActorParamF32(actor2, "\225\372\225\250\220\374\210\332\223\256[\221\254\223\170]" /* 放物線移動[速度] */);
        p3 = p4;
        field<s32>(p4, 0x8) = (s32)al::getActorParamF32(actor2, "\203\127\203\203\203\223\203\166\221\117[\223\135\211\361\221\254\223\170]" /* ジャンプ前[転回速度] */);
    }
    mParam = (PunpunStateMoveParam*)p3;
    initPoints(info);
}
