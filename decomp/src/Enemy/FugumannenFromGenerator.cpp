#include "Enemy/FugumannenFromGenerator.hpp"

#include "Effect/EffectObjLiftLiner.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/FugumannenGenerator.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopCoinThree.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/FugumannenFromGeneratorNrvAppear.hpp"
#include "Library/Nerve/FugumannenFromGeneratorNrvBlowDown.hpp"
#include "Library/Nerve/FugumannenFromGeneratorNrvDisappear.hpp"
#include "Library/Nerve/FugumannenFromGeneratorNrvFlyWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

// Only the first three that are knocked down leave coins.
void FugumannenGenerator::appearPopCoin(al::LiveActor* fugumannen)
{
    if (mCoinAppearNum < 3) {
        rp::appearPopCoinThree(this, al::getTrans(fugumannen));
        mCoinAppearNum++;
    }
}

void FugumannenGenerator::appearCountUpCoin(al::LiveActor* fugumannen)
{
    if (mCoinAppearNum < 3) {
        rp::appearCountUpCoinThreeThunk(this, al::getTrans(fugumannen));
        mCoinAppearNum++;
    }
}

bool FugumannenFromGenerator::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v5;
    if (!al::isNerve(this, &sFugumannenFromGeneratorNrvBlowDown) && !al::isSensorName(self, "Attack")) {
        if (!rp::tryKillByMsg(msg, this)) {
            if (!rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sFugumannenFromGeneratorNrvBlowDown)) {
                v5 = al::isMsg9(msg);
                if (!v5) return v5;
                rp::startBlowDownByMsg(msg, other, self, mBlowDownState);
                al::setNerve(this, &sFugumannenFromGeneratorNrvBlowDown);
            }
        } else {
            rp::appearCoinByMsg(this, msg);
        }
        return true;
    }
    v5 = false;
    return v5;
}

void FugumannenFromGenerator::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sFugumannenFromGeneratorNrvBlowDown) || !al::isSensorName(self, "Attack")) return;
    al::sendMsg41(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void FugumannenFromGenerator::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Fugumannen", "FromGenerator");
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
    }
    al::initNerve(this, &sFugumannenFromGeneratorNrvAppear, 1);
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sFugumannenFromGeneratorNrvBlowDown, "state:BlowDown");
    al::offCollide(this);
    rp::initItemCoin(this, info, 1);
    makeActorDead();
}

FugumannenFromGenerator::FugumannenFromGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveSpeed = 10.0f;
    mBlowDownState = NULL;
    mGenerator = NULL;
}

void FugumannenFromGeneratorNrvAppear::execute(al::NerveKeeper* a1)
{
    sead::Vector3f upDir;
    sead::Quatf pose;
    FugumannenFromGenerator* host = (FugumannenFromGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Appear");
        if (!host->mFlags.mIsCollideOff) al::offCollide(host);
    }
    al::moveSyncRail(host, host->mMoveSpeed);
    sead::Vector3f* gravity = &al::getGravity(host);
    f32 x17 = -gravity->z;
    f32 x18 = -gravity->y;
    upDir.x = -gravity->x;
    upDir.y = x18;
    upDir.z = x17;
    al::makeQuatFrontUp(&pose, al::getRailDir(host), upDir);
    al::updatePoseQuat(host, pose);
    if (al::isActionEnd(host)) al::setNerve(host, &sFugumannenFromGeneratorNrvFlyWait);
}

void FugumannenFromGeneratorNrvFlyWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f upDir;
    sead::Quatf pose;
    FugumannenFromGenerator* host = (FugumannenFromGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReactionAppear(host);
        al::tryStartAction(host, "FlyWait");
    }
    al::moveSyncRail(host, host->mMoveSpeed);
    sead::Vector3f* gravity = &al::getGravity(host);
    f32 x21 = -gravity->y;
    f32 x22 = -gravity->z;
    upDir.x = -gravity->x;
    upDir.y = x21;
    upDir.z = x22;
    al::makeQuatFrontUp(&pose, al::getRailDir(host), upDir);
    al::updatePoseQuat(host, pose);
    if (al::isRailReachedEnd(host)) al::setNerve(host, &sFugumannenFromGeneratorNrvDisappear);
}

void FugumannenFromGeneratorNrvBlowDown::execute(al::NerveKeeper* a1)
{
    FugumannenFromGenerator* host = (FugumannenFromGenerator*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    u32 msg = host->mBlowDownState->mMsg;
    if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsg61(msg)) {
        host->mGenerator->appearPopCoin(host);
    } else {
        host->mGenerator->appearCountUpCoin(host);
    }
    host->kill();
}

void FugumannenFromGeneratorNrvDisappear::execute(al::NerveKeeper* a1)
{
    FugumannenFromGenerator* host = (FugumannenFromGenerator*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Disappear");
    if (!al::isActionEnd(host)) return;
    host->kill();
}
