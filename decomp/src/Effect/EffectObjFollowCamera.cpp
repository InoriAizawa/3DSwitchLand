#include "Effect/EffectObjFollowCamera.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/FileLoaderIsExist.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EffectObjFollowCamera::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    objectName = NULL;
    al::tryGetObjectName(&objectName, info);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    sead::FormatFixedSafeString<128> archivePath("ObjectData/%s.szs", objectName);
    if (!al::isExistFile(archivePath)) {
        al::initActorWithArchiveName(this, info, "EffectObj", NULL);
    } else {
        al::initActor(this, info);
    }
    al::initActorEffectKeeper(this, info, objectName);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "Wait", &mCameraMtx);
    al::trySyncStageSwitchAppear(this);
}

void EffectObjFollowCamera::kill()
{
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "Wait");
    al::validateClipping(this);
    al::LiveActor::kill();
}

void EffectObjFollowCamera::appear()
{
    al::LiveActor::appear();
    al::invalidateClipping(this);
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
}

void EffectObjFollowCamera::control()
{
    invertMatrix(&mCameraMtx, al::getSceneCameraViewMtxPtr());
}

EffectObjFollowCamera::EffectObjFollowCamera(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    nn::math::MTX34Copy(&mCameraMtx, &sIdentityMatrix34);
}
