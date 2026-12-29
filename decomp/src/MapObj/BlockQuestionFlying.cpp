#include "MapObj/BlockQuestionFlying.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearBoomerangFlowerPopUpAbove.hpp"
#include "Item/ItemAppearKinokoSuperForward.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nerve/BlockQuestionFlyingNrvAppear.hpp"
#include "Library/Nerve/BlockQuestionFlyingNrvAppearItem.hpp"
#include "Library/Nerve/BlockQuestionFlyingNrvEnd.hpp"
#include "Library/Nerve/BlockQuestionFlyingNrvMove.hpp"
#include "Library/Nerve/BlockQuestionFlyingNrvStandBy.hpp"
#include "Library/Nerve/BlockQuestionFlyingNrvWait.hpp"
#include "Library/Nerve/BlockStateRouletteNrvEnd.hpp"
#include "Library/Nerve/BlockStateRouletteNrvRoulette.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "Library/Rail/RailRiderIsReachedGoal.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "MapObj/BlockEmpty.hpp"
#include "MapObj/BlockQuestionFlyingType.hpp"
#include "MapObj/BlockQuestionLong.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/BlockStateRoulette.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/RouletteItem.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

// Whether the player starts from this checkpoint and has missed as often as makes the block appear.
bool rp::isAppearByMissNum(s32 checkpointIndex, s32 interval)
{
    s32 isAppear;
    PlaySession* playSession = getPlaySession();
    if (playSession->mCheckpointIndex == checkpointIndex && (getPlaySession()->getMissNum() + 1) % interval == 0) {
        isAppear = 1;
    } else {
        isAppear = 0;
    }
    return isAppear;
}

// Two coins, left and right of the item.
void BlockQuestionLong::appearCoins()
{
    sead::Vector3f coinTrans;
    for (s32 i = 0; i < 2; i++) {
        transformVector(&coinTrans, getBaseMtx(), &sBlockQuestionLongCoinOffsets[i]);
        rp::appearCountUpCoin_002D0DCC(this, coinTrans);
    }
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyCoinThree");
}

void BlockStateRoulette::appearItem()
{
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f boomerangFlowerPopUpTrans;
    sead::Vector3f vector12;
    sead::Vector3f fireFlowerPopUpTrans;
    sead::Vector3f vector11;
    sead::Vector3f fireFlowerTrans;
    sead::Vector3f vector10;
    sead::Vector3f superLeafPopUpTrans;
    sead::Vector3f vector9;
    sead::Vector3f superLeafTrans;
    sead::Vector3f vector8;
    sead::Vector3f kinokoSuperTrans;
    sead::Vector3f vector7;
    sead::Vector3f superStarTrans;
    sead::Vector3f vector6;
    sead::Quatf quatf;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::MapObjActor* actor3;
    al::MapObjActor* actor4;
    al::MapObjActor* actor5;
    al::MapObjActor* actor;
    al::MapObjActor* actor2;
    vector5.x = 0.0f;
    vector5.y = 50.0f;
    vector5.z = 0.0f;
    for (s32 i = 0; i < 5; i++) {
        al::PartsModel* itemModels = mItemModels[i];
        if (itemModels) itemModels->kill();
    }
    al::calcUpDir(&vector4, mActor);
    al::calcFrontDir(&vector3, mActor);
    al::makeQuatUpFront(&quatf, vector4, vector3);
    s32 appearDir = mAppearDir;
    if (appearDir >= 1) al::rotateQuatYDirDegree(&quatf, quatf, (f32)appearDir * 90.0f);
    switch (mItem) {
    case cRouletteItem_SuperStar:
        actor = mActor;
        if (!mIsAppearForward) {
            vector.setAdd(al::getTrans(actor), vector5);
            vector2 = vector;
            rp::appearItemSuperStar(mActor, vector2, quatf);
        } else {
            vector6.setAdd(al::getTrans(actor), vector5);
            superStarTrans = vector6;
            rp::appearItemSuperStarPopUp(mActor, superStarTrans, quatf);
        }
        break;
    case cRouletteItem_KinokoSuper:
        actor2 = mActor;
        if (!mIsAppearForward) {
            vector7.setAdd(al::getTrans(actor2), vector5);
            kinokoSuperTrans = vector7;
            rp::appearItemKinokoSuper(mActor, kinokoSuperTrans, quatf);
        } else {
            vector8.setAdd(al::getTrans(actor2), vector5);
            superLeafTrans = vector8;
            rp::appearKinokoSuperForward(mActor, superLeafTrans, quatf);
        }
        break;
    case cRouletteItem_SuperLeaf:
        actor3 = mActor;
        if (!mIsAppearForward) {
            vector9.setAdd(al::getTrans(actor3), vector5);
            superLeafPopUpTrans = vector9;
            rp::appearItemSuperLeaf(mActor, superLeafPopUpTrans, quatf);
        } else {
            vector10.setAdd(al::getTrans(actor3), vector5);
            fireFlowerTrans = vector10;
            rp::appearItemSuperLeafPopUp(mActor, fireFlowerTrans, quatf);
        }
        break;
    case cRouletteItem_FireFlower:
        actor4 = mActor;
        if (!mIsAppearForward) {
            vector11.setAdd(al::getTrans(actor4), vector5);
            fireFlowerPopUpTrans = vector11;
            rp::appearItemFireFlower(mActor, fireFlowerPopUpTrans, quatf);
        } else {
            vector12.setAdd(al::getTrans(actor4), vector5);
            boomerangFlowerPopUpTrans = vector12;
            rp::appearItemFireFlowerPopUp(mActor, boomerangFlowerPopUpTrans, quatf);
        }
        break;
    case cRouletteItem_BoomerangFlower:
        actor5 = mActor;
        if (!mIsAppearForward) {
            vector13.setAdd(al::getTrans(actor5), vector5);
            vector14 = vector13;
            rp::appearItemBoomerangFlowerPopUpAbove(mActor, vector14, quatf);
        } else {
            vector15.setAdd(al::getTrans(actor5), vector5);
            vector16 = vector15;
            rp::appearItemBoomerangFlowerPopUp(mActor, vector16, quatf);
        }
        break;
    default:
        break;
    }
    al::startHitReaction(mActor, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    al::IUseAudioKeeper* actor6 = (al::IUseAudioKeeper*)(void*)mActor;
    if (actor6) actor6 = (al::IUseAudioKeeper*)((u8*)actor6 + 0x8);
    al::startSeByName(actor6, "SeSyItemAppear");
    al::IUseAudioKeeper* actor7 = (al::IUseAudioKeeper*)(void*)mActor;
    if (actor7) actor7 = (al::IUseAudioKeeper*)((u8*)actor7 + 0x8);
    al::startSeByName(actor7, "SeOjRouletteFixed");
}

bool BlockStateRoulette::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    al::MapObjActor* actor;
    const char* actionName;
    bool isReceived = al::isNerve((al::LiveActor*)this, &sBlockStateRouletteNrvRoulette);
    if (isReceived) {
        if (!al::isMsgUpperPunch(msg) && !rp::isMsgHipDrop5Or8(msg) && !al::isMsg34(msg) && !al::isMsg21(msg) && !rp::isMsgPlayerTailAttackBelow(msg, other, self, 0.0f)) {
            isReceived = al::isMsgPlayerRollingAttack(msg);
            if (!isReceived) return isReceived;
        }
        if (!rp::isMsgHipDrop5Or8(msg) || !al::isExistAction(mActor, "ReactionHipDrop")) {
            appearItem();
            actor = mActor;
            actionName = "Reaction";
        } else {
            appearItem();
            actor = mActor;
            actionName = "ReactionHipDrop";
        }
        al::tryStartAction(actor, actionName);
        rp::tryStartHitReactionByTailAttack(msg, self, other);
        al::setNerve((al::LiveActor*)this, &sBlockStateRouletteNrvEnd);
        isReceived = true;
    }
    return isReceived;
}

void BlockStateRoulette::killItemModels()
{
    for (s32 i = 0; i < 5; i++) {
        al::PartsModel* itemModels = mItemModels[i];
        if (itemModels) itemModels->kill();
    }
}

bool BlockQuestionFlying::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    BlockQuestionFlyingType type = mType;
    if (type == cBlockQuestionFlyingType_Question) return mStateBlockItem->receiveMsg(msg, other, self);
    if (type != cBlockQuestionFlyingType_Roulette) return false;
    return mStateRoulette->receiveMsg(msg, other, self);
}

void BlockQuestionFlying::init(const al::ActorInitInfo& info)
{
    s32 checkpointIndex;
    s32 interval;
    const char* objectName;
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
    if (!al::isValidStageSwitchAppear(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sBlockQuestionFlyingNrvWait, 3);
    } else {
        al::initNerve(this, &sBlockQuestionFlyingNrvStandBy, 3);
    }
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "BlockRouletteFlying")) {
        mType = cBlockQuestionFlyingType_Question;
        al::initActorWithArchiveName(this, info, "BlockQuestionFlying", NULL);
        BlockStateItem* stateItem = new BlockStateItem(this, info, "BlockQuestionFlying", true, true);
        mStateBlockItem = stateItem;
        al::initNerveState(this, (al::NerveStateBase*)stateItem, &sBlockQuestionFlyingNrvAppearItem, "state:AppearItem");
        al::tryStartAction(this, "Wait");
        mStateBlockItem->mIsHitByRolling = true;
        BlockStateItem* stateBlockItem = mStateBlockItem;
        stateBlockItem->appear();
    } else {
        mType = cBlockQuestionFlyingType_Roulette;
        mBlockEmpty = new BlockEmpty("BlockRoulette");
        al::initChildActorWithArchiveNameNoPlacementInfo(mBlockEmpty, info, "BlockRoulette", NULL);
        rp::initShadowByArg4AndArg5(mBlockEmpty, info, NULL);
        BlockEmpty* blockEmpty7 = mBlockEmpty;
        blockEmpty7->makeActorDead();
        al::initActorWithArchiveName(this, info, objectName, NULL);
        BlockStateRoulette* roulette = new BlockStateRoulette(this, info, true);
        mStateRoulette = roulette;
        al::initNerveState(this, (al::NerveStateBase*)roulette, &sBlockQuestionFlyingNrvAppearItem, "state:Wait");
        al::tryStartAction(this, "Wait");
        BlockStateRoulette* stateRoulette = mStateRoulette;
        stateRoulette->appear();
    }
    al::tryGetArg0(&mSpeed, info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    checkpointIndex = -1;
    if (mType == cBlockQuestionFlyingType_Roulette) al::tryGetArg1(&checkpointIndex, info);
    interval = -1;
    if (mType == cBlockQuestionFlyingType_Roulette) {
        al::tryGetArg2(&interval, info);
        if (mType == cBlockQuestionFlyingType_Roulette && !rp::isAppearByMissNum(checkpointIndex, interval)) {
            makeActorDead();
            mStateRoulette->killItemModels();
            return;
        }
    }
    makeActorAppeared();
}

void BlockQuestionFlying::control()
{
    sead::Vector3f trans;
    sead::Vector3f* railPos = &al::getRailPos(this);
    f32 x = railPos->x;
    f32 y = railPos->y;
    trans.z = railPos->z;
    trans.x = x;
    s32 timer = mTimer;
    trans.y = y + sinF((f32)(timer * 0xA) * 0.017453292f) * 15.0f;
    al::setTrans(this, trans);
    mTimer++;
}

BlockQuestionFlying::BlockQuestionFlying(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateBlockItem = NULL;
    mStateRoulette = NULL;
    mBlockEmpty = NULL;
    mSpeed = 5.0f;
    mType = cBlockQuestionFlyingType_Question;
    mTimer = 0;
}

bool al::isOnStageSwitchAppear(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_Appear);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) return stageSwitchAccesser3->isOnSwitch();
    return false;
}

bool al::isVisAnimOneTime(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mVisAnim->isAnimOneTime(animName);
}

void rp::appearItemSuperStar(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 superStar = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperStar(actor);
    if (superStar != 0) superStar += 0x60;
    vcall<void>(superStar, 0xC, (s32)&trans, (s32)&quat);
}

void rp::appearCountUpCoin_002D0DCC(al::LiveActor* actor, const sead::Vector3f& trans)
{
    CountUpCoin* countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
    field<u8>(countUpCoin, 0x5D) = 0;
    al::setTrans(countUpCoin, trans);
    al::resetPosition(countUpCoin);
    countUpCoin->appear();
}

void BlockQuestionFlyingNrvEnd::execute(al::NerveKeeper* a1)
{
    BlockQuestionFlying* host = (BlockQuestionFlying*)a1->mHost;
    host->kill();
}

void BlockQuestionFlyingNrvMove::execute(al::NerveKeeper* a1)
{
    BlockQuestionFlying* host = (BlockQuestionFlying*)a1->mHost;
    BlockQuestionFlyingType type = host->mType;
    if (type == cBlockQuestionFlyingType_Question) {
        BlockStateItem* stateBlockItem = host->mStateBlockItem;
        if (stateBlockItem->update()) goto L1A;
        if (!host->mStateBlockItem->isEnd()) goto L28;
    } else {
        if (type != cBlockQuestionFlyingType_Roulette) goto L28;
        BlockStateRoulette* stateRoulette = host->mStateRoulette;
        if (stateRoulette->update()) goto L1A;
        if (!host->mStateRoulette->isEnd()) goto L28;
    }
    al::setNerve(host, &sBlockQuestionFlyingNrvAppearItem);
    return;
L1A:;
    host->kill();
    return;
L28:;
    al::moveSyncRailTurn(host, host->mSpeed);
    if (!al::isRailReachedGoal(host)) return;
    al::setNerve(host, &sBlockQuestionFlyingNrvWait);
}

void BlockQuestionFlyingNrvWait::execute(al::NerveKeeper* a1)
{
    BlockQuestionFlying* host = (BlockQuestionFlying*)a1->mHost;
    BlockQuestionFlyingType type = host->mType;
    if (type == cBlockQuestionFlyingType_Question) {
        BlockStateItem* stateBlockItem = host->mStateBlockItem;
        if (stateBlockItem->update()) goto L1A;
        if (!host->mStateBlockItem->isEnd()) goto L28;
    } else {
        if (type != cBlockQuestionFlyingType_Roulette) goto L28;
        BlockStateRoulette* stateRoulette = host->mStateRoulette;
        if (stateRoulette->update()) goto L1A;
        if (!host->mStateRoulette->isEnd()) goto L28;
    }
    al::setNerve(host, &sBlockQuestionFlyingNrvAppearItem);
    return;
L1A:;
    host->kill();
    return;
L28:;
    if (!al::isGreaterEqualStep(host, 0x1E)) return;
    al::setNerve(host, &sBlockQuestionFlyingNrvMove);
}

void BlockQuestionFlyingNrvAppear::execute(al::NerveKeeper* a1)
{
    BlockQuestionFlying* host = (BlockQuestionFlying*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    al::tryStartAction(host, "Wait");
    al::setNerve(host, &sBlockQuestionFlyingNrvWait);
}

void BlockQuestionFlyingNrvAppearItem::execute(al::NerveKeeper* a1)
{
    BlockQuestionFlying* host = (BlockQuestionFlying*)a1->mHost;
    if (al::updateNerveState(host)) {
        al::startHitReactionHit(host);
        BlockQuestionFlyingType type = host->mType;
        if (type == cBlockQuestionFlyingType_Roulette) {
            al::copyPose(host->mBlockEmpty, host);
            BlockEmpty* blockEmpty = host->mBlockEmpty;
            blockEmpty->appear();
            al::IUseEffectKeeper* blockEmpty2 = (al::IUseEffectKeeper*)(void*)host->mBlockEmpty;
            if (blockEmpty2) blockEmpty2 = (al::IUseEffectKeeper*)((u8*)blockEmpty2 + 0x4);
            al::deleteEffect(blockEmpty2, "Wait");
            al::setNerve(host, &sBlockQuestionFlyingNrvEnd);
            return;
        }
        if (type == cBlockQuestionFlyingType_Question) host->kill();
    }
}

void BlockQuestionFlyingNrvStandBy::execute(al::NerveKeeper* a1)
{
    BlockQuestionFlying* host = (BlockQuestionFlying*)a1->mHost;
    if (!al::isOnStageSwitchAppear(&((al::IUseStageSwitch&)*host))) return;
    al::tryStartAction(host, "Appear");
    al::setNerve(host, &sBlockQuestionFlyingNrvAppear);
}
