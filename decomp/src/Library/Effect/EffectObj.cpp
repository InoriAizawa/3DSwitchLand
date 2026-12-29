#include "Library/Effect/EffectObj.hpp"

#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectObjTypes.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/FileLoaderIsExist.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SeHoldWithParam.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::EffectObj::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::makeMtxSRT(&mBaseMtx, this);
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
}

void al::EffectObj::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    objectName = NULL;
    al::tryGetObjectName(&objectName, info);
    const char* effectName = objectName;
    sead::FormatFixedSafeString<128> archivePath("ObjectData/%s.szs", effectName);
    if (!al::isExistFile(archivePath)) {
        al::initActorWithArchiveName(this, info, "EffectObj", NULL);
    } else {
        al::initActor(this, info);
    }
    al::initActorEffectKeeper(this, info, effectName);
    al::makeMtxSRT(&mBaseMtx, this);
    al::trySyncStageSwitchAppear(this);
}

void initActorEffectObj(al::EffectObj* actor, const al::ActorInitInfo& info, const char* effectName)
{
    s32 ba8[38];
    new (ba8) sead::FormatFixedSafeString<128>("ObjectData/%s.szs", effectName);
    if (!al::isExistFile(*(sead::SafeString*)ba8)) {
        al::initActorWithArchiveName(actor, info, "EffectObj", NULL);
    } else {
        al::initActor(actor, info);
    }
    al::initActorEffectKeeper(actor, info, effectName);
    al::makeMtxSRT(&actor->mBaseMtx, actor);
    al::trySyncStageSwitchAppear(actor);
}

void al::EffectObj::kill()
{
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "Wait");
    al::LiveActor::kill();
}

void al::EffectObj::control()
{
    al::makeMtxSRT(&mBaseMtx, this);
    al::tryHoldSeWithParam(&((al::IUseAudioKeeper&)*this), "Wait", 2);
}

al::EffectObj::EffectObj(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    nn::math::MTX34Copy(&mBaseMtx, &sIdentityMatrix34);
}

sead::Matrix34f* al::EffectObj::getBaseMtx()
{
    return &mBaseMtx;
}
