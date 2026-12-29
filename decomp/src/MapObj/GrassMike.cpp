#include "MapObj/GrassMike.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Input/MicLevelInputParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemType.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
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
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Nerve/GrassMikeNrvReaction.hpp"
#include "Library/Nerve/GrassMikeNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/FlowerPotTypes.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Save/CoinNum.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

sead::Vector3f* al::getSceneCameraAt()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit2 = al::getLiveActorKit();
    return &liveActorKit2->mSceneCameraInfo->mLookAtCamera->mAt;
}

bool GrassMike::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v7;
    if (!al::isNerve(this, &sGrassMikeNrvReaction)) {
        if (!al::isMsg61(msg)) {
            if (!al::isMsgPlayerBoomerangAttack(msg)) {
                if (al::isMsgPlayerFireBallAttack(msg)) {
                    al::setNerve(this, &sGrassMikeNrvReaction);
                    if (field<u8>(this, 0x5E) == 0) return true;
                    goto L24;
                }
                if (al::isSensorPlayer(other)) {
                    if (al::isMsgPlayerTailAttack(msg) && field<u8>(this, 0x5E) == 0) goto L5D;
                    if (al::isSensorName(self, "Body") && field<u8>(this, 0x5D) == 0 && rp::isMsgItemGet(msg) && (rp::isPlayerBindAction() || al::isVelocityFast(al::getPlayerActor(), 5.0f))) {
                        field<u8>(this, 0x5D) = 1;
                        al::setNerve(this, &sGrassMikeNrvReaction);
                    }
                }
                if (!al::isMsg35(msg)) {
                    v7 = al::isMsgKickStoneAttack(msg);
                    if (!v7) return v7;
                }
            }
        L5D:;
            al::setNerve(this, &sGrassMikeNrvReaction);
            return false;
        }
        if (field<u8>(this, 0x5E) == 0) al::setNerve(this, &sGrassMikeNrvReaction);
        return true;
    }
L24:;
    v7 = false;
    return v7;
}

void GrassMikeNrvReaction::execute(al::NerveKeeper* a1)
{
    ((GrassMike*)a1->mHost)->exeReaction();
}

void GrassMike::init(const al::ActorInitInfo& info)
{
    sead::Vector3f downOffset2;
    sead::Vector3f vector;
    sead::Vector3f newTrans;
    const char* objectName;
    sead::Vector3f downOffset;
    s32 checkedItemType;
    s32 itemType;
    al::initActorWithArchiveName(this, info, "GrassMike", NULL);
    objectName = NULL;
    if (!al::tryGetObjectName(&objectName, info)) {
        kill();
        return;
    }
    if (al::isEqualSubString(objectName, "Coin")) {
        mIsCoin = 1;
        rp::initItemCountUpCoin(this, info, 1);
    }
    mColor = 0;
    al::tryGetArg0(&mColor, info);
    if ((u32)mColor >= 3) mColor = 0;
    rp::startMicLevelInput();
    al::initNerve(this, &sGrassMikeNrvWait, 0);
    makeActorAppeared();
    s32 color = mColor;
    if (color != 0) al::startMclAnimAndSetFrameAndStop(this, "Color", (f32)color);
    mItemIndex = 0;
    al::tryGetArg1(&mItemIndex, info);
    s32 itemIndex = mItemIndex;
    if (itemIndex != 0) {
        switch (itemIndex) {
        case 0:
            checkedItemType = 0;
            break;
        case 1:
            checkedItemType = 0xB;
            break;
        case 2:
            checkedItemType = 0xF;
            break;
        case 3:
            checkedItemType = 0x11;
            break;
        case 4:
            checkedItemType = 0x17;
            break;
        case 5:
            checkedItemType = 0x18;
            break;
        case 6:
            checkedItemType = 0x15;
            break;
        case 7:
            checkedItemType = 0x14;
            break;
        case 8:
            checkedItemType = 0xD;
            break;
        case 9:
            checkedItemType = 0xE;
            break;
        case 10:
            checkedItemType = 0xC;
            break;
        case 11:
            checkedItemType = 0x19;
            break;
        default:
            checkedItemType = -1;
            break;
        }
        if (checkedItemType < 0) mItemIndex = 0;
        switch (mItemIndex) {
        case 0:
            itemType = 0;
            break;
        case 1:
            itemType = 0xB;
            break;
        case 2:
            itemType = 0xF;
            break;
        case 3:
            itemType = 0x11;
            break;
        case 4:
            itemType = 0x17;
            break;
        case 5:
            itemType = 0x18;
            break;
        case 6:
            itemType = 0x15;
            break;
        case 7:
            itemType = 0x14;
            break;
        case 8:
            itemType = 0xD;
            break;
        case 9:
            itemType = 0xE;
            break;
        case 10:
            itemType = 0xC;
            break;
        case 11:
            itemType = 0x19;
            break;
        default:
            itemType = -1;
            break;
        }
        rp::initItem(this, info, (ItemType)itemType);
    }
    mItemDirIndex = 0;
    al::tryGetArg2(&mItemDirIndex, info);
    al::tryGetArg3((bool*)((u8*)this + 0x5F), info);
    if (field<u8>(this, 0x5F) != 0) {
        FlowerPot* flowerPot_ = new FlowerPot("\220\101\226\330\224\253" /* 植木鉢 */);
        mFlowerPot = flowerPot_;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)flowerPot_, info);
        sead::Vector3f* trans = &al::getTrans(this);
        al::setTrans(mFlowerPot, *trans);
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        downOffset.setMul(al::getGravity(this), 10.0f);
        vector = downOffset;
        downOffset2.setSub(*vector3f2, vector);
        newTrans = downOffset2;
        al::setTrans(this, newTrans);
    }
    al::calcFrontDir(&mFrontDir, this);
    al::rotateQuatYDirRandomDegree(this);
}

void GrassMike::movement()
{
    s32 b38[7];
    if (field<u8>(this, 0x5E) == 0) {
        sead::Vector3f* trans = &al::getTrans(this);
        sead::Vector3f* vector3f2 = al::getSceneCameraPos();
        ((sead::Vector3f*)b38)->setSub(rp::getPlayerPos(), *trans);
        f32 x5 = field<f32>(b38, 0x0);
        f32 x6 = field<f32>(b38, 0x4);
        f32 x7 = field<f32>(b38, 0x8);
        if (x5 * x5 + x6 * x6 + x7 * x7 <= 1000000.0f) {
            sead::Vector3f* cameraAt = al::getSceneCameraAt();
            f32 x8 = cameraAt->z - vector3f2->z;
            field<f32>(b38, 0x0) = cameraAt->x - vector3f2->x;
            field<f32>(b38, 0x4) = x8;
            normalizeVector((sead::Vector2f*)b38);
            ((sead::Vector3f*)((s32)b38 + 16))->setSub(*trans, *vector3f2);
            s32 v = field<s32>(b38, 0x18);
            field<s32>(b38, 0x8) = field<s32>(b38, 0x10);
            field<s32>(b38, 0xC) = v;
            normalizeVector((sead::Vector2f*)((s32)b38 + 8));
            f32 cosAngle = field<f32>(b38, 0x0) * field<f32>(b38, 0x8) + field<f32>(b38, 0x4) * field<f32>(b38, 0xC);
            if (!(cosAngle > 0.0f)) cosAngle = -cosAngle;
            if (!(cosF(1.0471976f) > cosAngle) && 0.0f < rp::getMicLevel()) {
                s32 micFrames = mMicFrames + 1;
                mMicFrames = micFrames;
                if (micFrames <= 5) goto L4A;
                al::setNerve(this, &sGrassMikeNrvReaction);
                goto L4A;
            }
        }
        mMicFrames = 0;
    }
L4A:;
    al::LiveActor::movement();
}

GrassMike::GrassMike(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    field<u8>(this, 0x5D) = 0;
    field<u8>(this, 0x5E) = 0;
    field<u8>(this, 0x5F) = 0;
    mIsCoin = 0;
    mMicFrames = 0;
    mColor = 0;
    mFlowerPot = NULL;
}

void GrassMikeNrvWait::execute(al::NerveKeeper* a1)
{
    GrassMike* host = (GrassMike*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (field<u8>(host, 0x5E) == 0) {
            al::tryStartAction(host, "WaitBefore");
        } else {
            al::tryStartAction(host, "WaitAfter");
        }
    }
    if (field<u8>(host, 0x5D) != 0 && (!al::isNear(host, al::getPlayerActor(), 140.0f) || al::isVelocitySlow(al::getPlayerActor(), 4.0f)) && !rp::isPlayerBindAction()) field<u8>(host, 0x5D) = 0;
}
