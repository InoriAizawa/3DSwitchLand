#include "Boss/KoopaBattleVibration.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/Koopa.hpp"
#include "Boss/KoopaAttackKind.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaKillFires.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/KoopaSequence.hpp"
#include "Boss/KoopaSequenceLast.hpp"
#include "Boss/KoopaStateCreate.hpp"
#include "Boss/KoopaStateDash.hpp"
#include "Boss/KoopaStateDashAttack.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/KoopaStateEndDemo.hpp"
#include "Boss/KoopaStateFall.hpp"
#include "Boss/KoopaStateFireLong.hpp"
#include "Boss/KoopaStateFirePlayer.hpp"
#include "Boss/KoopaStateJumpHorizontal.hpp"
#include "Boss/KoopaStateJumpSuper.hpp"
#include "Boss/KoopaStateJumpVertical.hpp"
#include "Boss/KoopaStatePunch.hpp"
#include "Boss/KoopaStateReappear.hpp"
#include "Boss/KoopaStateThrowBarrel.hpp"
#include "Boss/KoopaStateThrowGorori.hpp"
#include "Boss/KoopaStateTurnJump.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvDash.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvDashAttack.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvDecide.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvDemoBlowDamage.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvDemoEnd.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvFall.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvFireLong.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvFireNear.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvFirePlayer.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvJumpHorizontal.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvJumpSuper.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvJumpVertical.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvPunch.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvReappear.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvTailAttack.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvThrow.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvThrowBarrel.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvTurn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Save/MysteryBoxSend.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

// The fires get bigger and faster when the last castle was already cleared.
void Koopa::strengthenFires()
{
    KoopaParts* parts = mParts;
    KoopaFires* fires = parts->mFires;
    KoopaFires* longFires = parts->mLongFires;
    fires->mScaleRate = 1.0f;
    fires->mSpeedRate = 2.0f;
    longFires->mScaleRate = 2.5f;
    longFires->mSpeedRate = 2.0f;
}

bool Koopa::endDashCamera()
{
    al::CameraTicket* dashCamera = mCameras->mDashCamera;
    if (!dashCamera || !al::isActiveCamera(dashCamera)) return false;
    al::endCamera(dashCamera);
    return true;
}

void Koopa::updateDashCamera()
{
    sead::Vector3f switchFront;
    sead::Vector3f fromPlayer;
    KoopaSwitch* lastSwitch = mParts->mLastSwitch;
    al::calcFrontDir(&switchFront, lastSwitch);
    KoopaMovePoint* currentPoint = mMovePointKeeper->getCurrentPoint();
    if (currentPoint->mAttackKind == cKoopaAttackKind_Dash) {
        sead::Vector3f* vector3f = &al::getTrans(lastSwitch);
        fromPlayer.setSub(*vector3f, rp::getPlayerPos());
        if (switchFront.x * fromPlayer.x + switchFront.y * fromPlayer.y + switchFront.z * fromPlayer.z > 400.0f) {
            al::CameraTicket* dashCamera2 = mCameras->mDashCamera;
            if (!dashCamera2 || al::isActiveCamera(dashCamera2)) return;
            al::startCamera(dashCamera2);
            return;
        }
    }
    al::CameraTicket* dashCamera = mCameras->mDashCamera;
    if (dashCamera) {
        if (al::isActiveCamera(dashCamera)) al::endCamera(dashCamera);
    }
}

bool Koopa::hitCollisionPartsAround()
{
    sead::Vector3f center;
    al::calcLocalOffsetTrans(&center, this, sKoopaHitCheckOffset);
    al::CollisionPartsFilterBase* collisionPartsFilterBase = NULL;
    if (al::checkStrikeSphere_002673A8(center, collisionPartsFilterBase, (al::TriangleFilterBase*)collisionPartsFilterBase, 400.0f) != 0) {
        u32 hitNum = al::getStrikeSphereInfoNum();
        for (s32 i = 0; i < (s32)hitNum; i++) {
            al::SphereHitInfo* sphereHitInfo = al::getStrikeSphereInfo(i);
            if (al::getConnectedSensor(*sphereHitInfo)) {
                al::HitSensor* hitSensor = al::getHitSensor(this, "Body0");
                collisionPartsFilterBase = (al::CollisionPartsFilterBase*)((s32)collisionPartsFilterBase | al::sendMsg53(al::getConnectedSensor(*sphereHitInfo), hitSensor));
            }
        }
    }
    return (s32)collisionPartsFilterBase;
}

bool KoopaSequenceLast::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return false;
}

void KoopaSequenceLast::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) return;
    al::sendMsg42(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void KoopaSequenceLast::control()
{
    bool v5;
    if (!al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFirePlayer) && !al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFireNear) && !al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFireLong) && !al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDecide)) {
        v5 = al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvJumpHorizontal);
        if (!v5) goto L1C;
    }
    v5 = mKoopa->canLookAtPlayer();
L1C:;
    mKoopa->setLookAtPlayer(v5);
    if ((al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFirePlayer) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFireLong) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDash)) && mKoopa->isLastSwitchPressed()) {
        mIsUseDashCamera = false;
        mKoopa->endDashCamera();
        mKoopa->killFires();
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDemoEnd);
    }
    if (!mIsBlown && (al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvTurn) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFirePlayer) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvFireNear) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvTailAttack)) && mKoopa->isSwitchPressed()) {
        mIsUseBattleCamera = false;
        mIsBlown = true;
        mKoopa->endBattleCamera();
        mKoopa->killFires();
        al::setNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDemoBlowDamage);
    }
    if (!al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDemoBlowDamage) && !al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDemoEnd)) mVibration->update(mKoopa);
    if (al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDash) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDashAttack) || al::isNerve((al::LiveActor*)this, &sKoopaSequenceLastNrvDemoEnd)) mKoopa->hitCollisionPartsAround();
    if (mIsUseBattleCamera) {
        mKoopa->updateBattleCamera();
        return;
    }
    if (!mIsUseDashCamera) return;
    mKoopa->updateDashCamera();
}

void KoopaSequenceLastNrvDecide::execute(al::NerveKeeper* a1)
{
    ((KoopaSequenceLast*)a1->mHost)->exeDecide();
}

KoopaSequenceLast::KoopaSequenceLast(Koopa* koopa, const al::ActorInitInfo& info)
    : KoopaSequence("\203\116\203\142\203\160\215\305\217\111\220\355\203\126\201\133\203\120\203\223\203\130" /* クッパ最終戦シーケンス */, koopa)
{
    mIsUseBattleCamera = false;
    mIsUseDashCamera = false;
    mIsBlown = false;
    mVibration = NULL;
    initNerve(&sKoopaSequenceLastNrvFall, 0x11);
    KoopaStateFall* stateFall = new KoopaStateFall(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateFall, &sKoopaSequenceLastNrvFall, "\227\216\211\272" /* 落下 */);
    KoopaStateTurnJump* stateTurn = new KoopaStateTurnJump(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateTurn, &sKoopaSequenceLastNrvTurn, "\203\136\201\133\203\223" /* ターン */);
    KoopaStateJumpHorizontal* stateJumpHorizontal = new KoopaStateJumpHorizontal(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateJumpHorizontal, &sKoopaSequenceLastNrvJumpHorizontal, "\203\127\203\203\203\223\203\166(\220\205\225\275)" /* ジャンプ(水平) */);
    KoopaStateJumpSuper* stateJumpSuper = new KoopaStateJumpSuper(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateJumpSuper, &sKoopaSequenceLastNrvJumpSuper, "\203\127\203\203\203\223\203\166(\203\130\201\133\203\160\201\133)" /* ジャンプ(スーパー) */);
    KoopaStateJumpVertical* stateJumpVertical = new KoopaStateJumpVertical(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateJumpVertical, &sKoopaSequenceLastNrvJumpVertical, "\203\127\203\203\203\223\203\166(\220\202\222\274)" /* ジャンプ(垂直) */);
    KoopaStateFirePlayer* stateFirePlayer = new KoopaStateFirePlayer(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateFirePlayer, &sKoopaSequenceLastNrvFirePlayer, "\211\212\224\255\216\313(\203\166\203\214\203\103\203\204\201\133)" /* 炎発射(プレイヤー) */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateFireNear(mKoopa), &sKoopaSequenceLastNrvFireNear, "\211\212\224\255\216\313(\213\337\213\227\227\243)" /* 炎発射(近距離) */);
    KoopaStateFireLong* stateFireLong = new KoopaStateFireLong(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateFireLong, &sKoopaSequenceLastNrvFireLong, "\211\212\224\255\216\313(\211\223\213\227\227\243)" /* 炎発射(遠距離) */);
    al::initNerveState((al::IUseNerve*)this, rp::createKoopaStateTailAttack(mKoopa), &sKoopaSequenceLastNrvTailAttack, "\202\265\202\301\202\333\215\125\214\202" /* しっぽ攻撃 */);
    KoopaStatePunch* statePunch = new KoopaStatePunch(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)statePunch, &sKoopaSequenceLastNrvPunch, "\203\160\203\223\203\140" /* パンチ */);
    KoopaStateThrowGorori* stateThrow = new KoopaStateThrowGorori(mKoopa, info);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateThrow, &sKoopaSequenceLastNrvThrow, "\223\212\202\260" /* 投げ */);
    KoopaStateThrowBarrel* stateThrowBarrel = new KoopaStateThrowBarrel(mKoopa, info);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateThrowBarrel, &sKoopaSequenceLastNrvThrowBarrel, "\222\115\223\212\202\260" /* 樽投げ */);
    KoopaStateDash* stateDash = new KoopaStateDash(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateDash, &sKoopaSequenceLastNrvDash, "\203\137\203\142\203\126\203\205" /* ダッシュ */);
    KoopaStateDashAttack* stateDashAttack = new KoopaStateDashAttack(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateDashAttack, &sKoopaSequenceLastNrvDashAttack, "\203\137\203\142\203\126\203\205\215\125\214\202" /* ダッシュ攻撃 */);
    KoopaStateDemoBlowDamage* stateDemoBlowDamage = new KoopaStateDemoBlowDamage(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateDemoBlowDamage, &sKoopaSequenceLastNrvDemoBlowDamage, "\220\201\202\253\224\362\202\321\203\137\203\201\201\133\203\127\203\146\203\202" /* 吹き飛びダメージデモ */);
    KoopaStateReappear* stateReappear = new KoopaStateReappear(mKoopa);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateReappear, &sKoopaSequenceLastNrvReappear, "\215\304\223\157\217\352" /* 再登場 */);
    KoopaStateEndDemo* stateDemoEnd = new KoopaStateEndDemo(mKoopa, info);
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateDemoEnd, &sKoopaSequenceLastNrvDemoEnd, "\217\111\227\271\203\146\203\202" /* 終了デモ */);
    mVibration = new KoopaBattleVibration(mKoopa);
    mKoopa->prepareBattle();
    if (rp::isLastCastleCleared()) mKoopa->strengthenFires();
    al::showModel(mKoopa);
}

void KoopaBattleVibration::update(al::LiveActor* koopa)
{
    f32 x;
    f32 y;
    s32 step = mStep + 1;
    mStep = step;
    s32 v2 = (s32)(((s64)0x4B542805 * step) >> 32);
    if (step + (((v2 >> 8) - (v2 >> 0x1F)) * (-0x1B3) << 1) == 0) {
        sead::Vector3f* vector3f = al::getSceneCameraPos();
        x = vector3f->x;
        y = vector3f->y;
        mDebrisTrans.z = vector3f->z;
        mDebrisTrans.x = x;
        mDebrisTrans.y = y;
        al::startHitReaction(koopa, "\221\345\220\125\223\256" /* 大振動 */);
        return;
    }
    s32 v5 = (s32)((join(0, step) + (s64)(s32)(s32)0xA80A80A9 * step) >> 32);
    if (step + (((v5 >> 8) - (v5 >> 0x1F)) * (-0xC3) << 1) != 0) return;
    sead::Vector3f* vector3f2 = al::getSceneCameraPos();
    f32 x6 = vector3f2->x;
    f32 y2 = vector3f2->y;
    mSmallDebrisTrans.z = vector3f2->z;
    mSmallDebrisTrans.x = x6;
    mSmallDebrisTrans.y = y2;
    al::startHitReaction(koopa, "\217\254\220\125\223\256" /* 小振動 */);
}

KoopaBattleVibration::KoopaBattleVibration(al::LiveActor* koopa)
{
    mStep = 0;
    mDebrisTrans = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mSmallDebrisTrans.z = sead::Vector3f::zero.z;
    mSmallDebrisTrans.x = x;
    mSmallDebrisTrans.y = y;
    al::setEffectFollowPosPtr(koopa ? &((al::IUseEffectKeeper&)*koopa) : NULL, "VibrationDebris", &mDebrisTrans);
    al::setEffectFollowPosPtr(koopa ? &((al::IUseEffectKeeper&)*koopa) : NULL, "VibrationDebrisS", &mSmallDebrisTrans);
}

bool Koopa::isLastSwitchPressed()
{
    return mParts->mLastSwitch->isPressed();
}

void KoopaSequenceLastNrvDash::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLast* host = (KoopaSequenceLast*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mIsUseDashCamera = true;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->mKoopa->resetFireRate();
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvTurn);
        return;
    }
    if (!host->mKoopa->isPlayerInDashWidth() || !host->mKoopa->isPlayerOnDashPath()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvFireLong);
        return;
    }
    if (!host->mKoopa->isPlayerInDashAttackRange()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvDash);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvDashAttack);
}

void KoopaSequenceLastNrvTurn::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvPunch::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvThrow::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvTailAttack::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvThrowBarrel::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvDemoBlowDamage::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvReappear);
}

void KoopaSequenceLastNrvDemoEnd::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLast* host = (KoopaSequenceLast*)a1->mHost;
    if (al::isStep((al::IUseNerve*)host, 0x14)) rp::stopBgm(0xA);
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->kill();
}

void KoopaSequenceLastNrvFireLong::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvFireNear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvReappear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvJumpSuper::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvDashAttack::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDash);
}

void KoopaSequenceLastNrvFirePlayer::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}

void KoopaSequenceLastNrvJumpHorizontal::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLast* host = (KoopaSequenceLast*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvTurn);
        return;
    }
    if (!host->mKoopa->isPlayerInTailRange()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvFireNear);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvTailAttack);
}

void KoopaSequenceLastNrvJumpVertical::execute(al::NerveKeeper* a1)
{
    KoopaSequenceLast* host = (KoopaSequenceLast*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!host->mKoopa->isPlayerInFront()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvTurn);
        return;
    }
    if (host->mKoopa->isThrowPoint()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvThrow);
        return;
    }
    if (host->mKoopa->isThrowBarrelPoint()) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvThrowBarrel);
        return;
    }
    if (!host->mIsBlown) {
        al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvFirePlayer);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sKoopaSequenceLastNrvFireLong);
}
