#include "Item/CoinChargerStart.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/GameCountUp.hpp"
#include "Layout/OneUpLayoutStart.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/String.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Nerve/CoinChargerNrvEnd.hpp"
#include "Library/Nerve/CoinChargerNrvStart.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileCoin.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

bool al::isValidStageSwitchAppear(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* accesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        accesser = NULL;
    } else {
        al::StageSwitchAccesser* foundAccesser = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_Appear);
        accesser = foundAccesser;
        if (!accesser) return false;
        foundAccesser->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* validAccesser = accesser;
    if (validAccesser) return validAccesser->FUN_0024e734();
    return false;
}

void rp::calcPuppetQuat(sead::Quatf* quat, PlayerBindPuppet* puppet)
{
    sead::Vector3f* front_ = &puppet->getFront();
    al::makeQuatUpFront(quat, puppet->getUp(), *front_);
}

void al::makeQuatUpFront(sead::Quatf* out, const sead::Vector3f& up, const sead::Vector3f& front)
{
    sead::Matrix34f mtx;
    sead::Matrix34f initialMtx;
    nn::math::MTX34Copy(&initialMtx, &sIdentityMatrix34);
    al::makeMtxRotateUpFront(&mtx, up, front);
    makeQuat(out, &mtx);
}

void rp::getOneUp(f32 x, f32 y, f32 z)
{
    rp::addPlayerLeft(1);
    rp::startOneUpLayout(x, y, z);
    rp::startCounterPlayerLeftFlash();
}

bool al::isPadTriggerDown(s32 port)
{
    return al::isPadTrigger(port, 0x20000);
}

bool al::isPadTriggerUp(s32 port)
{
    return al::isPadTrigger(port, 0x10000);
}

bool rp::isView3DBack()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    return gameDataHolder->mCommonData->mIsView3DBack;
}

bool rp::isView3DEnabled()
{
    if ((*(u8*)0x1FF81084) == 0 && !((*(f32*)0x1FF81080) <= 0.0f)) return true;
    return false;
}

void rp::appearPopCoins(al::LiveActor* actor, const sead::Vector3f& trans, s32 num, sead::Quatf* quat, f32 speedUp)
{
    sead::Vector3f* gravity = &al::getGravity(actor);
    rp::appearPopCoins(actor, al::getTrans(actor), *gravity, trans, speedUp, num, quat);
}

bool al::isInAreaObj(const char* areaName, const sead::Vector3f& pos)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    s32 isInArea = (s32)liveActorKit->mAreaObjDirector->findAreaObj(areaName, pos);
    if (isInArea != 0) isInArea = 1;
    return isInArea;
}

bool al::isEqualSubString(const char* str, const char* subStr)
{
    s32 isFound = (s32)strstr(str, subStr);
    if (isFound != 0) isFound = 1;
    return isFound;
}

void CoinCharger::start(const sead::Vector3f& trans, s32 coinNum, bool isFixed)
{
    s32 currentAddedNum;
    s32 currentCoinNum;
    if (!al::isNerve((al::LiveActor*)this, &sCoinChargerNrvEnd)) {
        s32 addedCoinNum = mAddedCoinNum;
        s32 oldCoinNum = mCoinNum;
        mAddedCoinNum = addedCoinNum + 1;
        if (addedCoinNum < oldCoinNum) {
            do {
                rp::addCoin();
                currentAddedNum = mAddedCoinNum;
                currentCoinNum = mCoinNum;
                mAddedCoinNum = currentAddedNum + 1;
            } while (currentAddedNum < currentCoinNum);
        }
    }
    mAddedCoinNum = 0;
    mCoinNum = coinNum;
    if (coinNum <= 0) return;
    GameCountUp* gameCountUp = mGameCountUp;
    gameCountUp->start(coinNum, trans, isFixed, 10.0f);
    s32 newCoinNum = mCoinNum;
    if (newCoinNum <= 7) {
        if (newCoinNum <= 3) {
            if (newCoinNum <= 1) {
                if (newCoinNum > 0) mAudioKeeper->startSeByName("SeSyCoin", 0);
            } else {
                mAudioKeeper->startSeByName("SeSyCoinThree", 0);
            }
        } else {
            mAudioKeeper->startSeByName("SeSyCoinFive", 0);
        }
    } else {
        mAudioKeeper->startSeByName("SeSyCoinMany", 0);
    }
    rp::addCoin();
    mAddedCoinNum++;
    al::setNerve((al::LiveActor*)this, &sCoinChargerNrvStart);
}

bool al::isSensorMapObj(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_MapObj ? 1 : 0;
}
