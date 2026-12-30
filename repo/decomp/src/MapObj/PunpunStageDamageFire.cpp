#include "MapObj/PunpunStageDamageFire.hpp"

#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PunpunStageDamageFireNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PunpunStageDamageLine.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BA41C;
extern s32 data_003BA420;
extern u8 data_003F1DC8[];

void PunpunStageDamageFire::init(const al::ActorInitInfo& info)
{
    sead::Vector3f offset;
    sead::Vector3f rotate;
    sead::Vector3f lineTrans;
    sead::Vector3f vector;
    PunpunStageDamageLine* line;
    al::initActor(this, info);
    al::initNerve(this, &sPunpunStageDamageFireNrvWait, 0);
    al::calcActorMtx(&mSeMtx, this);
    al::initActorSeKeeper(this, sead::SafeString("PunpunStageDamageFire"), 4, al::getTransPtr(this), &mSeMtx);
    for (s32 i = 0; i < 4; i++) {
        s32 info_ = i * 0x14 + (s32)data_003F1DC8;
        line = new PunpunStageDamageLine(field<f32>(info_, 0xC));
        vcall<void>(line, 0x4, (s32)&info);
        sead::Vector3f* trans = &al::getTrans(this);
        f32 offsetY = field<f32>(info_, 0x4);
        f32 offsetZ = field<f32>(info_, 0x8);
        sead::Vector3f* vector3f2 = trans;
        offset.x = field<f32>(info_, 0x0);
        offset.y = offsetY;
        offset.z = offsetZ;
        vector.setAdd(*vector3f2, offset);
        lineTrans = vector;
        al::setTrans((al::LiveActor*)line, lineTrans);
        rotate = *&sead::Vector3f::zero;
        al::tryGetRotate(&rotate, info);
        rotate.y += field<f32>(info_, 0x10);
        al::updatePoseRotate((al::LiveActor*)line, rotate);
        (line)->updateLine();
        mDamageLines.pushBack(line);
    }
    al::trySyncStageSwitchAppearOnly(this);
    al::trySyncStageSwitchKill(this);
}

void PunpunStageDamageFire::kill()
{
    al::deleteEffect(&((al::IUseEffectKeeper&)*this), "Wait");
    PunpunStageDamageLine** line = mDamageLines.ptrs();
    PunpunStageDamageLine** lineEnd = &line[mDamageLines.mPtrNum];
    s32 v3 = data_003BA420;
    s32 v4 = data_003BA41C;
    while (line != lineEnd) {
        s32 v5 = (s32)((u8*)*line + (v3 >> 1));
        ((void (*)(s32, s32))((v3 & 1) == 0 ? v4 : field<s32>(field<s32>(v5, 0x0), v4)))(v5, v5);
        line = &line[1];
    }
    al::LiveActor::kill();
}

PunpunStageDamageFire::PunpunStageDamageFire(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mDamageLines.mPtrNum = 0;
    mDamageLines.mPtrNumMax = 0;
    mDamageLines.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mDamageLines)->setBuffer(4, (u8*)this + 0x6C);
}

// Sets the start and the end of the line from the actor's position and front.
void PunpunStageDamageLine::updateLine()
{
    sead::Vector3f vector2;
    sead::Vector3f lineVec;
    sead::Vector3f vector;
    sead::Vector3f* start = &al::getTrans(this);
    sead::Vector3f* trans = &al::getTrans(this);
    sead::Vector3f* front = &al::getFront(this);
    vector.setMul(*front, mLength);
    lineVec = vector;
    vector2.setAdd(*trans, lineVec);
    f32 endX = vector2.x;
    f32 endY = vector2.y;
    f32 endZ = vector2.z;
    mStart.x = start->x;
    mStart.y = start->y;
    mStart.z = start->z;
    mEnd.x = endX;
    mEnd.y = endY;
    mEnd.z = endZ;
}

void PunpunStageDamageFireNrvWait::execute(al::NerveKeeper* a1)
{
    PunpunStageDamageFire* host = (PunpunStageDamageFire*)a1->mHost;
    if (al::isFirstStep(host)) al::emitEffect(&((al::IUseEffectKeeper&)*host), "Wait", NULL);
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvPunpunStageDamageFireBurn", 2);
}
