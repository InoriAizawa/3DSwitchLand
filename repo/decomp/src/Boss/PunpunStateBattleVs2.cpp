#include "Boss/PunpunStateBattleVs2Parts.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/Punpun.hpp"
#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunStateAttack.hpp"
#include "Boss/PunpunStateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleVs1.hpp"
#include "Boss/PunpunStateBattleVs2.hpp"
#include "Boss/PunpunStateBattleVs2Param.hpp"
#include "Boss/PunpunStateMove.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/EnemyStateAirDamage.hpp"
#include "Enemy/EnemyStateDownAction.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParabolicPathCalcPosition.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvAirDie.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvAirDiePressDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvAirDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvAirPressDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvAttack.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvDie.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvDieDeathArea.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvDieHipDrop.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvDiePressDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvFireBallDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvHipDropDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvMove.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvPressDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvShellAttack.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvTailDown.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool PunpunStateBattleVs2::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    PunpunStateBattleVs2NrvAirPressDown* trampledNerve;
    bool isDamage;
    PunpunStateBattleVs2NrvAirDown* damageNerve;
    if (al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvShellAttack)) return mStateShellAttack->receiveMsg(msg, other, self);
    if (!al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvPressDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvHipDropDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvFireBallDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvTailDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirPressDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDie) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDiePressDown) && !al::isMsgPlayerInvincibleAttack(msg)) {
        if (rp::isMsgPlayerTrample(msg, other, self) || rp::isMsgTrample7Or10(msg)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            reactTrample();
            bool isDead = mPunpun->loseLife();
            Punpun* punpun3 = mPunpun;
            if (!isDead) {
                if (!al::isCollidedGroundOrWallEdge(punpun3)) {
                    trampledNerve = &sPunpunStateBattleVs2NrvAirPressDown;
                } else if (rp::isMsgTrample7Or10(msg)) {
                    trampledNerve = (PunpunStateBattleVs2NrvAirPressDown*)&sPunpunStateBattleVs2NrvHipDropDown;
                } else {
                    trampledNerve = (PunpunStateBattleVs2NrvAirPressDown*)&sPunpunStateBattleVs2NrvPressDown;
                }
            } else if (!al::isCollidedGroundOrWallEdge(punpun3)) {
                trampledNerve = (PunpunStateBattleVs2NrvAirPressDown*)&sPunpunStateBattleVs2NrvAirDiePressDown;
            } else if (rp::isMsgTrample7Or10(msg)) {
                trampledNerve = (PunpunStateBattleVs2NrvAirPressDown*)&sPunpunStateBattleVs2NrvDieHipDrop;
            } else {
                trampledNerve = (PunpunStateBattleVs2NrvAirPressDown*)&sPunpunStateBattleVs2NrvDiePressDown;
            }
            al::setNerve((al::LiveActor*)this, trampledNerve);
            return true;
        }
        isDamage = rp::isMsgBlowDownNoBoomerang(msg);
        if (isDamage) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            rp::startHitReactionBlowHitByMsg(msg, mPunpun, other, self);
            if (rp::isMsgFireBallOrBoomerangReflect(msg)) {
                al::IUseAudioKeeper* punpun = (al::IUseAudioKeeper*)(void*)mPunpun;
                s32 sePitch = (s16)mFireBallHitCount;
                if (punpun) punpun = (al::IUseAudioKeeper*)((u8*)punpun + 0x8);
                al::startSeByNameWithParam(punpun, "SeBmPunpunFireDamage", 0, sePitch);
                mFireBallHitCount++;
                reactFireBall(msg);
            }
            if (!rp::isMsgFireBallOrBoomerangReflect(msg) || mFireBallHitCount >= 5) {
                bool isDead2 = mPunpun->loseLife();
                Punpun* punpun2 = mPunpun;
                if (!isDead2) {
                    if (!al::isCollidedGroundOrWallEdge(punpun2)) {
                        damageNerve = &sPunpunStateBattleVs2NrvAirDown;
                    } else if (al::isMsgPlayerTailAttack(msg)) {
                        damageNerve = (PunpunStateBattleVs2NrvAirDown*)&sPunpunStateBattleVs2NrvTailDown;
                    } else {
                        damageNerve = (PunpunStateBattleVs2NrvAirDown*)&sPunpunStateBattleVs2NrvFireBallDown;
                    }
                } else if (!al::isCollidedGroundOrWallEdge(punpun2)) {
                    damageNerve = (PunpunStateBattleVs2NrvAirDown*)&sPunpunStateBattleVs2NrvAirDie;
                } else {
                    damageNerve = (PunpunStateBattleVs2NrvAirDown*)&sPunpunStateBattleVs2NrvDie;
                }
                al::setNerve((al::LiveActor*)this, damageNerve);
            }
            return true;
        }
    } else {
        isDamage = false;
    }
    return isDamage;
}

void PunpunStateBattleVs2::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    bool isEye = al::isSensorEye(self);
    if (!isEye && (al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvPressDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvHipDropDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvFireBallDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvTailDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirPressDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDie) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDiePressDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvDie))) {
        al::sendMsg41(other, self);
        return;
    }
    bool isAttacking = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAttack);
    if (isAttacking) mStateAttack->attackSensor(self, other);
    bool isPressDown = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvPressDown);
    if (isPressDown || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvHipDropDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvFireBallDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvTailDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirPressDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDie) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDiePressDown)) {
        sead::PtrArrayImpl* boomerangs = mPunpun->mBoomerangs;
        for (s32 i = 0; boomerangs->mPtrNum > i; i++) {
            void* boomerang = (u32)boomerangs->mPtrNum > (u32)i ? boomerangs->mPtrs[i] : NULL;
            if ((s32)other->mParentActor == (s32)boomerang) {
                void* boomerang2 = (u32)boomerangs->mPtrNum > (u32)i ? boomerangs->mPtrs[i] : NULL;
                vcall<void>(boomerang2, 0x14);
            }
        }
    }
    bool v9 = al::isSensorName(self, "Attack");
    if (v9 || al::isSensorName(self, "AttackHead")) {
        bool isShellAttack = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvShellAttack);
        if (isShellAttack) {
            mStateShellAttack->attackSensor(self, other);
            return;
        }
        bool isAttackSent = al::sendMsgEnemyAttack(other, self);
        if (!isAttackSent) al::sendMsg42(other, self);
    }
}

void PunpunStateBattleVs2::kill()
{
    if (al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvShellAttack) && !al::isNewNerve((al::IUseNerve*)this)) returnToDefaultCamera();
    PunpunStateBattle::kill();
}

PunpunStateBattleVs2::PunpunStateBattleVs2(Punpun* punpun, const al::ActorInitInfo& info)
    : PunpunStateBattle("battle[Vs2]", punpun)
{
    mBattleParam = NULL;
    void* p = operator new(0xC);
    if (p) {
        Punpun* punpun2 = mPunpun;
        void* param = p;
        field<s32>(param, 0x0) = (s32)al::getActorParamF32(punpun2, "\203\136\201\133\203\223\215\305\221\345\212\160\223\170" /* ターン最大角度 */);
        field<s32>(param, 0x4) = (s32)al::getActorParamF32(punpun2, "\203\165\201\133\203\201\203\211\203\223\224\362\213\227\227\243" /* ブーメラン飛距離 */);
        p = param;
        field<s32>(param, 0x8) = (s32)al::getActorParamS32(punpun2, "\216\200\226\123\203\107\203\212\203\101\202\305\202\314\216\200\226\123\222\170\211\204\216\236\212\324" /* 死亡エリアでの死亡遅延時間 */);
    }
    mBattleParam = (PunpunStateBattleVs2Param*)p;
    initNerve(&sPunpunStateBattleVs2NrvAttack, 16);
    sead::PtrArrayImpl* boomerangs = mPunpun->mBoomerangs;
    mStateAttack = new PunpunStateAttack(mPunpun, boomerangs);
    mStateShellAttack = new PunpunStateShellAttack(mPunpun, info, true);
    mStateMove = new PunpunStateMove(mPunpun, info, boomerangs->mPtrNum != 0 ? (PunpunBoomerang*)*boomerangs->mPtrs : NULL);
    al::initNerveState((al::IUseNerve*)this, mStateAttack, &sPunpunStateBattleVs2NrvAttack, "[state]\215\125\214\202" /* [state]攻撃 */);
    al::initNerveState((al::IUseNerve*)this, mStateMove, &sPunpunStateBattleVs2NrvMove, "[state]\210\332\223\256" /* [state]移動 */);
    al::initNerveState((al::IUseNerve*)this, mStateShellAttack, &sPunpunStateBattleVs2NrvShellAttack, "[state]\203\130\203\112\203\103\203\101\203\136\203\142\203\116" /* [state]スカイアタック */);
    void* statePressDown = operator new(16);
    if (statePressDown) {
        new (statePressDown) EnemyStateDownAction(mPunpun);
        field<s32>(statePressDown, 0x0) = (s32)data_003D05EC;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)statePressDown, &sPunpunStateBattleVs2NrvPressDown, "[state]\203\137\203\201\201\133\203\127:\223\245\202\334\202\352" /* [state]ダメージ:踏まれ */);
    void* stateHipDropDown = operator new(16);
    if (stateHipDropDown) {
        new (stateHipDropDown) EnemyStateDownAction(mPunpun);
        field<s32>(stateHipDropDown, 0x0) = (s32)data_003D05EC;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateHipDropDown, &sPunpunStateBattleVs2NrvHipDropDown, "[state]\203\137\203\201\201\133\203\127:\203\161\203\142\203\166\203\150\203\215\203\142\203\166" /* [state]ダメージ:ヒップドロップ */);
    void* stateFireBallDown = operator new(16);
    if (stateFireBallDown) {
        new (stateFireBallDown) EnemyStateDownAction(mPunpun);
        field<s32>(stateFireBallDown, 0x0) = (s32)data_003CFE4C;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateFireBallDown, &sPunpunStateBattleVs2NrvFireBallDown, "[state]\203\137\203\201\201\133\203\127:\203\164\203\100\203\103\203\101\203\173\201\133\203\213" /* [state]ダメージ:ファイアボール */);
    void* stateTailDown = operator new(16);
    if (stateTailDown) {
        new (stateTailDown) EnemyStateDownAction(mPunpun);
        field<s32>(stateTailDown, 0x0) = (s32)data_003CFE78;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateTailDown, &sPunpunStateBattleVs2NrvTailDown, "[state]\203\137\203\201\201\133\203\127:\202\265\202\301\202\333" /* [state]ダメージ:しっぽ */);
    void* stateAirDown = operator new(0x14);
    if (stateAirDown) {
        new (stateAirDown) EnemyStateAirDamage(mPunpun);
        field<s32>(stateAirDown, 0x0) = (s32)data_003D0D1C;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateAirDown, &sPunpunStateBattleVs2NrvAirDown, "[state]\203\137\203\201\201\133\203\127:\213\363\222\206\202\342\202\347\202\352" /* [state]ダメージ:空中やられ */);
    void* stateAirPressDown = operator new(0x14);
    if (stateAirPressDown) {
        new (stateAirPressDown) EnemyStateAirDamage(mPunpun);
        field<s32>(stateAirPressDown, 0x0) = (s32)data_003D1604;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateAirPressDown, &sPunpunStateBattleVs2NrvAirPressDown, "[state]\203\137\203\201\201\133\203\127:\213\363\222\206\223\245\202\334\202\352" /* [state]ダメージ:空中踏まれ */);
    void* stateAirDie = operator new(0x14);
    if (stateAirDie) {
        new (stateAirDie) EnemyStateAirDamage(mPunpun);
        field<s32>(stateAirDie, 0x0) = (s32)data_003D0A28;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateAirDie, &sPunpunStateBattleVs2NrvAirDie, "[state]\203\137\203\201\201\133\203\127:\213\363\222\206\202\306\202\307\202\337" /* [state]ダメージ:空中とどめ */);
    void* stateAirDiePressDown = operator new(0x14);
    if (stateAirDiePressDown) {
        new (stateAirDiePressDown) EnemyStateAirDamage(mPunpun);
        field<s32>(stateAirDiePressDown, 0x0) = (s32)data_003D148C;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateAirDiePressDown, &sPunpunStateBattleVs2NrvAirDiePressDown, "[state]\203\137\203\201\201\133\203\127:\213\363\222\206\202\323\202\334\202\352\202\306\202\307\202\337" /* [state]ダメージ:空中ふまれとどめ */);
}

void PunpunStateBattleVs2NrvDie::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs2*)a1->mHost)->updateDown();
}

bool PunpunStateBattleVs2::isDownInAir()
{
    if (!mIsDead || (!al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDie) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAirDiePressDown))) return false;
    return true;
}

bool PunpunStateBattleVs2::isDownByTrample()
{
    s32 v2;
    if (mIsDead && al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvDiePressDown)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool PunpunStateBattleVs2::isLookAtPlayer()
{
    bool v = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvAttack);
    if (!v) return v;
    return func_00216F6C();
}

bool PunpunStateBattleVs2::isDownByHipDrop()
{
    s32 v2;
    if (mIsDead && al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvDieHipDrop)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool PunpunStateBattleVs2::isDownByDeathArea()
{
    s32 v2;
    if (mIsDead && al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvDieDeathArea)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

void PunpunStateBattleVs2NrvShellAttack::executeOnEnd(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs2*)a1->mHost)->returnToDefaultCamera();
}

void PunpunStateBattleVs2NrvShellAttack::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs2*)a1->mHost)->updateShellAttack(&sPunpunStateBattleVs2NrvMove);
}

void PunpunStateBattleVs2NrvFireBallDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs2* host = (PunpunStateBattleVs2*)a1->mHost;
    host->updateDamage(&sPunpunStateBattleVs2NrvShellAttack);
    if (!al::isInDeathArea(al::getTrans(host->mPunpun))) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateBattleVs2NrvDieDeathArea);
}

void PunpunStateBattleVs2NrvTailDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs2* host = (PunpunStateBattleVs2*)a1->mHost;
    host->updateDamage(&sPunpunStateBattleVs2NrvShellAttack);
    if (!al::isInDeathArea(al::getTrans(host->mPunpun))) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateBattleVs2NrvDieDeathArea);
}

void PunpunStateBattleVs2NrvPressDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs2* host = (PunpunStateBattleVs2*)a1->mHost;
    host->updateDamage(&sPunpunStateBattleVs2NrvShellAttack);
    if (!al::isInDeathArea(al::getTrans(host->mPunpun))) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateBattleVs2NrvDieDeathArea);
}

void PunpunStateBattleVs2NrvAirDie::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs2* host = (PunpunStateBattleVs2*)a1->mHost;
    if (al::isInDeathArea(al::getTrans(host->mPunpun))) {
        al::setNerve((al::LiveActor*)host, &sPunpunStateBattleVs2NrvDieDeathArea);
        return;
    }
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->kill();
}

void PunpunStateBattleVs2NrvDiePressDown::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs2*)a1->mHost)->updateDown();
}

void PunpunStateBattleVs2NrvAirDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs2* host = (PunpunStateBattleVs2*)a1->mHost;
    host->updateDamage(&sPunpunStateBattleVs2NrvShellAttack);
    if (!al::isInDeathArea(al::getTrans(host->mPunpun))) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateBattleVs2NrvDieDeathArea);
}

void PunpunStateBattleVs2NrvDieHipDrop::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs2*)a1->mHost)->updateDown();
}

void PunpunStateBattleVs2NrvDieDeathArea::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs2*)a1->mHost)->updateDown();
}

void PunpunStateBattleVs2NrvAttack::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(PunpunStateBattleVs2*)a1->mHost, &sPunpunStateBattleVs2NrvMove);
}

void PunpunStateBattleVs2NrvHipDropDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs2* host = (PunpunStateBattleVs2*)a1->mHost;
    host->updateDamage(&sPunpunStateBattleVs2NrvShellAttack);
    if (!al::isInDeathArea(al::getTrans(host->mPunpun))) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateBattleVs2NrvDieDeathArea);
}

void PunpunStateBattleVs2NrvAirDiePressDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs2* host = (PunpunStateBattleVs2*)a1->mHost;
    if (al::isInDeathArea(al::getTrans(host->mPunpun))) {
        al::setNerve((al::LiveActor*)host, &sPunpunStateBattleVs2NrvDieDeathArea);
        return;
    }
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->kill();
}

void PunpunStateBattleVs2NrvAirPressDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs2* host = (PunpunStateBattleVs2*)a1->mHost;
    host->updateDamage(&sPunpunStateBattleVs2NrvShellAttack);
    if (!al::isInDeathArea(al::getTrans(host->mPunpun))) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateBattleVs2NrvDieDeathArea);
}
