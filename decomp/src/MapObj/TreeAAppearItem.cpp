#include "MapObj/TreeAAppearItem.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearUtil.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/TreeA.hpp"
#include "MapObj/TreeAItemKind.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void rp::appearItemPoisonPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 poison = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPoison(actor);
    if (poison != 0) poison += 0x64;
    vcall<void>(poison, 0x8, (s32)&trans, (s32)&quat);
}

void rp::appearItemPatapataWingPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 patapataWing = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPatapataWing(actor);
    if (patapataWing != 0) patapataWing += 0x60;
    vcall<void>(patapataWing, 0x8, (s32)&trans, (s32)&quat);
}

void rp::appearItemKinokoSuperOrFireFlowerPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 kinokoSuper;
    if (!rp::isPlayerFigureMini()) {
        kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
        if (kinokoSuper == 0) goto L17;
    } else {
        kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (kinokoSuper == 0) goto L17;
    }
    kinokoSuper += 0x60;
L17:;
    vcall<void>(kinokoSuper, 0x8, (s32)&trans, (s32)&quat);
}

void rp::appearItemKinokoSuperOrBoomerangFlowerPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 kinokoSuper;
    if (!rp::isPlayerFigureMini()) {
        kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
        if (kinokoSuper == 0) goto L17;
    } else {
        kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (kinokoSuper == 0) goto L17;
    }
    kinokoSuper += 0x60;
L17:;
    vcall<void>(kinokoSuper, 0x8, (s32)&trans, (s32)&quat);
}

void TreeA::appearItem()
{
    sead::Vector3f appearPosWork;
    sead::Vector3f topPosWork;
    sead::Vector3f topOffset;
    sead::Quatf appearQuat;
    sead::Vector3f topPos;
    sead::Vector3f appearPos;
    sead::Vector3f upDir;
    sead::Vector3f itemOffset;
    sead::Vector3f frontDir;
    sead::Vector3f topOffsetWork;
    if (mItemKind != cTreeAItemKind_None && field<u8>(this, 0x5E) == 0) {
        itemOffset.x = 0.0f;
        itemOffset.y = 10.0f;
        itemOffset.z = 0.0f;
        al::calcUpDir(&upDir, this);
        al::calcFrontDir(&frontDir, this);
        al::makeQuatUpFront(&appearQuat, upDir, frontDir);
        s32 quarterTurnNum = unkAC;
        if (quarterTurnNum >= 1) al::rotateQuatYDirDegree(&appearQuat, appearQuat, (f32)quarterTurnNum * 90.0f);
        sead::Vector3f* actorTrans = &al::getTrans(this);
        topOffsetWork.setMul(upDir, 550.0f);
        topOffset = topOffsetWork;
        topPosWork.setAdd(*actorTrans, topOffset);
        topPos = topPosWork;
        appearPosWork.setAdd(topPos, itemOffset);
        appearPos = appearPosWork;
        switch (mItemKind + 2) {
        case 0:
            rp::appearItemPatapataWingPopUp(this, appearPos, appearQuat);
            break;
        case 3:
            rp::appearOneUpPopUpForward(this, appearPos, appearQuat);
            break;
        case 4:
            rp::appearItemKinokoSuperOrFireFlowerPopUp(this, appearPos, appearQuat);
            break;
        case 5:
            rp::appearItemKinokoSuperOrLeafPopUp(this, appearPos, appearQuat);
            break;
        case 6:
            rp::appearItemSuperStarPopUp(this, appearPos, appearQuat);
            break;
        case 7:
            rp::appearItemPoisonPopUp(this, appearPos, appearQuat);
            break;
        case 8:
            rp::appearItemKinokoSuperOrBoomerangFlowerPopUp(this, appearPos, appearQuat);
            break;
        case 1: case 2: default:
            return;
        }
        field<u8>(this, 0x5E) = 1;
        al::startHitReaction(this, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
}

void TreeAPlayerBinderNrvHandStandStart::execute(al::NerveKeeper* a1)
{
    f32 handStandHeight;
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mTree->appearItem();
        rp::startPuppetAction(host->mPuppet, sead::SafeString("TreeHandStandStart"));
    }
    if (!rp::isPuppetActionEnd(host->mPuppet)) {
        f32 animFrame = rp::getPuppetAnimFrame(host->mPuppet);
        handStandHeight = 510.0f + animFrame / rp::getPuppetAnimFrameMax(host->mPuppet) * 30.0f;
    } else {
        al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvHandStandWait);
        handStandHeight = 540.0f;
    }
    host->mHeight = handStandHeight;
}
