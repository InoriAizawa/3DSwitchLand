#include "Item/ItemStateOnGround.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Npc/PeachForEndRoll.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PeachForEndRoll::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Peach", "Demo");
    sead::Quatf* quatf = &al::getQuat(this);
    mBaseQuat.x = quatf->x;
    mBaseQuat.y = quatf->y;
    mBaseQuat.z = quatf->z;
    mBaseQuat.w = quatf->w;
    sead::Vector3f* vector3f = &al::getTrans(this);
    mBaseTrans.x = vector3f->x;
    mBaseTrans.y = vector3f->y;
    mBaseTrans.z = vector3f->z;
    mMtxConnector = new al::MtxConnector();
    makeActorDead();
}

PeachForEndRoll::PeachForEndRoll(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 z;
    f32 y;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mBaseQuat.x = sead::Quatf::unit.x;
    mBaseQuat.y = x5;
    mBaseQuat.z = x6;
    mBaseQuat.w = x7;
    f32 x8 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mMtxConnector = NULL;
    mBaseTrans.x = x8;
    mBaseTrans.y = y;
    mBaseTrans.z = z;
}

void PeachForEndRoll::control()
{
    al::setQuat(this, mBaseQuat);
    al::setTrans(this, mBaseTrans);
    sead::Vector3f* vector3f = al::getTransPtr(this);
    sead::Quatf* quatf = al::getQuatPtr(this);
    mMtxConnector->multQT(quatf, vector3f);
}
