#include "Boss/KoopaStateFire.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/Koopa.hpp"
#include "Boss/KoopaFire.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaKillFires.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KoopaStateFireNrvFire.hpp"
#include "Library/Nerve/KoopaStateFireNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void Koopa::shootFireNear(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime)
{
    mParts->mFires->shoot(trans, velocity, lifeTime, "KoopaFireNear")->setNear();
}

void Koopa::shootFireLong(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime)
{
    mParts->mLongFires->shoot(trans, velocity, lifeTime, "KoopaFireLong")->setLong();
}

void Koopa::shootFire(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime)
{
    mParts->mFires->shoot(trans, velocity, lifeTime, "KoopaFire");
}

void KoopaStateFire::shoot()
{
    sead::Vector3f frontDir3;
    sead::Vector3f fireDir;
    sead::Vector3f velocity;
    sead::Vector3f frontDir2;
    sead::Vector3f straightVelocity;
    sead::Vector3f mouthTrans;
    sead::Vector3f vector;
    sead::Vector3f frontDir;
    sead::Vector3f* mouthOffset = mMouthOffset;
    rp::calcKoopaMouthPos(&mouthTrans, mKoopa, mouthOffset->x, mouthOffset->y, mouthOffset->z);
    if (!mIsNear) {
        al::calcFrontDir(&frontDir, mKoopa);
        vector.setMul(frontDir, 35.0f);
        straightVelocity = vector;
        mKoopa->shootFire(mouthTrans, straightVelocity, 0xC8);
        return;
    }
    frontDir2.setSub(rp::getPlayerPos(), mouthTrans);
    fireDir = frontDir2;
    if (al::normalizeOrZero(&fireDir)) al::calcFrontDir(&fireDir, mKoopa);
    rp::calcKoopaFireDir(&fireDir, mKoopa, fireDir);
    al::verticalizeVec(&fireDir, al::getGravity(mKoopa), fireDir);
    al::normalize(&fireDir);
    frontDir3.setMul(fireDir, 20.0f);
    velocity = frontDir3;
    mKoopa->shootFireNear(mouthTrans, velocity, 0xC8);
}

void KoopaStateFire::appear()
{
    mFireCount = 0;
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateFireNrvStart);
    if (!mIsNear) {
        mFireNum = al::getRandom(3, 4);
        return;
    }
    mFireNum = al::getRandom(1, 4);
}

KoopaStateFire::KoopaStateFire(Koopa* koopa, bool isNear, sead::Vector3f* mouthOffset)
{
    mKoopa = koopa;
    mFireCount = 0;
    mFireNum = 0;
    mIsNear = isNear;
    mMouthOffset = mouthOffset;
    initNerve(&sKoopaStateFireNrvStart, 0);
}

void KoopaStateFireNrvFire::execute(al::NerveKeeper* a1)
{
    KoopaStateFire* host = (KoopaStateFire*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Fire");
    if (al::isStep((al::IUseNerve*)host, 5)) host->shoot();
    if (!al::isActionEnd(host->mKoopa)) return;
    s32 fireCount = host->mFireCount + 1;
    s32 fireNum = host->mFireNum;
    host->mFireCount = fireCount;
    if (fireCount >= fireNum) {
        host->kill();
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaStateFireNrvStart);
}

void KoopaStateFireNrvStart::execute(al::NerveKeeper* a1)
{
    KoopaStateFire* host = (KoopaStateFire*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        Koopa* koopa = host->mKoopa;
        if (!host->mIsNear) {
            if (koopa->isPlayerInBattleArea()) goto L17;
        } else if (koopa->isPlayerOnSwitchSide() || !host->mKoopa->isPlayerInFront()) {
            goto L17;
        }
        al::tryStartAction(host->mKoopa, "FireStart");
        goto L1F;
    L17:;
        host->kill();
        return;
    }
L1F:;
    if (!al::isActionEnd(host->mKoopa)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateFireNrvFire);
}
