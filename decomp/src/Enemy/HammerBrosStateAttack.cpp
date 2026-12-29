#include "Enemy/HammerBrosStateAttack.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAttack.hpp"
#include "Library/Nerve/HammerBrosStateAttackParam.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Raw.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void HammerBrosStateAttack::kill()
{
    mHammerHolder->killHeldWeapons();
    al::LiveActor* actor = mActor;
    if (!mIsInvalidClipping) {
        al::validateClipping(actor);
    } else {
        al::invalidateClipping(actor);
    }
    mIsDead = true;
}

void HammerBrosStateAttack::appear()
{
    mIsDead = false;
    mIsInvalidClipping = mActor->mFlags.mIsInvalidClipping;
    al::invalidateClipping(mActor);
    al::setNerve((al::LiveActor*)this, &sHammerBrosStateAttackNrvAttack);
}

void HammerBrosStateAttackNrvAttack::execute(al::NerveKeeper* a1)
{
    ((HammerBrosStateAttack*)a1->mHost)->exeAttack();
}

HammerBrosStateAttack::HammerBrosStateAttack(al::LiveActor* actor, BrosWeaponHolder* hammerHolder)
{
    mActor = actor;
    mParam = NULL;
    mHammerHolder = hammerHolder;
    mIsInvalidClipping = false;
    initNerve(&sHammerBrosStateAttackNrvAttack, 0);
    void* param = operator new(16);
    if (param) {
        al::LiveActor* actor2 = mActor;
        void* p2 = param;
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(actor2, "\203\156\203\223\203\175\201\133[\212\324\212\165]" /* ハンマー[間隔] */);
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(actor2, "\203\156\203\223\203\175\201\133[\203\212\203\212\201\133\203\130\203\130\203\145\203\142\203\166]" /* ハンマー[リリースステップ] */);
        field<s32>(p2, 0x8) = (s32)al::getActorParamF32(actor2, "\203\166\203\214\203\103\203\204\201\133\202\360\214\374\202\255\211\361\223\135\221\254\223\170" /* プレイヤーを向く回転速度 */);
        param = p2;
        field<s32>(p2, 0xC) = (s32)al::getActorParamS32(actor2, "\215\125\214\202\217\111\227\271\227\135\211\103\216\236\212\324" /* 攻撃終了余韻時間 */);
    }
    mParam = (HammerBrosStateAttackParam*)param;
}
