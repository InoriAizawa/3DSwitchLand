#include "MapObj/FixMapParts.hpp"

#include "Boss/PunpunStateBattleFunction.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void FixMapParts::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector;
    f32 shadowLength;
    s32 isShowShadow[1];
    al::initActorPoseTQSV(this);
    initMapParts(info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
    al::initStageSwitchKill(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchKill(this);
    if (al::isExistShadow(this)) {
        sead::Vector3f* vector3f = al::getShadowSize(this, 0);
        s32 y = bits(vector3f->y);
        f32 z = vector3f->z;
        vector.x = vector3f->x;
        vector.y = flt(y);
        vector.z = z;
        shadowLength = flt(y);
        al::tryGetArg4(&shadowLength, info);
        vector.y = shadowLength;
        al::setShadowSize(this, vector, 0);
        field<u8>(isShowShadow, 0x0) = 1;
        al::tryGetArg5((bool*)isShowShadow, info);
        if (field<u8>(isShowShadow, 0x0) == 0) al::hideShadow(this);
    }
}

void FixMapParts::appear()
{
    al::LiveActor::appear();
    if (!mModelKeeper) return;
    al::tryStartActionIfExist(this, "Appear");
}

FixMapParts::FixMapParts(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

void FixMapParts::initMapParts(const al::ActorInitInfo& info)
{
    al::initMapPartsActorByPlacementName(this, info);
}
