#include "MapObj/BeatBlockAppear.hpp"

#include "Enemy/BlockDragon.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearUtil.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nerve/BeatBlockNrvAppear.hpp"
#include "Library/Nerve/BeatBlockNrvDisappear.hpp"
#include "Library/Nerve/BeatBlockNrvHide.hpp"
#include "Library/Nerve/BeatBlockNrvWait.hpp"
#include "Library/Nerve/BlockDragonNrvDown.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "MapObj/BeatBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBallExeMove.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void BlockDragon::appearCoin(al::LiveActor* part)
{
    sead::Vector3f popTrans;
    sead::Vector3f popTransTmp;
    sead::Vector3f countUpTrans;
    sead::Vector3f countUpTransTmp;
    if (!al::isNerve(this, &sBlockDragonNrvDown)) {
        countUpTransTmp.setAdd(al::getTrans(part), sCountUpCoinOffset);
        countUpTrans = countUpTransTmp;
        rp::appearCountUpCoin(this, countUpTrans);
        return;
    }
    popTransTmp.setAdd(al::getTrans(part), sPopCoinOffset);
    popTrans = popTransTmp;
    rp::appearPopCoins(this, popTrans, 1, NULL, 1.0f);
}

bool BlockDragon::isDown()
{
    return al::isNerve(this, &sBlockDragonNrvDown);
}

bool al::isMsgKickKouraReflect(u32 msg)
{
    return (s32)msg == 0x24 ? 1 : 0;
}

bool rp::reflectFireBall(al::HitSensor* fireBall, al::HitSensor* self)
{
    sead::Vector3f hitPosTmp;
    sead::Vector3f normal;
    sead::Vector3f offsetTmp;
    sead::Vector3f dir;
    sead::Vector3f hitPos;
    sead::Vector3f offset;
    sead::Vector3f diff;
    bool isReflected = rp::isSensorPlayerFireBall(fireBall);
    if (isReflected) {
        diff.setSub(fireBall->mPosition, self->mPosition);
        dir = diff;
        sead::Vector3f* velocity = &al::getActorVelocity(fireBall);
        if (velocity->x * dir.x + velocity->y * dir.y + velocity->z * dir.z > 0.0f) {
            isReflected = false;
        } else {
            bool isDiffZero = al::normalizeOrZero(&dir);
            if (isDiffZero) {
                sead::Vector3f* fireBallVelocity = &al::getActorVelocity(fireBall);
                f32 velocityX = fireBallVelocity->x;
                f32 velocityY = fireBallVelocity->y;
                dir.z = fireBallVelocity->z;
                dir.x = velocityX;
                dir.y = velocityY;
                bool isVelocityZero = al::normalizeOrZero(&dir);
                if (isVelocityZero) {
                    dir.x = 0.0f;
                    dir.y = 0.0f;
                    dir.z = 1.0f;
                }
            }
            f32 dirX = dir.x;
            f32 absY = dir.y;
            f32 dirY = absY;
            f32 absX = !(dirX > 0.0f) ? -dirX : dirX;
            if (!(absY > 0.0f)) absY = -absY;
            f32 dirZ = dir.z;
            if (!(absX > absY)) {
                f32 absZ = dirZ;
                f32 absDirY = dirY;
                f32 signZ = absZ;
                if (!(dirY > 0.0f)) absDirY = -absDirY;
                if (!(signZ > 0.0f)) absZ = -absZ;
                if (absDirY > absZ) {
                    normal.z = 0.0f;
                    normal.x = 0.0f;
                    if (dirY >= 0.0f) {
                        normal.y = 1.0f;
                        goto L78;
                    }
                    normal.y = -1.0f;
                    goto L78;
                }
                normal.y = 0.0f;
                normal.x = 0.0f;
                if (!(dirZ >= 0.0f)) goto L77;
            } else {
                f32 oldDirZ = dirZ;
                f32 absDirX = dirX;
                f32 signDirZ = dirZ;
                if (!(dirX > 0.0f)) absDirX = -absDirX;
                if (!(signDirZ > 0.0f)) dirZ = -dirZ;
                if (absDirX > dirZ) {
                    normal.z = 0.0f;
                    normal.y = 0.0f;
                    if (dirX >= 0.0f) {
                        normal.x = 1.0f;
                        goto L78;
                    }
                    normal.x = -1.0f;
                    goto L78;
                }
                normal.y = 0.0f;
                normal.x = 0.0f;
                if (!(oldDirZ >= 0.0f)) goto L77;
            }
            normal.z = 1.0f;
            goto L78;
        L77:;
            normal.z = -1.0f;
        L78:;
            offsetTmp.setMul(normal, self->mRadius);
            offset = offsetTmp;
            hitPosTmp.setAdd(self->mPosition, offset);
            hitPos = hitPosTmp;
            rp::boundFireBall(fireBall->mParentActor, hitPos, normal);
            isReflected = true;
        }
    }
    return isReflected;
}

bool rp::isPlayingStarBgm()
{
    return al::getSceneAudio()->mBgmDirector->isPlayingStarBgm();
}

void BeatBlock::startDisappear()
{
    if (!al::isNerve(this, &sBeatBlockNrvAppear) && !al::isNerve(this, &sBeatBlockNrvWait)) return;
    al::onDrawClipping(this);
    al::setNerve(this, &sBeatBlockNrvDisappear);
    makeActorAppeared();
}

bool rp::isBgmBeat(s32 division)
{
    return al::getSceneAudio()->mBgmDirector->isBeat(division);
}

void BeatBlock::startAppear()
{
    if (!al::isNerve(this, &sBeatBlockNrvDisappear) && !al::isNerve(this, &sBeatBlockNrvHide)) return;
    al::onDrawClipping(this);
    al::setNerve(this, &sBeatBlockNrvAppear);
    makeActorAppeared();
}

f32 al::getMclAnimFrameRate(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMclAnim->getFrameRate();
}

f32 al::AnimPlayerSimple::getFrameRate()
{
    return mAnimObj->mAnimFrameController.mStepFrame;
}

f32 al::getSklAnimFrameRate(al::LiveActor* actor, s32 index)
{
    return actor->mModelKeeper->mModelCtr->mSklAnim->getAnimFrameRate(index);
}

f32 al::AnimPlayerSkl::getAnimFrameRate(s32 index)
{
    nw::gfx::TransformAnimEvaluator* animObj = getAnimObj(index);
    return animObj->mAnimFrameController.mStepFrame;
}
