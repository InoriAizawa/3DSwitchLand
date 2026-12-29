#include "Boss/KoopaStateHipDrop.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaMoveTrans.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateHipDropNrvDrop.hpp"
#include "Library/Nerve/KoopaStateHipDropNrvLand.hpp"
#include "Library/Nerve/KoopaStateHipDropNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void Koopa::turnToPlayerFromMovePoint(f32 degree)
{
    sead::Vector3f vector;
    sead::Vector3f dir;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    vector.setSub(*vector3f, mMovePointKeeper->mEndTrans);
    dir = vector;
    if (!al::normalizeOrZero(&dir)) rp::turnToDirDegree(this, dir, degree);
}

void KoopaStateHipDrop::updateJump()
{
    s32 jumpStep = mJumpStep + 1;
    mJumpStep = jumpStep;
    f32 rate = (f32)jumpStep / (f32)*mParam->mLandStep;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    Koopa* koopa = mKoopa;
    sead::Vector3f* vector3f = al::getTransPtr(koopa);
    rp::calcKoopaMoveTrans(vector3f, koopa, rate, *mParam->mJumpHeight);
    mKoopa->turnToPlayerFromMovePoint(*mParam->mTurnDegree);
}

void KoopaStateHipDrop::selectMovePoint()
{
    s32 b44[13];
    s32 playerAreaId_ = mKoopa->getPlayerAreaId();
    s32 pointAreaId = mKoopa->getMovePointAreaId();
    rp::calcDirToKoopaSwitch((sead::Vector3f*)((s32)b44 + 16), mKoopa);
    if (playerAreaId_ != -1 && playerAreaId_ != pointAreaId) {
        sead::Vector3f* vector3f2 = &rp::getPlayerPos();
        ((sead::Vector3f*)((s32)b44 + 0x28))->setMul(*(sead::Vector3f*)((s32)b44 + 16), *mParam->mGoAroundDistance);
        copy<3>((void*)((s32)b44 + 4), (void*)((s32)b44 + 0x28));
        ((sead::Vector3f*)((s32)b44 + 0x28))->setAdd(*vector3f2, *(sead::Vector3f*)((s32)b44 + 4));
        copy<3>((void*)((s32)b44 + 0x1C), (void*)((s32)b44 + 0x28));
        mKoopa->selectMovePointNormal(*(sead::Vector3f*)((s32)b44 + 0x1C), playerAreaId_);
        return;
    }
    sead::Vector3f* vector3f3 = &rp::getPlayerPos();
    ((sead::Vector3f*)((s32)b44 + 0x28))->setMul(*(sead::Vector3f*)((s32)b44 + 16), *mParam->mPredictDistance);
    copy<3>(b44, (void*)((s32)b44 + 0x28));
    ((sead::Vector3f*)((s32)b44 + 0x28))->setAdd(*vector3f3, *(sead::Vector3f*)b44);
    copy<3>((void*)((s32)b44 + 0x1C), (void*)((s32)b44 + 0x28));
    mKoopa->selectMovePointOther(*(sead::Vector3f*)((s32)b44 + 0x1C), playerAreaId_);
}

void KoopaStateHipDrop::appear()
{
    mJumpStep = 0;
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateHipDropNrvStart);
}

KoopaStateHipDrop::KoopaStateHipDrop(Koopa* koopa)
{
    mKoopa = koopa;
    mParam = NULL;
    mJumpStep = 0;
    void* param = operator new(32);
    if (param) {
        Koopa* koopa2 = mKoopa;
        void* p2 = param;
        field<s32>(p2, 0x0) = (s32)al::getActorParamF32(koopa2, "\203\161\203\142\203\166\203\150\203\215\203\142\203\166Y\203\111\203\164\203\132\203\142\203\147" /* ヒップドロップYオフセット */);
        field<s32>(p2, 0x4) = (s32)al::getActorParamF32(koopa2, "\203\161\203\142\203\166\203\150\203\215\203\142\203\166\220\346\223\307\202\335\213\227\227\243" /* ヒップドロップ先読み距離 */);
        field<s32>(p2, 0x8) = (s32)al::getActorParamF32(koopa2, "\211\361\202\350\215\236\202\335\203\127\203\203\203\223\203\166\203\111\203\164\203\132\203\142\203\147" /* 回り込みジャンプオフセット */);
        field<s32>(p2, 0xC) = (s32)al::getActorParamF32(koopa2, "\203\136\201\133\203\223\212\160\223\170(\203\127\203\203\203\223\203\166\222\206)" /* ターン角度(ジャンプ中) */);
        field<s32>(p2, 0x10) = (s32)al::getActorParamS32(koopa2, "\203\161\203\142\203\166\203\150\203\215\203\142\203\166\227\243\227\244\203\164\203\214\201\133\203\200" /* ヒップドロップ離陸フレーム */);
        field<s32>(p2, 0x14) = (s32)al::getActorParamS32(koopa2, "\203\161\203\142\203\166\203\150\203\215\203\142\203\166\222\205\222\156\203\164\203\214\201\133\203\200" /* ヒップドロップ着地フレーム */);
        field<s32>(p2, 0x18) = (s32)al::getActorParamS32(koopa2, "\203\161\203\142\203\166\203\150\203\215\203\142\203\166\222\205\222\156\220\125\223\256\203\164\203\214\201\133\203\200" /* ヒップドロップ着地振動フレーム */);
        param = p2;
        field<s32>(p2, 0x1C) = (s32)al::getActorParamS32(koopa2, "\203\161\203\142\203\166\203\150\203\215\203\142\203\166\203\162\201\133\203\200\220\125\223\256\203\164\203\214\201\133\203\200" /* ヒップドロップビーム振動フレーム */);
    }
    mParam = (KoopaStateHipDropParam*)param;
    initNerve(&sKoopaStateHipDropNrvStart, 0);
}

void KoopaStateHipDropNrvLand::execute(al::NerveKeeper* a1)
{
    KoopaStateHipDrop* host = (KoopaStateHipDrop*)a1->mHost;
    if (al::isStep((al::IUseNerve*)host, *host->mParam->mLandVibrationStep)) al::startHitReaction(host->mKoopa, "\222\205\222\156[\203\161\203\142\203\166\203\150\203\215\203\142\203\166]" /* 着地[ヒップドロップ] */);
    if (al::isStep((al::IUseNerve*)host, *host->mParam->mBeamVibrationStep)) {
        host->mKoopa->shootBeam();
        al::startHitReaction(host->mKoopa, "\203\162\201\133\203\200[\203\161\203\142\203\166\203\150\203\215\203\142\203\166]" /* ビーム[ヒップドロップ] */);
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}

void KoopaStateHipDropNrvDrop::execute(al::NerveKeeper* a1)
{
    KoopaStateHipDrop* host = (KoopaStateHipDrop*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "HipDrop");
    host->updateJump();
    if (host->mJumpStep < *host->mParam->mLandStep) return;
    al::tryStartAction(host->mKoopa, "HipDropLand");
    al::setNerve((al::LiveActor*)host, &sKoopaStateHipDropNrvLand);
}

void KoopaStateHipDropNrvStart::execute(al::NerveKeeper* a1)
{
    KoopaStateHipDrop* host = (KoopaStateHipDrop*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) {
        bool isTailAttack = al::isActionPlaying(host->mKoopa, "TailAttack");
        al::tryStartAction(host->mKoopa, isTailAttack ? "HipDropStartCancel" : "HipDropStartNormal");
    }
    bool v7 = al::isStep((al::IUseNerve*)host, *host->mParam->mTakeoffStep);
    if (v7) host->selectMovePoint();
    bool v11 = al::isGreaterEqualStep((al::IUseNerve*)host, *host->mParam->mTakeoffStep);
    if (v11) host->updateJump();
    bool v15 = al::isActionEnd(host->mKoopa);
    if (!v15) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateHipDropNrvDrop);
}
