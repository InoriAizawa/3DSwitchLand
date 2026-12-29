#include "Boss/BunbunDamageTrackAppear.hpp"

#include "Boss/BunbunDamageTrack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BunbunDamageTrackNrvBurn.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void BunbunDamageTrack::appearAt(const sead::Matrix34f& mtx)
{
    copyMatrix(&mEffectMtx, (sead::Matrix34f*)&mtx);
    sead::Vector3f* vector3f = al::getTransPtr(this);
    vector3f->x = mEffectMtx.m[0][3];
    vector3f->y = mEffectMtx.m[1][3];
    vector3f->z = mEffectMtx.m[2][3];
    appear();
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "BunbunDamageTrack", NULL);
    al::setNerve(this, &sBunbunDamageTrackNrvBurn);
}
