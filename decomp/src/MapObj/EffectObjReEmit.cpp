#include "MapObj/EffectObjReEmit.hpp"

#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/FileLoaderIsExist.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EffectObjReEmit::endClipped()
{
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
    al::LiveActor::endClipped();
}

void EffectObjReEmit::startClipped()
{
    al::deleteEffect(&((al::IUseEffectKeeper&)*this), "Wait");
    al::LiveActor::startClipped();
}

void EffectObjReEmit::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
}

void EffectObjReEmit::init(const al::ActorInitInfo& info)
{
    const char* b1c;
    b1c = NULL;
    al::tryGetObjectName(&b1c, info);
    sead::FormatFixedSafeString<128> string("ObjectData/%s.szs", b1c);
    if (!al::isExistFile(string)) {
        al::initActorWithArchiveName(this, info, "EffectObj", NULL);
    } else {
        al::initActor(this, info);
    }
    al::initActorEffectKeeper(this, info, b1c);
    al::makeMtxSRT(&mBaseMtx, this);
    al::trySyncStageSwitchAppear(this);
}

void EffectObjReEmit::kill()
{
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "Wait");
    al::LiveActor::kill();
}

EffectObjReEmit::EffectObjReEmit(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    nn::math::MTX34Copy(&mBaseMtx, &sIdentityMatrix34);
}

sead::Matrix34f* EffectObjReEmit::getBaseMtx()
{
    return &mBaseMtx;
}
