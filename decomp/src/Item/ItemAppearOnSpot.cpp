#include "Item/ItemAppearOnSpot.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/ItemDirectorGet.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemType.hpp"
#include "Item/KickKoura.hpp"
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

void rp::appearItemOnSpot(ItemType itemType, al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    sead::Vector3f workVec;
    sead::Quatf workQuat;
    sead::Vector3f* popTrans3;
    sead::Vector3f* popGravity3;
    sead::Vector3f* popTrans5;
    sead::Vector3f* popGravity5;
    sead::Vector3f* popTransHigh;
    sead::Vector3f* popGravityHigh;
    sead::Vector3f* popTrans10;
    sead::Vector3f* popGravity10;
    sead::Vector3f* randomGravity;
    f32 randomUpY;
    f32 randomUpZ;
    al::ISceneObj* itemDirector4;
    s32 firstOneUp;
    s32 secondOneUp;
    s32 item;
    al::ISceneObj* itemDirector5;
    al::ISceneObj* itemDirector6;
    al::ISceneObj* itemDirector;
    s32 superStar;
    al::ISceneObj* itemDirector2;
    KickKoura* kickKoura;
    sead::Vector3f* gravity;
    f32 upY;
    f32 upZ;
    al::ISceneObj* itemDirector3;
    CountUpCoin* countUpCoin;
    sead::Vector3f* popTrans;
    sead::Vector3f* popGravity;
    switch (itemType) {
    case cItemType_Coin:
        itemDirector = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(itemDirector, 0x50) != 0) goto L4F;
        break;
    case cItemType_Coin10:
        itemDirector2 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(itemDirector2, 0x50) != 0) goto L4F;
        return;
    case cItemType_CoinRandom10:
        gravity = &al::getGravity(actor);
        upY = -gravity->y;
        upZ = -gravity->z;
        workVec.x = -gravity->x;
        workVec.y = upY;
        workVec.z = upZ;
        rp::appearPopCoinsRandomVelocity(actor, trans, workVec, 1, 37.5f, 0.9f);
        return;
    case cItemType_CoinInfinity:
        itemDirector3 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(itemDirector3, 0x50) != 0) goto L4F;
        break;
    case cItemType_PopCoin:
        popGravity = &al::getGravity(actor);
        popTrans = &al::getTrans(actor);
        rp::appearPopCoins(actor, *popTrans, *popGravity, trans, 0.7f, 1, (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin3:
        popGravity3 = &al::getGravity(actor);
        popTrans3 = &al::getTrans(actor);
        rp::appearPopCoins(actor, *popTrans3, *popGravity3, trans, 0.7f, 3, (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin5:
        popGravity5 = &al::getGravity(actor);
        popTrans5 = &al::getTrans(actor);
        rp::appearPopCoins(actor, *popTrans5, *popGravity5, trans, 0.7f, 5, (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin5High:
        popGravityHigh = &al::getGravity(actor);
        popTransHigh = &al::getTrans(actor);
        rp::appearPopCoins(actor, *popTransHigh, *popGravityHigh, trans, 1.0f, 5, (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin10:
        popGravity10 = &al::getGravity(actor);
        popTrans10 = &al::getTrans(actor);
        rp::appearPopCoins(actor, *popTrans10, *popGravity10, trans, 0.7f, 0xA, (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoinRandom5:
        randomGravity = &al::getGravity(actor);
        randomUpY = -randomGravity->y;
        randomUpZ = -randomGravity->z;
        workVec.x = -randomGravity->x;
        workVec.y = randomUpY;
        workVec.z = randomUpZ;
        rp::appearPopCoinsRandomVelocity(actor, trans, workVec, 5, 37.5f, 0.9f);
        return;
    case cItemType_OneUp:
        itemDirector4 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(itemDirector4, 0x52) == 0) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
            if (item == 0) goto L1FB;
            goto L113;
        }
        workQuat = quat;
        al::rotateQuatYDirDegree(&workQuat, workQuat, -30.0f);
        firstOneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (firstOneUp != 0) firstOneUp += 0x64;
        vcall<void>(firstOneUp, 0x0, (s32)&trans, (s32)&workQuat);
        al::rotateQuatYDirDegree(&workQuat, workQuat, 60.0f);
        secondOneUp = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (secondOneUp != 0) secondOneUp += 0x64;
        vcall<void>(secondOneUp, 0x0, (s32)&trans, (s32)&workQuat);
        return;
    case cItemType_OneUpFast:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUpFast(actor);
        if (item == 0) goto L1FB;
        goto L113;
    case cItemType_KinokoSuper:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_KinokoSuperFast:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuperFast(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_FireFlower:
        if (!rp::isPlayerFigureMini()) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
            if (item != 0) goto L128;
            goto L1FB;
        }
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_FireFlowerForce:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_SuperLeaf:
        if (rp::isPlayerFigureMini()) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
            if (item == 0) goto L1FB;
            goto L128;
        }
        itemDirector5 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(itemDirector5, 0x51) == 0) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
            if (item != 0) goto L128;
            goto L1FB;
        }
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_SuperLeafForce:
        itemDirector6 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(itemDirector6, 0x51) == 0) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
            if (item != 0) goto L128;
            goto L1FB;
        }
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_SuperLeafNormal:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_SuperLeafSpecial:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_BoomerangFlower:
        if (!rp::isPlayerFigureMini()) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
            if (item != 0) goto L128;
            goto L1FB;
        }
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_BoomerangFlowerForce:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_SuperStar:
        superStar = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperStar(actor);
        if (superStar != 0) superStar += 0x60;
        vcall<void>(superStar, 0x8, (s32)&trans, (s32)&quat);
        return;
    case cItemType_Poison:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPoison(actor);
        if (item == 0) goto L1FB;
        goto L113;
    case cItemType_PoisonFast:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPoisonFast(actor);
        if (item == 0) goto L1FB;
        goto L113;
    case cItemType_PatapataWing:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPatapataWing(actor);
        if (item == 0) goto L1FB;
        goto L128;
    case cItemType_AssistItem:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getAssistItem(actor);
        if (item != 0) goto L128;
        goto L1FB;
    case cItemType_KickKoura:
        kickKoura = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKickKoura(actor);
        al::updatePoseQuat(kickKoura, quat);
        al::setTrans(kickKoura, trans);
        kickKoura->appear();
        return;
    case cItemType_None: case cItemType_Propeller: default:
        break;
    }
    return;
L4F:;
    countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
    al::setTrans(countUpCoin, trans);
    al::resetPosition(countUpCoin);
    countUpCoin->appearCountUp(0);
    return;
L113:;
    item += 0x64;
    goto L1FB;
L128:;
    item += 0x60;
L1FB:;
    vcall<void>(item, 0x0, (s32)&trans, (s32)&quat);
}
