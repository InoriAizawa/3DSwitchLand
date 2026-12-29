#include "Item/ItemAppearPopUpAbove.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemType.hpp"
#include "Item/KickKoura.hpp"
#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

bool al::isExistAction(al::LiveActor* actor, const char* actionName)
{
    bool isExist;
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActionAnimCtrl* animCtrl = actorActionKeeper->mAnimCtrl;
        if (animCtrl && animCtrl->isExistAction(actionName)) goto L2F;
    }
    if (!al::isSklAnimExist(actor, actionName) && !al::isMclAnimExist(actor, actionName) && !al::isMtpAnimExist(actor, actionName) && !al::isMtsAnimExist(actor, actionName) && !al::isMatAnimExist(actor, actionName)) {
        isExist = al::isVisAnimExist(actor, actionName);
        if (!isExist) return isExist;
    }
L2F:;
    isExist = true;
    return isExist;
}

void rp::appearItemPopUpAbove(ItemType itemType, al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    sead::Vector3f popDir;
    sead::Quatf itemQuat;
    sead::Vector3f* pop5Trans;
    sead::Vector3f* pop5Gravity;
    sead::Vector3f* pop5HighTrans;
    sead::Vector3f* pop5HighGravity;
    sead::Vector3f* pop10Trans;
    sead::Vector3f* pop10Gravity;
    sead::Vector3f* randomGravity;
    f32 popDirY;
    f32 popDirZ;
    al::ISceneObj* oneUpDirector;
    f32 quatY;
    f32 quatZ;
    f32 quatW;
    s32 leftOneUp;
    s32 rightOneUp;
    s32 assistItem;
    al::ISceneObj* superLeafDirector;
    al::ISceneObj* superLeafForceDirector;
    al::ISceneObj* coinDirector;
    al::ISceneObj* coin10Director;
    KickKoura* kickKoura;
    al::ISceneObj* coinInfinityDirector;
    CountUpCoin* countUpCoin;
    sead::Vector3f* popTrans;
    sead::Vector3f* popGravity;
    sead::Vector3f* pop3Trans;
    sead::Vector3f* pop3Gravity;
    switch (itemType) {
    case cItemType_Coin:
        coinDirector = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(coinDirector, 0x50) != 0) goto L3B;
        break;
    case cItemType_Coin10:
        coin10Director = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(coin10Director, 0x50) != 0) goto L3B;
        return;
    case cItemType_CoinInfinity:
        coinInfinityDirector = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(coinInfinityDirector, 0x50) != 0) goto L3B;
        break;
    case cItemType_PopCoin:
        popGravity = &al::getGravity(actor);
        popTrans = &al::getTrans(actor);
        (s32&)itemQuat.x = 1;
        rp::appearPopCoins(actor, *popTrans, *popGravity, trans, 0.7f, bits(itemQuat.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin3:
        pop3Gravity = &al::getGravity(actor);
        pop3Trans = &al::getTrans(actor);
        (s32&)itemQuat.x = 3;
        rp::appearPopCoins(actor, *pop3Trans, *pop3Gravity, trans, 0.7f, bits(itemQuat.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin5:
        pop5Gravity = &al::getGravity(actor);
        pop5Trans = &al::getTrans(actor);
        (s32&)itemQuat.x = 5;
        rp::appearPopCoins(actor, *pop5Trans, *pop5Gravity, trans, 0.7f, bits(itemQuat.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin5High:
        pop5HighGravity = &al::getGravity(actor);
        pop5HighTrans = &al::getTrans(actor);
        (s32&)itemQuat.x = 5;
        rp::appearPopCoins(actor, *pop5HighTrans, *pop5HighGravity, trans, 1.0f, bits(itemQuat.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin10:
        pop10Gravity = &al::getGravity(actor);
        pop10Trans = &al::getTrans(actor);
        (s32&)itemQuat.x = 0xA;
        rp::appearPopCoins(actor, *pop10Trans, *pop10Gravity, trans, 0.7f, bits(itemQuat.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoinRandom5:
        randomGravity = &al::getGravity(actor);
        popDirY = -randomGravity->y;
        popDirZ = -randomGravity->z;
        popDir.x = -randomGravity->x;
        popDir.y = popDirY;
        popDir.z = popDirZ;
        itemQuat.x = 0.0f;
        rp::appearPopCoinsRandom(actor, trans, popDir, 0xA, 0.5f, bits(itemQuat.x));
        return;
    case cItemType_OneUp:
        oneUpDirector = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(oneUpDirector, 0x52) == 0) {
            assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
            if (assistItem == 0) goto L1E2;
            goto LFB;
        }
        quatY = quat.y;
        quatZ = quat.z;
        quatW = quat.w;
        itemQuat.x = quat.x;
        itemQuat.y = quatY;
        itemQuat.z = quatZ;
        itemQuat.w = quatW;
        al::rotateQuatYDirDegree(&itemQuat, itemQuat, -30.0f);
        leftOneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (leftOneUp != 0) leftOneUp += 0x64;
        vcall<void>(leftOneUp, 0x8, (s32)&trans, (s32)&itemQuat);
        al::rotateQuatYDirDegree(&itemQuat, itemQuat, 60.0f);
        rightOneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (rightOneUp != 0) rightOneUp += 0x64;
        vcall<void>(rightOneUp, 0x8, (s32)&trans, (s32)&itemQuat);
        return;
    case cItemType_OneUpFast:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUpFast(actor);
        if (assistItem == 0) goto L1E2;
        goto LFB;
    case cItemType_KinokoSuper:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_KinokoSuperFast:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuperFast(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_FireFlower:
        if (!rp::isPlayerFigureMini()) {
            assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
            if (assistItem != 0) goto L115;
            goto L1E2;
        }
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_FireFlowerForce:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_SuperLeaf:
        if (rp::isPlayerFigureMini()) {
            assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
            if (assistItem == 0) goto L1E2;
            goto L115;
        }
        superLeafDirector = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(superLeafDirector, 0x51) == 0) {
            assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
            if (assistItem != 0) goto L115;
            goto L1E2;
        }
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_SuperLeafForce:
        superLeafForceDirector = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(superLeafForceDirector, 0x51) == 0) {
            assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
            if (assistItem != 0) goto L115;
            goto L1E2;
        }
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_SuperLeafNormal:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_SuperLeafSpecial:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_BoomerangFlower:
        if (!rp::isPlayerFigureMini()) {
            assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
            if (assistItem != 0) goto L115;
            goto L1E2;
        }
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_BoomerangFlowerForce:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_SuperStar:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperStar(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_Poison:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPoison(actor);
        if (assistItem == 0) goto L1E2;
        goto LFB;
    case cItemType_PoisonFast:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPoisonFast(actor);
        if (assistItem == 0) goto L1E2;
        goto LFB;
    case cItemType_PatapataWing:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPatapataWing(actor);
        if (assistItem == 0) goto L1E2;
        goto L115;
    case cItemType_AssistItem:
        assistItem = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getAssistItem(actor);
        if (assistItem != 0) goto L115;
        goto L1E2;
    case cItemType_KickKoura:
        kickKoura = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKickKoura(actor);
        al::updatePoseQuat(kickKoura, quat);
        al::setTrans(kickKoura, trans);
        kickKoura->appear();
        return;
    case cItemType_None: case cItemType_CoinRandom10: case cItemType_Propeller: default:
        break;
    }
    return;
L3B:;
    countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
    al::setTrans(countUpCoin, trans);
    al::resetPosition(countUpCoin);
    countUpCoin->appearCountUp(0);
    return;
LFB:;
    assistItem += 0x64;
    goto L1E2;
L115:;
    assistItem += 0x60;
L1E2:;
    vcall<void>(assistItem, 0xC, (s32)&trans, (s32)&quat);
}

void rp::appearItemCountUpCoin(al::LiveActor* actor, const sead::Vector3f& trans)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) == 0 || !((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainCountUpCoin(actor)) return;
    CountUpCoin* countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
    al::setTrans(countUpCoin, trans);
    al::resetPosition(countUpCoin);
    countUpCoin->appear();
}

void al::BgmPlayerBase::resume(s32 fadeFrames)
{
    resumeLinePlayer(fadeFrames);
}

void al::BgmPlayerBase::resumeLinePlayer(s32 fadeFrames)
{
    mLinePlayer->resume(fadeFrames);
    mIsPaused = false;
}
