#include "Library/Effect/Effect.hpp"

#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Effect/EffectEmitterMtx.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::Effect::deleteEmitters()
{
    for (s32 i = 0; mEmitterNum > i; i++) {
        mEmitters[i]->tryDelete(true);
    }
    mIsEmitting = false;
}

bool al::Effect::update()
{
    sead::Vector3f offsetPos;
    sead::Matrix34f offsetMtx;
    s32 isUpdated = 0;
    s32 i = isUpdated;
    if (mEmitterNum > 0) {
        do {
            al::EffectEmitter* emitter = mEmitters[i];
            if (emitter->isAlive()) {
                al::EffectInfo* info = mInfo;
                if (info->mIsFollowMtx) {
                    sead::Matrix34f* followMtx = mFollowMtx;
                    if (!info->mIsExistPosOffset) {
                        al::setEmitterMtx(emitter, info, followMtx);
                    } else {
                        transformVector(&offsetPos, followMtx, &info->mPosOffset);
                        nn::math::MTX34Copy(&offsetMtx, followMtx);
                        offsetMtx.m[0][3] = offsetPos.x;
                        offsetMtx.m[1][3] = offsetPos.y;
                        offsetMtx.m[2][3] = offsetPos.z;
                        al::setEmitterMtx(emitter, info, &offsetMtx);
                    }
                    isUpdated = 1;
                }
                al::EffectInfo* info2 = mInfo;
                if (info2->mIsFollowPos) {
                    al::updateEffectEmitterMtx(emitter, info2, mTransPtr, mFollowMtx);
                    isUpdated = 1;
                }
            }
            i++;
        } while (mEmitterNum > i);
    }
    return isUpdated;
}

void al::setEffectNamedMtxPtr(al::IUseEffectKeeper* user, const char* effectName, sead::Matrix34f* mtx)
{
    al::Effect* effect = user->getEffectKeeper()->findEffect(effectName);
    effect->mFollowMtx = mtx;
    effect->mTransPtr = NULL;
    field<u8>(effect->mInfo, 0x43) = 1;
}

void al::setEffectFollowPosPtr(al::IUseEffectKeeper* user, const char* name, sead::Vector3f* pos)
{
    al::Effect* effect = user->getEffectKeeper()->findEffect(name);
    effect->mTransPtr = pos;
    effect->mFollowMtx = NULL;
    effect->mInfo->mIsSetFollowPosPtr = true;
}
