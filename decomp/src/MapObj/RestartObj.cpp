#include "MapObj/RestartObj.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/RestartObjNrvAfter.hpp"
#include "Library/Nerve/RestartObjNrvBefore.hpp"
#include "Library/Nerve/RestartObjNrvGet.hpp"
#include "Library/Nerve/RestartObjNrvShake.hpp"
#include "Library/Nerve/RestartObjNrvShakeBefore.hpp"
#include "Library/Nerve/RestartObjNrvShakeEnd.hpp"
#include "Library/Nerve/RestartObjNrvShakeInterval.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/PlaySessionClear.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/PlaySessionSetTime.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool RestartObj::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v24;
    if (!al::isMsgPlayerFireBallAttack(msg)) {
        if (al::isSensorName(self, "Push")) {
            if (!al::isNerve(this, &sRestartObjNrvShakeEnd)) {
                v24 = al::isNerve(this, &sRestartObjNrvShakeInterval);
                if (!v24) return v24;
            }
            al::sendMsg41(other, self);
            return true;
        }
        if (al::isNerve(this, &sRestartObjNrvShakeEnd) && (al::isMsgPlayerTailAttack(msg) || al::isMsgPlayerBoomerangAttack(msg) || al::isMsgKickKouraAttack(msg))) al::setNerve(this, &sRestartObjNrvShake);
        if (!al::isNerve(this, &sRestartObjNrvShakeInterval)) {
            if (al::isNerve(this, &sRestartObjNrvBefore) || al::isNerve(this, &sRestartObjNrvShakeBefore)) {
                if (al::isMsgPlayerTailAttack(msg) || al::isMsgPlayerBoomerangAttack(msg)) al::startHitReaction(this, "\215\144\222\274" /* 硬直 */);
                if (al::isMsgPlayerKick(msg) || al::isMsgPlayerTailAttack(msg)) {
                    al::setNerve(this, &sRestartObjNrvGet);
                    if (rp::isPlayerChangingFigure(other)) return true;
                    rp::changePlayerFigureByKinokoSuper(other);
                    return true;
                }
                if (al::isMsgPlayerBoomerangAttack(msg) || al::isMsgKickKouraAttack(msg)) {
                    al::setNerve(this, &sRestartObjNrvGet);
                    return true;
                }
                if (al::isMsgKickStoneAttack(msg) && al::isNerve(this, &sRestartObjNrvBefore)) {
                    al::setNerve(this, &sRestartObjNrvShakeBefore);
                    return true;
                }
            }
            if (!al::isNerve(this, &sRestartObjNrvAfter) || (!rp::isMsgItemGet(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg))) return false;
        } else if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) {
            al::setNerve(this, &sRestartObjNrvShakeInterval);
            v24 = false;
            return v24;
        }
        al::setNerve(this, &sRestartObjNrvShake);
        return true;
    }
    return false;
}

void RestartObj::init(const al::ActorInitInfo& info)
{
    f32 flagFrame;
    al::initActor(this, info);
    if (rp::getCheckpointIndex() == 1) {
        if (rp::isPlayerLuigi()) {
            flagFrame = 2.0f;
        } else {
            flagFrame = 1.0f;
        }
        al::startMtpAnimAndSetFrameAndStop(this, "FlagPattern", flagFrame);
        rp::restartStageTimer();
        al::tryStartAction(this, "After");
        al::initNerve(this, &sRestartObjNrvAfter, 0);
    } else {
        al::initNerve(this, &sRestartObjNrvBefore, 0);
    }
    makeActorAppeared();
}

RestartObj::RestartObj(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

void rp::tryGetStageTimerRestart(s32* time)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
    al::ByamlIter* byamlIter = (al::ByamlIter*)field<s32>(iSceneObj, 0x4);
    if (!byamlIter) return;
    byamlIter->tryGetIntByKey(time, "StageTimerRestart");
}

// From a checkpoint the player gets 300 seconds or what the stage's "StageTimerRestart" says.
void rp::restartStageTimer()
{
    s32 restartTime;
    bool isExist = al::isExistSceneObj(cSceneObjId_CounterTimeLimit);
    if (isExist) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterTimeLimit);
        restartTime = 0x12C;
        rp::tryGetStageTimerRestart(&restartTime);
        rp::setStageTimeLeft(restartTime);
        (iSceneObj ? (CounterTimeLimit*)((u8*)iSceneObj + -0x30) : (CounterTimeLimit*)(void*)iSceneObj)->updateTimeText();
    }
}

// The flag has one frame each for nobody, Mario and Luigi.
void al::startMtpAnimAndSetFrameAndStop(al::LiveActor* actor, const char* animName, f32 frame)
{
    actor->mModelKeeper->mModelCtr->mMtpAnim->startAnim(animName);
    actor->mModelKeeper->mModelCtr->mMtpAnim->setFrame(frame);
    actor->mModelKeeper->mModelCtr->mMtpAnim->setFrameRate(0.0f);
}

bool rp::isPlayerLuigi()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    if (gameDataHolder->mCommonData->mIsInTitle) return false;
    return getGameDataHolder()->getCurrentFile()->isLuigi();
}

s32 rp::getCheckpointIndex()
{
    PlaySession* playSession = getPlaySession();
    return playSession->mCheckpointIndex;
}

bool al::isMsgKickStoneAttack(u32 msg)
{
    return (s32)msg == 0x28 ? 1 : 0;
}

void rp::changePlayerFigureByKinokoSuper(al::HitSensor* playerSensor)
{
    s32 b10;
    b10 = 0;
    ((PlayerFigureStatus*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40))->changeByItem(b10);
}

bool al::isMsgPlayerKick(u32 msg)
{
    return (s32)msg == 0x13 ? 1 : 0;
}

bool GameDataFile::isLuigi()
{
    return mIsLuigi;
}

void RestartObjNrvGet::execute(al::NerveKeeper* a1)
{
    f32 flagFrame;
    RestartObj* host = (RestartObj*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Get");
        if (rp::isPlayerLuigi()) {
            flagFrame = 2.0f;
        } else {
            flagFrame = 1.0f;
        }
        al::startMtpAnimAndSetFrameAndStop(host, "FlagPattern", flagFrame);
        rp::setCheckpointIndex(1);
        rp::keepCollectCoins();
    }
    if (!al::isActionEnd(host)) return;
    al::tryStartAction(host, "After");
    al::setNerve(host, &sRestartObjNrvAfter);
}

void RestartObjNrvShake::execute(al::NerveKeeper* a1)
{
    RestartObj* host = (RestartObj*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Shake");
    if (!al::isGreaterEqualStep(host, 8)) return;
    al::setNerve(host, &sRestartObjNrvShakeEnd);
}

void RestartObjNrvAfter::execute(al::NerveKeeper* a1)
{

}

void RestartObjNrvShakeInterval::execute(al::NerveKeeper* a1)
{
    RestartObj* host = (RestartObj*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 5)) return;
    al::setNerve(host, &sRestartObjNrvAfter);
}

void RestartObjNrvBefore::execute(al::NerveKeeper* a1)
{
    RestartObj* host = (RestartObj*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startMtpAnimAndSetFrameAndStop(host, "FlagPattern", 0.0f);
    al::tryStartAction(host, "Before");
}

void RestartObjNrvShakeEnd::execute(al::NerveKeeper* a1)
{
    RestartObj* host = (RestartObj*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    al::tryStartAction(host, "After");
    al::setNerve(host, &sRestartObjNrvShakeInterval);
}

void RestartObjNrvShakeBefore::execute(al::NerveKeeper* a1)
{
    RestartObj* host = (RestartObj*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Shake");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sRestartObjNrvBefore);
}
