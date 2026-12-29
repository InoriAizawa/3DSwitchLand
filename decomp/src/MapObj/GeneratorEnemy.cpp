#include "MapObj/GeneratorEnemy.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Karon.hpp"
#include "Enemy/Kuribo.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/GeneratorEnemyNrvBreak.hpp"
#include "Library/Nerve/GeneratorEnemyNrvRelease.hpp"
#include "Library/Nerve/GeneratorEnemyNrvReleaseSign.hpp"
#include "Library/Nerve/GeneratorEnemyNrvWait.hpp"
#include "Library/Nerve/GoAndReturnPartsNrvStandBy.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/GoAndReturnParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void GeneratorEnemyNrvRelease::execute(al::NerveKeeper* a1)
{
    ((GeneratorEnemy*)a1->mHost)->exeRelease();
}

bool GeneratorEnemy::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v3;
    if (al::isMsgPlayerFloorTouch(msg)) al::setNerve(this, &sGeneratorEnemyNrvWait);
    if (!al::isMsgPlayerInvincibleAttack(msg)) {
        v3 = al::isMsg8(msg);
        if (!v3) return v3;
    }
    al::BreakModel* breakModel = mBreakModel;
    breakModel->appear();
    al::tryStartAction(mBreakModel, "Break");
    al::startHitReactionBreak(this);
    al::setNerve(this, &sGeneratorEnemyNrvBreak);
    v3 = true;
    return v3;
}

void GeneratorEnemy::init(const al::ActorInitInfo& info)
{
    s32 isDropOneUp[1];
    s32 enemyType;
    Karon* karon_;
    al::initActor(this, info);
    al::initNerve(this, &sGeneratorEnemyNrvWait, 0);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::tryGetArg0(&mEnemyNum, info);
    enemyType = -1;
    al::tryGetArg1(&enemyType, info);
    field<u8>(isDropOneUp, 0x0) = 0;
    al::tryGetArg2((bool*)isDropOneUp, info);
    mEnemies = (IThrowObj**)operator new[](mEnemyNum << 2);
    s32 enemyType2 = enemyType;
    if (enemyType2 == 0) {
        for (s32 i = 0; mEnemyNum > i; i++) {
            void* kuribo_ = new Kuribo("\203\116\203\212\203\173\201\133" /* クリボー */);
            if (field<u8>(isDropOneUp, 0x0) != 0) ((Kuribo*)kuribo_)->initItemOneUp(info);
            vcall<void>(kuribo_, 0x4, (s32)&info);
            vcall<void>(kuribo_, 0x18);
            mEnemies[i] = kuribo_ ? (IThrowObj*)((u8*)kuribo_ + 0x60) : NULL;
        }
    } else {
        s32 enemyNum = mEnemyNum;
        if (enemyType2 == 1) {
            s32 j = 0;
            if (enemyNum > 0) {
                do {
                    karon_ = new Karon("\203\112\203\215\203\223" /* カロン */);
                    al::initCreateActorWithPlacementInfo((al::LiveActor*)karon_, info);
                    vcall<void>(karon_, 0x18);
                    mEnemies[j] = karon_ ? (IThrowObj*)((u8*)karon_ + 0x60) : NULL;
                    j++;
                } while (mEnemyNum > j);
            }
        } else {
            s32 k = 0;
            if (enemyNum > 0) {
                do {
                    void* kuriboDefault = new Kuribo("\203\116\203\212\203\173\201\133" /* クリボー */);
                    if (field<u8>(isDropOneUp, 0x0) != 0) ((Kuribo*)kuriboDefault)->initItemOneUp(info);
                    vcall<void>(kuriboDefault, 0x4, (s32)&info);
                    vcall<void>(kuriboDefault, 0x18);
                    mEnemies[k] = kuriboDefault ? (IThrowObj*)((u8*)kuriboDefault + 0x60) : NULL;
                    k++;
                } while (mEnemyNum > k);
            }
        }
    }
    al::BreakModel* breakModel = new al::BreakModel(this, "\223\107\203\127\203\106\203\154\203\214\201\133\203\136\201\133\211\363\202\352\203\202\203\146\203\213" /* 敵ジェネレーター壊れモデル */, "GeneratorEnemyBreak", NULL, "Break");
    mBreakModel = breakModel;
    vcall<void>(breakModel, 0x4, (s32)&info);
    rp::initItemCountUpCoin(this, info, 3);
    makeActorAppeared();
}

GeneratorEnemy::GeneratorEnemy(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mEnemies = NULL;
    mBreakModel = NULL;
    mEnemyNum = 3;
}

// Called when switch A comes on.
void GoAndReturnParts::start()
{
    if (!al::isNerve(this, &sGoAndReturnPartsNrvStandBy)) return;
    al::startHitReactionStart(this);
    if (!al::isExistAction(this, "Activate")) {
        al::startNerveAction(this, "Go");
        return;
    }
    al::startNerveAction(this, "Activate");
}

// The enemy gives a 1-Up instead of a coin.
void Kuribo::initItemOneUp(const al::ActorInitInfo& info)
{
    rp::initItemOneUp(this, info, 1);
    mIsDropOneUp = true;
}

void GeneratorEnemyNrvWait::execute(al::NerveKeeper* a1)
{
    GeneratorEnemy* host = (GeneratorEnemy*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*host)) && al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) {
        s32 i = 0;
        if (host->mEnemyNum > 0) {
            for (;;) {
                IThrowObj* enemies = host->mEnemies[i];
                if (enemies->isEnableThrow()) break;
                i++;
                if (host->mEnemyNum <= i) return;
            }
            al::setNerve(host, &sGeneratorEnemyNrvReleaseSign);
        }
    }
}

void GeneratorEnemyNrvBreak::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    GeneratorEnemy* host = (GeneratorEnemy*)a1->mHost;
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    vector.z = vector3f->z;
    vector.x = x;
    vector.y = y;
    vector.y = y + 150.0f;
    rp::appearCountUpCoinThreeThunk(host, vector);
    host->kill();
}

void GeneratorEnemyNrvReleaseSign::execute(al::NerveKeeper* a1)
{
    GeneratorEnemy* host = (GeneratorEnemy*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "ReleaseSign");
    if (!al::isGreaterEqualStep(host, 0x1E)) return;
    al::setNerve(host, &sGeneratorEnemyNrvRelease);
}

const char* GoAndReturnPartsNrvStandBy::getActionName()
{
    return "StandBy";
}

void GoAndReturnPartsNrvStandBy::execute(al::NerveKeeper* a1)
{

}
