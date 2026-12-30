#include "Item/CoinRailGenerator.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Effect/EffectObjLiftLiner.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/IUseCoinObserver.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CoinRailGeneratorNrvDisappear.hpp"
#include "Library/Nerve/CoinRailGeneratorNrvEnd.hpp"
#include "Library/Nerve/CoinRailGeneratorNrvGenerate.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 data_003BD590;
extern s32 data_003BD594;
extern u8 data_003D66F4[];

void CoinRailGenerator::generateCoin()
{
    sead::Vector3f shadowSize;
    sead::Vector3f vector;
    sead::Vector3f trans;
    sead::Vector3f hitPos;
    sead::Vector3f arrow;
    f32 z;
    al::LiveActor* coin = mCoinGroup->mActors[mGeneratedNum];
    ((CoinPopUp*)coin)->appearOnSpot(al::getTrans(this), mLifeTime);
    hitPos = *&sead::Vector3f::zero;
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    trans.z = vector3f->z;
    trans.x = x5;
    trans.y = y;
    vector.setMul(al::getGravity(this), 1000.0f);
    f32 y2 = vector.y;
    z = vector.z;
    arrow.x = vector.x;
    arrow.y = y2;
    arrow.z = z;
    if (al::getFirstPolyOnArrow(&hitPos, NULL, trans, arrow, NULL, NULL)) {
        f32 x17 = hitPos.x - trans.x;
        f32 x18 = hitPos.y - trans.y;
        f32 x19 = hitPos.z - trans.z;
        sead::Vector3f* vector3f2 = al::getShadowSize(coin, 0);
        f32 x20 = vector3f2->x;
        f32 y3 = vector3f2->y;
        shadowSize.z = vector3f2->z;
        shadowSize.x = x20;
        shadowSize.y = y3;
        shadowSize.y = __builtin_sqrtf(x17 * x17 + x18 * x18 + x19 * x19) + 20.0f;
        al::setShadowSize(coin, shadowSize, 0);
    }
    al::startHitReaction(this, "\220\266\220\254" /* 生成 */);
    mGeneratedNum++;
}

void CoinRailGenerator::init(const al::ActorInitInfo& info)
{
    sead::Vector3f shadowSize;
    s32 b38;
    s32 shadowLength;
    al::FunctorBase functorBase;
    CoinPopUp* coin;
    f32 z;
    f32 y;
    al::initActor(this, info);
    al::initNerve(this, &sCoinRailGeneratorNrvGenerate, 0);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    bool v7 = al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this));
    if (v7) {
        s32 v9 = data_003BD594;
        functorBase.mFunction = data_003BD590;
        functorBase.mFunctionAdjustment = v9;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5CAC;
        functorBase.mObject = this;
        al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase);
    }
    bool v12 = al::isExistRail(info);
    if (v12) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
    }
    al::tryGetArg0(&mMoveSpeed, info);
    al::tryGetArg1(&mInterval, info);
    al::tryGetArg2(&mLifeTime, info);
    f32 railLength = al::getRailTotalLength(this);
    f32 x32 = railLength / mInterval;
    b38 = toInt(x32 >= 0.0f ? x32 + 0.5f : x32 - 0.5f);
    s32 isExistArg3 = al::tryGetArg3(&b38, info);
    s32 v28 = b38;
    if (isExistArg3 != 0) v28--;
    s32 v29 = v28;
    if (isExistArg3 != 0) {
    }
    mInterval = railLength / (f32)v29;
    s32 coinNum = v28 + 1;
    shadowLength = -1;
    bool v31 = al::tryGetArg4(&shadowLength, info);
    if (v31) {
        sead::Vector3f* vector3f = al::getShadowSize(this, 0);
        f32 x33 = vector3f->x;
        y = vector3f->y;
        shadowSize.z = vector3f->z;
        shadowSize.x = x33;
        shadowSize.y = y;
        shadowSize.y = (f32)shadowLength;
        al::setShadowSize(this, shadowSize, 0);
    }
    void* group = operator new(0x14);
    if (group) {
        new (group) al::LiveActorGroup("CoinGroup", coinNum);
        field<s32>(group, 0x0) = (s32)data_003D66F4;
    }
    mCoinGroup = (al::LiveActorGroup*)group;
    for (s32 i = 0; i < coinNum; i++) {
        coin = new CoinPopUp(&((IUseCoinObserver&)*this));
        vcall<void>(coin, 0x4, (s32)&info);
        al::LiveActorGroup* coinGroup = mCoinGroup;
        coinGroup->registerActor((al::LiveActor*)coin);
    }
    mCoinGroup->makeActorDeadAll();
    sead::Quatf* quatf = &al::getQuat(this);
    f32 x62 = quatf->x;
    f32 y2 = quatf->y;
    z = quatf->z;
    mStartQuat.w = quatf->w;
    mStartQuat.x = x62;
    mStartQuat.y = y2;
    mStartQuat.z = z;
    makeActorDead();
}

void CoinRailGenerator::control()
{
    sead::Vector3f vector;
    al::moveSyncRail(this, mMoveSpeed);
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    vector.z = vector3f->z;
    vector.x = x5;
    vector.y = y;
    vector.y = y + 70.0f;
    al::setTrans(this, vector);
}

CoinRailGenerator::CoinRailGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mCoinGroup = NULL;
    mMoveSpeed = 10.0f;
    mInterval = 200.0f;
    mGeneratedNum = 0;
    mLifeTime = 0xB4;
    mStartQuat = *&sead::Quatf::unit;
}

void CoinRailGeneratorNrvGenerate::execute(al::NerveKeeper* a1)
{
    s32 v = 0;
    CoinRailGenerator* host = (CoinRailGenerator*)a1->mHost;
    s32 generatedNum = host->mGeneratedNum;
    if (generatedNum < host->mCoinGroup->mActorNum - 1) v = toInt(host->mInterval / host->mMoveSpeed * (f32)generatedNum);
    rp::rotateCoin(host, host->mStartQuat, 0.0f);
    if (al::isStep(host, v)) host->generateCoin();
    if (!al::isRailReachedEnd(host)) return;
    host->generateCoin();
    al::setNerve(host, &sCoinRailGeneratorNrvDisappear);
}

void CoinRailGeneratorNrvEnd::execute(al::NerveKeeper* a1)
{
    CoinRailGenerator* host = (CoinRailGenerator*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}

void CoinRailGeneratorNrvDisappear::execute(al::NerveKeeper* a1)
{
    CoinRailGenerator* host = (CoinRailGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::deleteEffect(&((al::IUseEffectKeeper&)*host), "CoinRailGenerator");
        al::hideModel(host);
    }
    if (!al::isGreaterEqualStep(host, host->mLifeTime)) return;
    host->kill();
}
