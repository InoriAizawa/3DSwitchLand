#include "Boss/PunpunStateAttack.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrow.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowEnd.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowNext.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowSign.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void PunpunStateAttack::kill()
{
    s32 i = 0;
    for (;;) {
        sead::PtrArrayImpl* boomerangs = mBoomerangs;
        s32 v = boomerangs->mPtrNum;
        s32 v2 = i;
        if (v <= v2) break;
        void* p = (u32)v > (u32)v2 ? boomerangs->mPtrs[i] : NULL;
        if (field<s8>(p, 0x54) == 0) {
            s32 v3 = vcall<s32>(p, 0x68);
            if (v3 == 0) {
                vcall<void>(p, 0x14);
            } else {
                vcall<void>(p, 0x74);
            }
        }
        i++;
    }
    mCaughtBoomerang = NULL;
    mIsDead = true;
}

void PunpunStateAttack::appear()
{
    mIsDead = false;
    mThrowNum = 0;
    al::tryStartAction(mPunpun, "ThrowSign");
    sead::PtrArrayImpl* boomerangs = mBoomerangs;
    void* p = boomerangs->mPtrNum != 0 ? *boomerangs->mPtrs : NULL;
    vcall<void>(p, 0xC);
    al::tryStartAction((al::LiveActor*)p, "ThrowSign");
    al::tryStartAction(al::getShadow((al::LiveActor*)p, "Body"), "Wait");
    al::setNerve((al::LiveActor*)this, &sPunpunStateAttackNrvThrowSign);
}

void PunpunStateAttackNrvThrow::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f throwPos;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f throwDir;
    sead::Vector3f velocity;
    sead::Vector3f upDir;
    sead::Vector3f sideDir;
    sead::Vector3f vector;
    PunpunStateAttack* host = (PunpunStateAttack*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) {
        al::tryStartAction(host->mPunpun, "Throw");
        sead::PtrArrayImpl* boomerangs = host->mBoomerangs;
        s32 throwNum = host->mThrowNum;
        void* boomerang = (u32)boomerangs->mPtrNum > (u32)throwNum ? boomerangs->mPtrs[throwNum] : NULL;
        sead::Vector3f* vector3f = &rp::getPlayerTrans();
        vector.setSub(*vector3f, al::getTrans(host->mPunpun));
        f32 z = vector.z;
        throwDir.x = vector.x;
        throwDir.z = z;
        throwDir.y = 0.0f;
        bool v5 = al::normalizeOrZero(&throwDir);
        if (v5) al::calcFrontDir(&throwDir, host->mPunpun);
        al::updatePoseQuat((al::LiveActor*)boomerang, sead::Quatf::unit);
        al::calcUpDir(&upDir, host->mPunpun);
        al::calcSideDir(&sideDir, host->mPunpun);
        sead::Vector3f* vector3f2 = &al::getTrans(host->mPunpun);
        vector7.setMul(throwDir, *host->mParam->mThrowOffsetFront);
        vector2 = vector7;
        vector8.setAdd(*vector3f2, vector2);
        vector5 = vector8;
        vector9.setMul(upDir, *host->mParam->mThrowOffsetUp);
        vector4 = vector9;
        vector10.setAdd(vector5, vector4);
        vector6 = vector10;
        vector11.setMul(sideDir, *host->mParam->mThrowOffsetSide);
        vector3 = vector11;
        vector12.setAdd(vector6, vector3);
        throwPos = vector12;
        f32 boomerangSpeed = *host->mParam->mBoomerangSpeed;
        vector13.setMul(throwDir, boomerangSpeed);
        velocity = vector13;
        vcall<void>(boomerang, 0x64, (s32)&throwPos, (s32)&sead::Quatf::unit, (s32)&velocity, boomerangSpeed);
        host->mThrowNum++;
    }
    bool v16 = al::isActionEnd(host->mPunpun);
    if (!v16) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateAttackNrvThrowNext);
}

PunpunStateAttack::PunpunStateAttack(Punpun* punpun, sead::PtrArrayImpl* boomerangs)
{
    mPunpun = punpun;
    mParam = NULL;
    mBoomerangs = boomerangs;
    mCaughtBoomerang = NULL;
    mBoomerangNum = 0;
    mThrowNum = 0;
    initNerve(&sPunpunStateAttackNrvThrowSign, 0);
    mBoomerangNum = mBoomerangs->mPtrNum;
    void* p = operator new(0x18);
    if (p) {
        Punpun* punpun2 = mPunpun;
        void* p2 = p;
        field<s32>(p2, 0x0) = (s32)al::getActorParamF32(punpun2, "\203\165\201\133\203\201\203\211\203\223[\221\254\223\170]" /* ブーメラン[速度] */);
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(punpun2, "\203\165\201\133\203\201\203\211\203\223[\212\324\212\165]" /* ブーメラン[間隔] */);
        field<s32>(p2, 0x8) = (s32)al::getActorParamF32(punpun2, "\203\166\203\214\203\103\203\204\201\133\202\360\214\374\202\255\211\361\223\135\221\254\223\170" /* プレイヤーを向く回転速度 */);
        field<s32>(p2, 0xC) = (s32)al::getActorParamF32(punpun2, "\223\212\202\260\203\111\203\164\203\132\203\142\203\147[front]" /* 投げオフセット[front] */);
        field<s32>(p2, 0x10) = (s32)al::getActorParamF32(punpun2, "\223\212\202\260\203\111\203\164\203\132\203\142\203\147[up]" /* 投げオフセット[up] */);
        p = p2;
        field<s32>(p2, 0x14) = (s32)al::getActorParamF32(punpun2, "\223\212\202\260\203\111\203\164\203\132\203\142\203\147[side]" /* 投げオフセット[side] */);
    }
    mParam = (PunpunStateAttackParam*)p;
}

void rp::turnToPlayer(al::LiveActor* actor, f32 degree)
{
    sead::Vector3f* vector3f = &rp::getPlayerTrans();
    al::turnVecToTarget(actor, al::getFrontPtr(actor), *vector3f, degree);
}

void PunpunStateAttackNrvThrowSign::execute(al::NerveKeeper* a1)
{
    const char* actionName;
    PunpunStateAttack* host = (PunpunStateAttack*)a1->mHost;
    Punpun* punpun = (Punpun*)al::isFirstStep((al::IUseNerve*)host);
    if (punpun) {
        s32 throwNum = host->mThrowNum;
        if (throwNum > 0) {
            actionName = "ThrowSignSecond";
        } else if (throwNum < 0) {
            goto LA;
        }
        punpun = host->mPunpun;
    LA:;
        if (throwNum == 0) actionName = "ThrowSign";
        if (throwNum >= 0) {
            al::tryStartAction(punpun, actionName);
            sead::PtrArrayImpl* boomerangs = host->mBoomerangs;
            void* boomerang = (u32)boomerangs->mPtrNum > (u32)throwNum ? boomerangs->mPtrs[throwNum] : NULL;
            vcall<void>(boomerang, 0xC);
            al::tryStartAction((al::LiveActor*)boomerang, "ThrowSign");
            al::tryStartAction(al::getShadow((al::LiveActor*)boomerang, "Body"), "Wait");
        }
    }
    rp::turnToPlayer(host->mPunpun, *host->mParam->mTurnDegree);
    bool v12 = al::isActionEnd(host->mPunpun);
    if (!v12) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateAttackNrvThrow);
}

void PunpunStateAttackNrvThrowNext::execute(al::NerveKeeper* a1)
{
    al::setNerve((al::LiveActor*)(PunpunStateAttack*)a1->mHost, &sPunpunStateAttackNrvThrowEnd);
}
