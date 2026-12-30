#include "MapObj/Grass.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/KickKouraParts.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BombHeiNrvFall.hpp"
#include "Library/Nerve/BombHeiNrvLand.hpp"
#include "Library/Nerve/BombHeiNrvWander.hpp"
#include "Library/Nerve/GrassNrvFireReaction.hpp"
#include "Library/Nerve/GrassNrvReaction.hpp"
#include "Library/Nerve/GrassNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SnowCoverGrassNrvBreak.hpp"
#include "Library/Nerve/SnowCoverGrassNrvThaw.hpp"
#include "Library/Nerve/SnowCoverGrassNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/FlowerPotTypes.hpp"
#include "MapObj/GrassItemType.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/SnowCoverGrass.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

bool SnowCoverGrass::startThaw()
{
    bool v;
    if (mFlags.mIsDead) {
        v = false;
    } else {
        v = al::isNerve(this, &sSnowCoverGrassNrvWait);
        if (v) {
            al::setNerve(this, &sSnowCoverGrassNrvThaw);
            v = true;
        }
    }
    return v;
}

bool SnowCoverGrass::startBreak()
{
    bool v;
    if (mFlags.mIsDead) {
        v = false;
    } else {
        v = al::isNerve(this, &sSnowCoverGrassNrvWait);
        if (v) {
            al::startHitReaction(this, "\220\341\211\363\202\352" /* 雪壊れ */);
            al::setNerve(this, &sSnowCoverGrassNrvBreak);
            v = true;
        }
    }
    return v;
}

// The other actor is clipped, moved and animated along with this one, but appears and dies on its own.
void al::registerSubActorSyncUpdate(al::LiveActor* actor, al::LiveActor* subActor)
{
    actor->mSubActorKeeper->registerSubActor(subActor, 0xE);
}

bool al::isNear(al::LiveActor* actor, al::LiveActor* other, f32 distance)
{
    sead::Vector3f* trans = &al::getTrans(actor);
    sead::Vector3f* otherTrans = &al::getTrans(other);
    f32 distX = trans->x - otherTrans->x;
    f32 distY = trans->y - otherTrans->y;
    f32 distZ = trans->z - otherTrans->z;
    return distX * distX + distY * distY + distZ * distZ < distance * distance ? 1 : 0;
}

bool Grass::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 v12;
    if (!al::isNerve(this, &sGrassNrvFireReaction)) {
        if (al::isSensorPlayer(other)) {
            if (!al::isSensorName(self, "Fire") || !al::isMsgPlayerFireBallAttack(msg)) {
                if (!al::isSensorName(self, "Body") || mIsTouched) goto L4F;
                if ((!rp::isMsgItemGet(msg) || !al::isVelocityFast(al::getPlayerActor(), 5.0f)) && (!al::isMsgPlayerTailAttack(msg) || al::isNerve(this, &sGrassNrvReaction))) return false;
            } else {
                if (!al::isNear(this, al::getPlayerActor(), 100.0f)) {
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    SnowCoverGrass* snowCover = mSnowCover;
                    if (snowCover && snowCover->startThaw()) {
                        v12 = 1;
                    } else {
                        al::setNerve(this, &sGrassNrvFireReaction);
                        v12 = 1;
                    }
                    return v12;
                }
                if ((!rp::isMsgItemGet(msg) || !al::isVelocityFast(al::getPlayerActor(), 5.0f)) && (!al::isMsgPlayerTailAttack(msg) || al::isNerve(this, &sGrassNrvReaction))) return false;
            }
            mIsTouched = true;
            al::setNerve(this, &sGrassNrvReaction);
            return true;
        }
    L4F:;
        if ((al::isMsg35(msg) || al::isMsgKickStoneAttack(msg)) && !al::isNerve(this, &sGrassNrvReaction)) {
            al::setNerve(this, &sGrassNrvReaction);
            return false;
        }
    }
    return false;
}

void GrassNrvFireReaction::execute(al::NerveKeeper* a1)
{
    ((Grass*)a1->mHost)->exeFireReaction();
}

void Grass::init(const al::ActorInitInfo& info)
{
    s32 b58[16];
    field<s32>(b58, 0x10) = 0;
    if (!al::tryGetObjectName((const char**)((s32)b58 + 16), info)) {
        kill();
        return;
    }
    if (!al::isEqualSubString((const char*)field<s32>(b58, 0x10), "Grass")) {
        if (!al::isEqualSubString((const char*)field<s32>(b58, 0x10), "FlowerBlue")) {
            if (!al::isEqualSubString((const char*)field<s32>(b58, 0x10), "FlowerYellowTwoTone")) {
                if (!al::isEqualSubString((const char*)field<s32>(b58, 0x10), "FlowerYellow")) {
                    if (al::isEqualSubString((const char*)field<s32>(b58, 0x10), "FlowerHibiscus")) {
                        field<s32>(b58, 0x4) = (s32)"FlowerHibiscus";
                        al::initActorWithArchiveName(this, info, "FlowerHibiscus", NULL);
                    }
                } else {
                    field<s32>(b58, 0x4) = (s32)"FlowerYellow";
                    al::initActorWithArchiveName(this, info, "FlowerYellow", NULL);
                }
            } else {
                field<s32>(b58, 0x4) = (s32)"FlowerYellowTwoTone";
                al::initActorWithArchiveName(this, info, "FlowerYellowTwoTone", NULL);
            }
        } else {
            field<s32>(b58, 0x4) = (s32)"FlowerBlue";
            al::initActorWithArchiveName(this, info, "FlowerBlue", NULL);
        }
    } else {
        field<s32>(b58, 0x4) = (s32)"Grass";
        al::initActorWithArchiveName(this, info, "Grass", NULL);
    }
    al::initNerve(this, &sGrassNrvWait, 0);
    if (al::isEqualSubString((const char*)field<s32>(b58, 0x10), "SnowCover")) {
        al::initSubActorKeeperNoFile(this, info, 1);
        mSnowCover = new SnowCoverGrass("SnowCoverGrass");
        field<s32>(b58, 0x0) = (s32)getBaseMtx();
        mSnowCover->initPartsModel(this, info, "SnowCoverGrass", (sead::Matrix34f*)field<s32>(b58, 0x0));
        al::registerSubActorSyncUpdate(this, mSnowCover);
    }
    if (!al::isEqualSubString((const char*)field<s32>(b58, 0x10), "Coinx3")) {
        if (!al::isEqualSubString((const char*)field<s32>(b58, 0x10), "Coin")) {
            if (al::isEqualSubString((const char*)field<s32>(b58, 0x10), "KinokoOneUp")) {
                mItemType = cGrassItemType_OneUp;
                mItemNum = 1;
                rp::initItemOneUp(this, info, 1);
            }
        } else {
            mItemType = cGrassItemType_Coin;
            rp::initItemCoin(this, info, 1);
            mItemNum = 1;
        }
    } else {
        mItemType = cGrassItemType_Coin;
        rp::initItemCoin(this, info, 3);
        mItemNum = 3;
    }
    sead::Quatf* quatf = &al::getQuat(this);
    mInitQuat.x = quatf->x;
    mInitQuat.y = quatf->y;
    mInitQuat.z = quatf->z;
    mInitQuat.w = quatf->w;
    al::tryGetArg0(&mIsUsePot, info);
    if (mIsUsePot) {
        FlowerPot* p2 = new FlowerPot("\220\101\226\330\224\253" /* 植木鉢 */);
        mFlowerPot = p2;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)p2, info);
        sead::Vector3f* vector3f = &al::getTrans(this);
        al::setTrans(mFlowerPot, *vector3f);
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        ((sead::Vector3f*)((s32)b58 + 0x30))->setMul(al::getGravity(this), 10.0f);
        copy<3>((void*)((s32)b58 + 4), (void*)((s32)b58 + 0x30));
        ((sead::Vector3f*)((s32)b58 + 0x30))->setSub(*vector3f2, *(sead::Vector3f*)((s32)b58 + 4));
        copy<3>((void*)((s32)b58 + 32), (void*)((s32)b58 + 0x30));
        al::setTrans(this, *(sead::Vector3f*)((s32)b58 + 32));
    }
    field<u8>(b58, 0x2C) = 1;
    al::tryGetArg1((bool*)((s32)b58 + 0x2C), info);
    if (field<u8>(b58, 0x2C) != 0) al::rotateQuatYDirRandomDegree(this);
    makeActorAppeared();
}

Grass::Grass(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mItemType = cGrassItemType_None;
    mAppearedItemNum = 0;
    mItemNum = 0;
    mIsTouched = false;
    mIsUsePot = false;
    mFlowerPot = NULL;
    mSnowCover = NULL;
    mInitQuat = *&sead::Quatf::unit;
}

void GrassNrvWait::execute(al::NerveKeeper* a1)
{
    Grass* host = (Grass*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (host->mIsTouched && (!al::isNear(host, al::getPlayerActor(), 140.0f) || al::isVelocitySlow(al::getPlayerActor(), 4.0f))) host->mIsTouched = false;
}

void GrassNrvReaction::execute(al::NerveKeeper* a1)
{
    Grass* host = (Grass*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Reaction");
        SnowCoverGrass* snowCover = host->mSnowCover;
        if (snowCover) snowCover->startBreak();
        if (host->mAppearedItemNum < host->mItemNum) {
            GrassItemType itemType = host->mItemType;
            if (itemType == cGrassItemType_Coin) {
                rp::appearCountUpCoinAbove(host, 150.0f);
                host->mAppearedItemNum++;
            } else if (itemType == cGrassItemType_OneUp) {
                al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyItemAppearLight");
                rp::appearOneUpPopUp(host, al::getTrans(host), host->mInitQuat);
                host->mAppearedItemNum++;
            }
        }
    }
    if (host->mIsTouched && (!al::isNear(host, al::getPlayerActor(), 140.0f) || al::isVelocitySlow(al::getPlayerActor(), 4.0f))) host->mIsTouched = false;
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGrassNrvWait);
}

void BombHeiNrvFall::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Fall");
    host->updateVelocity();
    if (!al::isOnGround(host, 0)) return;
    al::setNerve(host, &sBombHeiNrvLand);
}

void BombHeiNrvLand::execute(al::NerveKeeper* a1)
{
    BombHei* host = (BombHei*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) al::tryStartAction(host, "Land");
    host->updateVelocity();
    bool v7 = al::isActionEnd(host);
    if (!v7) return;
    al::setNerve(host, host->mIsFuseLit ? (al::Nerve*)&sBombHeiNrvChase : &sBombHeiNrvWander);
}
