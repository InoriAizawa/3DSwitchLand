#include "Boss/PunpunStateShellAttackParts.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunMovePoint.hpp"
#include "Boss/PunpunStateBattle.hpp"
#include "Boss/PunpunStateMove.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParam.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Memory/CourseSelectResourceHeap.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvChangeShell.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void PunpunStateShellAttackNrvChangeShell::execute(al::NerveKeeper* a1)
{
    ((PunpunStateShellAttack*)a1->mHost)->exeChangeShell();
}

void PunpunStateShellAttack::initPoints(const al::ActorInitInfo& info)
{
    s32 b20;
    s32 z;
    s32 pointNum = al::calcLinkChildNum(info);
    if (pointNum <= 0) {
        ((sead::PtrArrayImpl*)&mPoints)->setBuffer(1, operator new[](4));
        void* startPoint = operator new(32);
        sead::Vector3f* trans = &al::getTrans(mPunpun);
        s32 y = bits(trans->y);
        s32 x21 = bits(trans->x);
        field<s32>(startPoint, 0x8) = bits(trans->z);
        field<s32>(startPoint, 0x4) = y;
        field<s32>(startPoint, 0x0) = x21;
        sead::Quatf* quat = &al::getQuat(mPunpun);
        s32 x26 = bits(quat->x);
        s32 y2 = bits(quat->y);
        z = bits(quat->z);
        field<s32>(startPoint, 0x18) = bits(quat->w);
        field<s32>(startPoint, 0xC) = x26;
        field<s32>(startPoint, 0x10) = y2;
        field<s32>(startPoint, 0x14) = z;
        field<u8>(startPoint, 0x1C) = 1;
        mPoints.pushBack((PunpunMovePoint*)startPoint);
        return;
    }
    ((sead::PtrArrayImpl*)&mPoints)->setBuffer(pointNum, operator new[](pointNum << 2));
    s32 i = 0;
    do {
        al::ByamlIter byamlIter;
        al::getLinksInfoByIndex(&byamlIter, info, i);
        void* point = operator new(32);
        al::getLinksTransAndQuat((sead::Vector3f*)point, (sead::Quatf*)((u8*)point + 0xC), info, i);
        b20 = -1;
        al::tryGetArg1(&b20, byamlIter);
        field<u8>(point, 0x1C) = b20 == -1 ? 1 : 0;
        mPoints.pushBack((PunpunMovePoint*)point);
        i++;
    } while (i < pointNum);
    mCurrentPoint = mPoints.ptrs();
}

void PunpunStateBattle::enableAllPoints()
{
    mStateMove->enableAllPoints();
    PunpunStateShellAttack* stateShellAttack = mStateShellAttack;
    PunpunMovePoint** pointIter = stateShellAttack->mPoints.ptrs();
    while (pointIter != &stateShellAttack->mPoints.ptrs()[stateShellAttack->mPoints.mPtrNum]) {
        PunpunMovePoint* point = *pointIter;
        pointIter = &pointIter[1];
        point->mIsEnable = true;
    }
}

void PunpunStateShellAttack::kill()
{
    mIsDead = true;
    al::setNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvChangeShell);
}

void PunpunStateShellAttack::appear()
{
    mIsDead = false;
    al::invalidateHitSensors(mPunpun);
    mAttackNum = 0;
    al::setNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvChangeShell);
}

void PunpunStateShellAttack::control()
{
    s32 trampleInvalidTimer = mTrampleInvalidTimer;
    mTrampleInvalidTimer = trampleInvalidTimer > 0 ? trampleInvalidTimer - 1 : 0;
}

PunpunStateShellAttack::PunpunStateShellAttack(Punpun* punpun, const al::ActorInitInfo& info, bool isUsePoints)
{
    mPunpun = punpun;
    mParam = NULL;
    mPoints.mPtrNum = 0;
    mPoints.mPtrNumMax = 0;
    mPoints.ptrs() = NULL;
    mCurrentPoint = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mStartTrans.x = sead::Vector3f::zero.x;
    mStartTrans.y = y;
    mAttackNum = 0;
    mStartTrans.z = z;
    f32 z2 = sead::Vector3f::zero.z;
    copy<2>(&mTarget, (void*)&sead::Vector3f::zero);
    mTarget.z = z2;
    mIsUsePoints = isUsePoints;
    mJumpStep = 0;
    mTrampleInvalidTimer = 0;
    initNerve(&sPunpunStateShellAttackNrvChangeShell, 0);
    al::PartsModel* shellModel = al::createPartsModel(punpun, info, "PunpunShell", "PunpunShell", NULL);
    mShell = shellModel;
    al::invalidateClipping(shellModel);
    al::PartsModel* shell = mShell;
    shell->makeActorDead();
    void* param = operator new(0x2C);
    if (param) {
        void* p2 = param;
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(punpun, "[\203\130\203\112\203\103\203\101\203\136\203\142\203\116]\215\125\214\202\211\361\220\224" /* [スカイアタック]攻撃回数 */);
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(punpun, "[\203\130\203\112\203\103\203\101\203\136\203\142\203\116]\214\270\221\254\216\236\212\324" /* [スカイアタック]減速時間 */);
        field<s32>(p2, 0x8) = (s32)al::getActorParamF32(punpun, "[\203\130\203\112\203\103\203\101\203\136\203\142\203\116]\215\202\202\263" /* [スカイアタック]高さ */);
        field<s32>(p2, 0xC) = (s32)al::getActorParamF32(punpun, "[\203\130\203\112\203\103\203\101\203\136\203\142\203\116]\217\343\217\270\221\254\223\170" /* [スカイアタック]上昇速度 */);
        field<s32>(p2, 0x10) = (s32)al::getActorParamF32(punpun, "[\203\130\203\112\203\103\203\136\203\142\203\116]\203\136\201\133\203\121\203\142\203\147\202\326\210\332\223\256\202\267\202\351\221\254\223\170" /* [スカイタック]ターゲットへ移動する速度 */);
        field<s32>(p2, 0x14) = (s32)al::getActorParamS32(punpun, "[\203\130\203\112\203\103\203\136\203\142\203\116]\203\136\201\133\203\121\203\142\203\147\217\343\213\363\202\305\202\314\221\322\213\100\216\236\212\324" /* [スカイタック]ターゲット上空での待機時間 */);
        field<s32>(p2, 0x18) = (s32)al::getActorParamF32(punpun, "[\203\130\203\112\203\103\203\101\203\136\203\142\203\116]\227\216\211\272\221\254\223\170" /* [スカイアタック]落下速度 */);
        field<s32>(p2, 0x1C) = (s32)al::getActorParamF32(punpun, "[\203\130\203\112\203\103\203\136\203\142\203\116]\227\216\211\272\217\144\227\315" /* [スカイタック]落下重力 */);
        field<s32>(p2, 0x20) = (s32)al::getActorParamF32(punpun, "[\203\130\203\112\203\103\203\136\203\142\203\116]\227\216\211\272\213\363\213\103\222\357\215\122" /* [スカイタック]落下空気抵抗 */);
        field<s32>(p2, 0x24) = (s32)al::getActorParamS32(punpun, "[\203\130\203\112\203\103\203\136\203\142\203\116]\222\205\222\156\214\343\221\322\213\100\216\236\212\324" /* [スカイタック]着地後待機時間 */);
        param = p2;
        field<s32>(p2, 0x28) = (s32)al::getActorParamF32(punpun, "[\203\130\203\112\203\103\203\136\203\142\203\116]\203\130\203\163\203\223\211\361\223\135\221\254\223\170" /* [スカイタック]スピン回転速度 */);
    }
    bool isUsePoints2 = mIsUsePoints;
    mParam = (PunpunStateShellAttackParam*)param;
    if (isUsePoints2) initPoints(info);
}
