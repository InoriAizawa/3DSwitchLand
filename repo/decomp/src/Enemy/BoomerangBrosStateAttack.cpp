#include "Enemy/BoomerangBrosStateAttack.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BoomerangBrosStateAttackNrvAttack.hpp"
#include "Library/Nerve/BoomerangBrosStateAttackNrvCatch.hpp"
#include "Library/Nerve/BoomerangBrosStateAttackNrvWaitReturn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void BoomerangBrosStateAttack::tryCatch(al::HitSensor* self, al::HitSensor* other)
{
    bool v = al::isNerve((al::LiveActor*)this, &sBoomerangBrosStateAttackNrvWaitReturn);
    if (v) {
        s32 i = 0;
        for (;;) {
            BrosWeaponHolder* boomerangHolder = mBoomerangHolder;
            al::LiveActor** weaponNum = (al::LiveActor**)boomerangHolder->mWeaponNum;
            al::LiveActor** p = weaponNum;
            s32 v3 = i;
            if ((s32)p <= v3) return;
            if ((u32)(s32)p > (u32)v3) weaponNum = boomerangHolder->mWeapons;
            al::LiveActor* liveActor = (u32)(s32)p > (u32)v3 ? weaponNum[i] : NULL;
            if (other->mParentActor == liveActor) break;
            i++;
        }
        BrosWeaponHolder* boomerangHolder2 = mBoomerangHolder;
        mCaughtBoomerang = (u32)boomerangHolder2->mWeaponNum > (u32)i ? boomerangHolder2->mWeapons[i] : NULL;
        al::setNerve((al::LiveActor*)this, &sBoomerangBrosStateAttackNrvCatch);
    }
}

void BoomerangBrosStateAttack::kill()
{
    mBoomerangHolder->killHeldWeapons();
    mCaughtBoomerang = NULL;
    mIsDead = true;
}

void BoomerangBrosStateAttack::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sBoomerangBrosStateAttackNrvAttack);
}

void BoomerangBrosStateAttackNrvAttack::execute(al::NerveKeeper* a1)
{
    ((BoomerangBrosStateAttack*)a1->mHost)->exeAttack();
}

BoomerangBrosStateAttack::BoomerangBrosStateAttack(al::LiveActor* actor, BrosWeaponHolder* boomerangHolder)
{
    mActor = actor;
    mParam = NULL;
    mBoomerangHolder = boomerangHolder;
    mCaughtBoomerang = NULL;
    initNerve(&sBoomerangBrosStateAttackNrvAttack, 0);
    void* p = operator new(0x1C);
    if (p) {
        al::LiveActor* actor2 = mActor;
        void* p2 = p;
        field<s32>(p2, 0x0) = (s32)al::getActorParamF32(actor2, "\203\165\201\133\203\201\203\211\203\223[\221\254\223\170]" /* ブーメラン[速度] */);
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(actor2, "\203\165\201\133\203\201\203\211\203\223[\212\324\212\165]" /* ブーメラン[間隔] */);
        field<s32>(p2, 0x8) = (s32)al::getActorParamS32(actor2, "\203\165\201\133\203\201\203\211\203\223[\203\212\203\212\201\133\203\130\203\130\203\145\203\142\203\166]" /* ブーメラン[リリースステップ] */);
        field<s32>(p2, 0xC) = (s32)al::getActorParamF32(actor2, "\203\166\203\214\203\103\203\204\201\133\202\360\214\374\202\255\211\361\223\135\221\254\223\170" /* プレイヤーを向く回転速度 */);
        field<s32>(p2, 0x10) = (s32)al::getActorParamF32(actor2, "\223\212\202\260\203\111\203\164\203\132\203\142\203\147[front]" /* 投げオフセット[front] */);
        field<s32>(p2, 0x14) = (s32)al::getActorParamF32(actor2, "\223\212\202\260\203\111\203\164\203\132\203\142\203\147[up]" /* 投げオフセット[up] */);
        p = p2;
        field<s32>(p2, 0x18) = (s32)al::getActorParamF32(actor2, "\223\212\202\260\203\111\203\164\203\132\203\142\203\147[side]" /* 投げオフセット[side] */);
    }
    mParam = (BoomerangBrosStateAttackParam*)p;
}

void BoomerangBrosStateAttackNrvCatch::execute(al::NerveKeeper* a1)
{
    BoomerangBrosStateAttack* host = (BoomerangBrosStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mActor, "Catch");
        al::LiveActor* caughtBoomerang = host->mCaughtBoomerang;
        if (caughtBoomerang) {
            al::tryStartAction(caughtBoomerang, "Catch");
            al::LiveActor* caughtBoomerang2 = host->mCaughtBoomerang;
            vcall<void>(caughtBoomerang2, 0x70);
        }
    }
    if (!al::isActionEnd(host->mActor)) return;
    al::LiveActor* caughtBoomerang3 = host->mCaughtBoomerang;
    if (caughtBoomerang3) {
        caughtBoomerang3->kill();
        host->mCaughtBoomerang = NULL;
    }
    if (!host->mBoomerangHolder->isExistThrownWeapon()) {
        host->kill();
        return;
    }
    al::setNerve((al::LiveActor*)host, &sBoomerangBrosStateAttackNrvWaitReturn);
}

void BoomerangBrosStateAttackNrvWaitReturn::execute(al::NerveKeeper* a1)
{
    BoomerangBrosStateAttack* host = (BoomerangBrosStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "AttackEnd");
    if (host->mBoomerangHolder->isExistThrownWeapon()) return;
    host->kill();
}
