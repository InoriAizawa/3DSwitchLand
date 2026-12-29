#include "Boss/KoopaStateJumpParts.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaJumpKind.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateJump.hpp"
#include "Boss/KoopaStateJumpTarget.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/KoopaStateJumpNrvJump.hpp"
#include "Library/Nerve/KoopaStateJumpNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void KoopaStateJump::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateJumpNrvStart);
}

void KoopaStateJumpNrvJump::execute(al::NerveKeeper* a1)
{
    ((KoopaStateJump*)a1->mHost)->exeJump();
}

KoopaStateJump::KoopaStateJump(Koopa* koopa)
{
    mKoopa = koopa;
    mParam = NULL;
    mJumpStep = 0;
    mJumpKind = cKoopaJumpKind_Near;
    mJumpCount = 0;
    mPlayerTrans = *&sead::Vector3f::zero;
    mTurnDegree = 0.0f;
    mIsHighJump = false;
    void* p = operator new(0x28);
    if (p) {
        Koopa* koopa2 = mKoopa;
        void* p2 = p;
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(koopa2, "\211\223\213\227\227\243\220\355\203\127\203\203\203\223\203\166\203\164\203\214\201\133\203\200" /* 遠距離戦ジャンプフレーム */);
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(koopa2, "\213\337\213\227\227\243\220\355\203\127\203\203\203\223\203\166\203\164\203\214\201\133\203\200" /* 近距離戦ジャンプフレーム */);
        field<s32>(p2, 0x8) = (s32)al::getActorParamF32(koopa2, "\213\337\213\227\227\243\220\355\203\127\203\203\203\223\203\166\203\111\203\164\203\132\203\142\203\147" /* 近距離戦ジャンプオフセット */);
        field<s32>(p2, 0xC) = (s32)al::getActorParamS32(koopa2, "\211\361\202\350\215\236\202\335\203\127\203\203\203\223\203\166\203\164\203\214\201\133\203\200" /* 回り込みジャンプフレーム */);
        field<s32>(p2, 0x10) = (s32)al::getActorParamF32(koopa2, "\211\361\202\350\215\236\202\335\203\127\203\203\203\223\203\166\203\111\203\164\203\132\203\142\203\147" /* 回り込みジャンプオフセット */);
        field<s32>(p2, 0x14) = (s32)al::getActorParamS32(koopa2, "\223\245\202\335\220\330\202\350\203\164\203\214\201\133\203\200" /* 踏み切りフレーム */);
        field<s32>(p2, 0x18) = (s32)al::getActorParamF32(koopa2, "\203\136\201\133\203\223\212\160\223\170(\203\127\203\203\203\223\203\166\222\206)" /* ターン角度(ジャンプ中) */);
        field<s32>(p2, 0x20) = (s32)al::getActorParamS32(koopa2, "\214\204\202\360\214\251\202\271\202\351\203\127\203\203\203\223\203\166\211\361\220\224(\215\305\217\211\202\314\203\107\203\212\203\101)" /* 隙を見せるジャンプ回数(最初のエリア) */);
        p = p2;
        field<s32>(p2, 0x24) = (s32)al::getActorParamS32(koopa2, "\214\204\202\360\214\251\202\271\202\351\203\127\203\203\203\223\203\166\211\361\220\224(\216\143\202\350\202\314\203\107\203\212\203\101)" /* 隙を見せるジャンプ回数(残りのエリア) */);
    }
    mParam = (KoopaStateJumpParam*)p;
    initNerve(&sKoopaStateJumpNrvStart, 0);
}

void KoopaStateJumpNrvStart::execute(al::NerveKeeper* a1)
{
    KoopaStateJump* host = (KoopaStateJump*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) {
        bool v3 = al::isActionPlaying(host->mKoopa, "TailAttack");
        al::tryStartAction(host->mKoopa, v3 ? "JumpCancel" : "JumpNormal");
    }
    bool v7 = al::isGreaterEqualStep((al::IUseNerve*)host, *host->mParam->mTakeOffStep);
    if (!v7) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateJumpNrvJump);
}
