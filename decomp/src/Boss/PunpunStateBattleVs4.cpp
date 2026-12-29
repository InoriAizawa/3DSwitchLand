#include "Boss/PunpunStateBattleVs4.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/Punpun.hpp"
#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunStateAttack.hpp"
#include "Boss/PunpunStateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleVs1.hpp"
#include "Boss/PunpunStateMove.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParts.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/EnemyStateAirDamage.hpp"
#include "Enemy/EnemyStateDownAction.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParabolicPathCalcPosition.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvAirDie.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvAirDiePressDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvAirDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvAirPressDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvAttack.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvDie.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvDieHipDrop.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvDiePressDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvFireBallDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvHipDropDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvMove.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvPressDown.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvShellAttack.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvTailDown.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvChangeShell.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool PunpunStateBattleVs4::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    PunpunStateBattleVs4NrvAirPressDown* trampledNerve;
    bool isDamage;
    PunpunStateBattleVs4NrvAirDown* damageNerve;
    if (al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvShellAttack)) return mStateShellAttack->receiveMsg(msg, other, self);
    if (!al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvPressDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvHipDropDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvFireBallDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvTailDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirPressDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDie) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDiePressDown) && !al::isMsgPlayerInvincibleAttack(msg)) {
        if (rp::isMsgPlayerTrample(msg, other, self) || rp::isMsgTrample7Or10(msg)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            reactTrample();
            bool isDead = mPunpun->loseLife();
            Punpun* punpun3 = mPunpun;
            if (!isDead) {
                if (!al::isOnGround(punpun3, 0)) {
                    trampledNerve = &sPunpunStateBattleVs4NrvAirPressDown;
                } else if (rp::isMsgTrample7Or10(msg)) {
                    trampledNerve = (PunpunStateBattleVs4NrvAirPressDown*)&sPunpunStateBattleVs4NrvHipDropDown;
                } else {
                    trampledNerve = (PunpunStateBattleVs4NrvAirPressDown*)&sPunpunStateBattleVs4NrvPressDown;
                }
            } else if (!al::isOnGround(punpun3, 0)) {
                trampledNerve = (PunpunStateBattleVs4NrvAirPressDown*)&sPunpunStateBattleVs4NrvAirDiePressDown;
            } else if (rp::isMsgTrample7Or10(msg)) {
                trampledNerve = (PunpunStateBattleVs4NrvAirPressDown*)&sPunpunStateBattleVs4NrvDieHipDrop;
            } else {
                trampledNerve = (PunpunStateBattleVs4NrvAirPressDown*)&sPunpunStateBattleVs4NrvDiePressDown;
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
                    if (!al::isOnGround(punpun2, 0)) {
                        damageNerve = &sPunpunStateBattleVs4NrvAirDown;
                    } else if (al::isMsgPlayerTailAttack(msg)) {
                        damageNerve = (PunpunStateBattleVs4NrvAirDown*)&sPunpunStateBattleVs4NrvTailDown;
                    } else {
                        damageNerve = (PunpunStateBattleVs4NrvAirDown*)&sPunpunStateBattleVs4NrvFireBallDown;
                    }
                } else if (!al::isOnGround(punpun2, 0)) {
                    damageNerve = (PunpunStateBattleVs4NrvAirDown*)&sPunpunStateBattleVs4NrvAirDie;
                } else {
                    damageNerve = (PunpunStateBattleVs4NrvAirDown*)&sPunpunStateBattleVs4NrvDie;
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

void PunpunStateBattleVs4::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    bool isEye = al::isSensorEye(self);
    if (isEye || (!al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvPressDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvHipDropDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvFireBallDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvTailDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirPressDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDie) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDiePressDown) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvDie))) {
        bool isAttacking = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAttack);
        if (isAttacking) mStateAttack->attackSensor(self, other);
        bool isPressDown = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvPressDown);
        if (isPressDown || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvHipDropDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvFireBallDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvTailDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirPressDown) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDie) || al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDiePressDown)) {
            sead::PtrArrayImpl* boomerangs = mPunpun->mBoomerangs;
            for (s32 i = 0; boomerangs->mPtrNum > i; i++) {
                void* boomerang = (u32)boomerangs->mPtrNum > (u32)i ? boomerangs->mPtrs[i] : NULL;
                if ((s32)other->mParentActor == (s32)boomerang) {
                    void* boomerang2 = (u32)boomerangs->mPtrNum > (u32)i ? boomerangs->mPtrs[i] : NULL;
                    vcall<void>(boomerang2, 0x14);
                }
            }
        }
        bool isShellAttack = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvShellAttack);
        if (!isShellAttack || !mStateShellAttack->isChangeShell()) {
            bool v11 = al::isSensorName(self, "Attack");
            if (v11 || al::isSensorName(self, "AttackHead")) {
                bool isShellAttack2 = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvShellAttack);
                if (isShellAttack2) {
                    mStateShellAttack->attackSensor(self, other);
                    return;
                }
                bool isAttackSent = al::sendMsgEnemyAttack(other, self);
                if (!isAttackSent) {
                    al::sendMsg42(other, self);
                    return;
                }
            }
            return;
        }
    }
    al::sendMsg41(other, self);
}

void PunpunStateBattleVs4::kill()
{
    if (al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvShellAttack) && !al::isNewNerve((al::IUseNerve*)this)) returnToDefaultCamera();
    PunpunStateBattle::kill();
}

PunpunStateBattleVs4::PunpunStateBattleVs4(Punpun* punpun, const al::ActorInitInfo& info)
    : PunpunStateBattle("battle[Vs4]", punpun)
{
    mBattleParam = NULL;
    void* p = operator new(8);
    if (p) {
        Punpun* punpun2 = mPunpun;
        void* param = p;
        field<s32>(param, 0x0) = (s32)al::getActorParamF32(punpun2, "\203\136\201\133\203\223\215\305\221\345\212\160\223\170" /* ターン最大角度 */);
        p = param;
        field<s32>(param, 0x4) = (s32)al::getActorParamF32(punpun2, "\203\165\201\133\203\201\203\211\203\223\224\362\213\227\227\243" /* ブーメラン飛距離 */);
    }
    mBattleParam = (PunpunStateBattleVs4Param*)p;
    initNerve(&sPunpunStateBattleVs4NrvAttack, 16);
    sead::PtrArrayImpl* boomerangs = mPunpun->mBoomerangs;
    mStateAttack = new PunpunStateAttack(mPunpun, boomerangs);
    mStateShellAttack = new PunpunStateShellAttack(mPunpun, info, true);
    mStateMove = new PunpunStateMove(mPunpun, info, boomerangs->mPtrNum != 0 ? (PunpunBoomerang*)*boomerangs->mPtrs : NULL);
    al::initNerveState((al::IUseNerve*)this, mStateAttack, &sPunpunStateBattleVs4NrvAttack, "[state]\215\125\214\202" /* [state]攻撃 */);
    al::initNerveState((al::IUseNerve*)this, mStateMove, &sPunpunStateBattleVs4NrvMove, "[state]\210\332\223\256" /* [state]移動 */);
    al::initNerveState((al::IUseNerve*)this, mStateShellAttack, &sPunpunStateBattleVs4NrvShellAttack, "[state]\203\130\203\112\203\103\203\101\203\136\203\142\203\116" /* [state]スカイアタック */);
    void* statePressDown = operator new(16);
    if (statePressDown) {
        new (statePressDown) EnemyStateDownAction(mPunpun);
        field<s32>(statePressDown, 0x0) = (s32)data_003D05EC;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)statePressDown, &sPunpunStateBattleVs4NrvPressDown, "[state]\203\137\203\201\201\133\203\127:\223\245\202\334\202\352" /* [state]ダメージ:踏まれ */);
    void* stateHipDropDown = operator new(16);
    if (stateHipDropDown) {
        new (stateHipDropDown) EnemyStateDownAction(mPunpun);
        field<s32>(stateHipDropDown, 0x0) = (s32)data_003D05EC;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateHipDropDown, &sPunpunStateBattleVs4NrvHipDropDown, "[state]\203\137\203\201\201\133\203\127:\203\161\203\142\203\166\203\150\203\215\203\142\203\166" /* [state]ダメージ:ヒップドロップ */);
    void* stateFireBallDown = operator new(16);
    if (stateFireBallDown) {
        new (stateFireBallDown) EnemyStateDownAction(mPunpun);
        field<s32>(stateFireBallDown, 0x0) = (s32)data_003CFE4C;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateFireBallDown, &sPunpunStateBattleVs4NrvFireBallDown, "[state]\203\137\203\201\201\133\203\127:\203\164\203\100\203\103\203\101\203\173\201\133\203\213" /* [state]ダメージ:ファイアボール */);
    void* stateTailDown = operator new(16);
    if (stateTailDown) {
        new (stateTailDown) EnemyStateDownAction(mPunpun);
        field<s32>(stateTailDown, 0x0) = (s32)data_003CFE78;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateTailDown, &sPunpunStateBattleVs4NrvTailDown, "[state]\203\137\203\201\201\133\203\127:\202\265\202\301\202\333" /* [state]ダメージ:しっぽ */);
    void* stateAirDown = operator new(0x14);
    if (stateAirDown) {
        new (stateAirDown) EnemyStateAirDamage(mPunpun);
        field<s32>(stateAirDown, 0x0) = (s32)data_003D0D1C;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateAirDown, &sPunpunStateBattleVs4NrvAirDown, "[state]\203\137\203\201\201\133\203\127:\213\363\222\206\202\342\202\347\202\352" /* [state]ダメージ:空中やられ */);
    void* stateAirPressDown = operator new(0x14);
    if (stateAirPressDown) {
        new (stateAirPressDown) EnemyStateAirDamage(mPunpun);
        field<s32>(stateAirPressDown, 0x0) = (s32)data_003D1604;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateAirPressDown, &sPunpunStateBattleVs4NrvAirPressDown, "[state]\203\137\203\201\201\133\203\127:\213\363\222\206\223\245\202\334\202\352" /* [state]ダメージ:空中踏まれ */);
    void* stateAirDie = operator new(0x14);
    if (stateAirDie) {
        new (stateAirDie) EnemyStateAirDamage(mPunpun);
        field<s32>(stateAirDie, 0x0) = (s32)data_003D0A28;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateAirDie, &sPunpunStateBattleVs4NrvAirDie, "[state]\203\137\203\201\201\133\203\127:\213\363\222\206\202\306\202\307\202\337" /* [state]ダメージ:空中とどめ */);
    void* stateAirDiePressDown = operator new(0x14);
    if (stateAirDiePressDown) {
        new (stateAirDiePressDown) EnemyStateAirDamage(mPunpun);
        field<s32>(stateAirDiePressDown, 0x0) = (s32)data_003D148C;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateAirDiePressDown, &sPunpunStateBattleVs4NrvAirDiePressDown, "[state]\203\137\203\201\201\133\203\127:\213\363\222\206\202\323\202\334\202\352\202\306\202\307\202\337" /* [state]ダメージ:空中ふまれとどめ */);
}

bool PunpunStateBattleVs4::isDownInAir()
{
    if (!mIsDead || (!al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDie) && !al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAirDiePressDown))) return false;
    return true;
}

bool PunpunStateBattleVs4::isDownByTrample()
{
    s32 v2;
    if (mIsDead && al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvDiePressDown)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool PunpunStateBattleVs4::isLookAtPlayer()
{
    bool v = al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvAttack);
    if (!v) return v;
    return func_00216F6C();
}

bool PunpunStateBattleVs4::isDownByHipDrop()
{
    s32 v2;
    if (mIsDead && al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs4NrvDieHipDrop)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool PunpunStateShellAttack::isChangeShell()
{
    return al::isNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvChangeShell);
}

void PunpunStateBattleVs4NrvDie::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs4* host = (PunpunStateBattleVs4*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    host->kill();
}

void PunpunStateBattleVs4NrvShellAttack::executeOnEnd(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs4*)a1->mHost)->returnToDefaultCamera();
}

void PunpunStateBattleVs4NrvShellAttack::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs4*)a1->mHost)->updateShellAttack(&sPunpunStateBattleVs4NrvMove);
}

void PunpunStateBattleVs4NrvFireBallDown::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs4*)a1->mHost)->updateDamage(&sPunpunStateBattleVs4NrvShellAttack);
}

void PunpunStateBattleVs4NrvTailDown::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs4*)a1->mHost)->updateDamage(&sPunpunStateBattleVs4NrvShellAttack);
}

void PunpunStateBattleVs4NrvPressDown::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs4*)a1->mHost)->updateDamage(&sPunpunStateBattleVs4NrvShellAttack);
}

void PunpunStateBattleVs4NrvAirDie::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs4* host = (PunpunStateBattleVs4*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->kill();
}

void PunpunStateBattleVs4NrvDiePressDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs4* host = (PunpunStateBattleVs4*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    host->kill();
}

void PunpunStateBattleVs4NrvAirDown::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs4*)a1->mHost)->updateDamage(&sPunpunStateBattleVs4NrvShellAttack);
}

void PunpunStateBattleVs4NrvDieHipDrop::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs4* host = (PunpunStateBattleVs4*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    host->kill();
}

void PunpunStateBattleVs4NrvAttack::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(PunpunStateBattleVs4*)a1->mHost, &sPunpunStateBattleVs4NrvMove);
}

void PunpunStateBattleVs4NrvHipDropDown::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs4*)a1->mHost)->updateDamage(&sPunpunStateBattleVs4NrvShellAttack);
}

void PunpunStateBattleVs4NrvAirDiePressDown::execute(al::NerveKeeper* a1)
{
    PunpunStateBattleVs4* host = (PunpunStateBattleVs4*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->kill();
}

void PunpunStateBattleVs4NrvAirPressDown::execute(al::NerveKeeper* a1)
{
    ((PunpunStateBattleVs4*)a1->mHost)->updateDamage(&sPunpunStateBattleVs4NrvShellAttack);
}
