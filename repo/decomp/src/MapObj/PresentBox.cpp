#include "MapObj/PresentBox.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearUtil.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemType.hpp"
#include "Item/KickKoura.hpp"
#include "Layout/BalloonMiiIconParts.hpp"
#include "Layout/GuideMiiPresent.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PresentBoxNrvOpen.hpp"
#include "Library/Nerve/PresentBoxNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/ObjectDataByml.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/SafeString.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "Save/CourseCleared.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Save/PlaySessionBonus.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern const char* sPresentBoxColorNames[6];

// The items fly out side by side, 45 degrees apart.
void PresentBox::appearItems()
{
    sead::Vector3f vector3;
    sead::Vector3f itemTrans;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Quatf itemQuat;
    sead::Vector3f frontDir;
    rp::takeKinopioHousePresent();
    rp::addPresentBoxOpenNum();
    s32 itemNum = mItemNum;
    s32 i = 0;
    if (itemNum > 0) {
        do {
            al::rotateQuatYDirDegree(&itemQuat, al::getQuat(this), ((f32)itemNum - 1.0f) * 45.0f * -0.5f + 45.0f * (f32)i);
            al::calcFrontDirByQuat(&frontDir, itemQuat);
            vector.setMul(frontDir, 75.0f);
            vector2 = vector;
            vector3.setAdd(al::getTrans(this), vector2);
            f32 y = vector3.y;
            f32 z = vector3.z;
            itemTrans.x = vector3.x;
            itemTrans.y = y;
            itemTrans.z = z;
            rp::appearItem(mItemTypes[i], this, itemTrans, itemQuat);
            i++;
        } while (mItemNum > i);
    }
    al::startHitReaction(this, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
}

void PresentBox::endClipped()
{
    al::LiveActor::endClipped();
    GuideMiiPresent* miiIcon = mMiiIcon;
    if (!miiIcon) return;
    miiIcon->appear();
}

bool PresentBox::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if ((!al::isMsgUpperPunch(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !rp::isMsgHipDrop5Or8(msg) && !rp::isMsgPlayerTailAttackBelow(msg, other, self, 0.0f)) || !al::isNerve(this, &sPresentBoxNrvWait)) return false;
    rp::startHitReactionBlowHitByMsg(msg, this, other, self);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    al::invalidateClipping(this);
    al::invalidateCollisionParts(this);
    al::setNerve(this, &sPresentBoxNrvOpen);
    return true;
}

// Goes up in rank for each list whose number of meetings is reached, then takes the next set of items of that list.
void PresentBox::initItems(const al::ActorInitInfo& info)
{
    s32 boxIter[2];
    s32 needMetNum[2];
    s32 itemName[2];
    if (!rp::getKinopioHousePresent()->hasPresent()) {
        ItemType itemType = rp::findItemTypeByObjectName(info, "PresentBox");
        mItemNum = 1;
        void* p = operator new[](4);
        mItemTypes = (ItemType*)p;
        field<s32>(p, 0x0) = itemType;
        mBoxRank = 0;
    } else {
        void* p2 = operator new(0x50);
        void* p3 = p2;
        if (p3) {
            sead::Vector3f* vector3f = &al::getTrans(this);
            KinopioHousePresentData* kinopioHousePresentData = rp::getKinopioHousePresent();
            new (p3) GuideMiiPresent(*info.mLayoutInitInfo, (nw::gfx::TextureMapperSetupTable*)kinopioHousePresentData->mMii, *vector3f);
            p2 = p3;
        }
        mMiiIcon = (GuideMiiPresent*)p2;
        ((GuideMiiPresent*)p2)->setOffset(sPresentBoxMiiIconOffset);
        mMiiIcon->setFadeRate(1.0f);
        al::ByamlIter tableIter(al::getObjectDataByml("PresentBox", "ItemList"));
        s32 size = tableIter.getSize();
        s32 i = 0;
        if (size > 0) {
            for (;;) {
                new (((al::ByamlIter*)boxIter)) al::ByamlIter();
                tableIter.tryGetIterByIndex(((al::ByamlIter*)boxIter), i);
                mBoxRank++;
                field<s32>(needMetNum, 0x0) = 0;
                ((al::ByamlIter*)boxIter)->tryGetIntByKey((s32*)needMetNum, "MiiCount");
                if (field<s32>(needMetNum, 0x0) <= -1) break;
                KinopioHousePresentData* kinopioHousePresentData2 = rp::getKinopioHousePresent();
                if (kinopioHousePresentData2->mMetCount <= field<s32>(needMetNum, 0x0)) break;
                i++;
                if (size <= i) goto L87;
            }
            al::ByamlIter itemListsIter;
            ((al::ByamlIter*)boxIter)->tryGetIterByKey(&itemListsIter, "ItemList");
            s32 itemListNum = itemListsIter.getSize();
            al::ByamlIter itemListIter;
            itemListsIter.tryGetIterByIndex(&itemListIter, rp::getPresentBoxItemListIndex(itemListNum));
            s32 size4 = itemListIter.getSize();
            mItemNum = size4;
            mItemTypes = (ItemType*)operator new[](size4 << 2);
            for (s32 j = 0; mItemNum > j; j++) {
                field<s32>(itemName, 0x0) = 0x1216B8;
                itemListIter.tryGetStringByIndex((const char**)itemName, j);
                mItemTypes[j] = rp::findItemType((const char*)field<s32>(itemName, 0x0));
            }
        }
    }
L87:;
    s32 itemNum = mItemNum;
    s32 oneUpNum = 0;
    if (itemNum > 0) {
        ItemType* itemTypes = mItemTypes;
        do {
            ItemType itemTypes2 = *itemTypes;
            itemTypes = &itemTypes[1];
            if (itemTypes2 == cItemType_OneUp) oneUpNum++;
            itemNum--;
        } while (itemNum != 0);
        if (oneUpNum > 0) rp::initItemOneUp(this, info, oneUpNum);
    }
    for (s32 m = 0; mItemNum > m; m++) {
        ItemType itemTypes3 = mItemTypes[m];
        if (itemTypes3 != cItemType_OneUp) rp::initItem(this, info, itemTypes3);
    }
}

void PresentBox::startClipped()
{
    al::LiveActor::startClipped();
    GuideMiiPresent* miiIcon = mMiiIcon;
    if (!miiIcon) return;
    miiIcon->kill();
}

void PresentBox::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "PresentBox", NULL);
    al::initNerve(this, &sPresentBoxNrvWait, 0);
    initItems(info);
    al::startMclAnimAndSetFrameAndStop(this, "Color", (f32)mBoxRank);
    makeActorAppeared();
}

PresentBox::PresentBox(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mMiiIcon = NULL;
    mItemTypes = NULL;
    mItemNum = 0;
    mBoxRank = 0;
}

void rp::addPresentBoxOpenNum()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    GameDataCommon* commonData = gameDataHolder->mCommonData;
    commonData->mPresentBoxOpenNum = (s32)commonData->mPresentBoxOpenNum + 1;
}

void MetMiiList::addMetCount(s32 index)
{
    s32 entry = (s32)((u8*)this + index * 3 + getCurrentFileIndex());
    u8 metFlags = field<u8>(entry, 0x8);
    f32 metNum = (f32)(u32)((metFlags & 0x7F) + 1);
    if (!(metNum < 127.0f)) metNum = 127.0f;
    field<u8>(entry, 0x8) = metFlags & 128 | (u8)toUInt(metNum) & ~128 | 128;
}

void GuideMiiPresent::setFadeRate(f32 rate)
{
    al::startFreezeLayoutAnim(this, "Fade", (1.0f - al::normalize(rate, 0.0f, 1.0f)) * 10.0f);
}

void GuideMiiPresent::setOffset(const sead::Vector3f& offset)
{
    f32 x = offset.x;
    f32 y = offset.y;
    mOffset.z = offset.z;
    mOffset.x = x;
    mOffset.y = y;
}

// The sets of items take turns, box by box.
s32 rp::getPresentBoxItemListIndex(s32 listNum)
{
    if (listNum <= 1) return 0;
    GameDataHolder* gameDataHolder = getGameDataHolder();
    return gameDataHolder->mCommonData->mPresentBoxOpenNum % (u32)listNum;
}

void rp::takeKinopioHousePresent()
{
    PlaySession* playSession = getPlaySession();
    s32 courseIndex = playSession->mCourseIndex;
    KinopioHousePresentData* kinopioHousePresent = getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(courseIndex);
    kinopioHousePresent->setTaken();
    PlaySession* playSession2 = getPlaySession();
    s32 courseIndex2 = playSession2->mCourseIndex;
    getGameDataHolder()->getCurrentFile()->setCourseCleared(courseIndex2);
    if (!kinopioHousePresent->hasPresent()) return;
    s32 v5 = kinopioHousePresent->mMetMiiIndex;
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mCommonData->mMetMiiList->addMetCount(v5);
}

void KinopioHousePresentData::setTaken()
{
    mIsTaken = true;
}

// The object's name is the prefix with the item's name behind it.
ItemType rp::findItemTypeByObjectName(const al::ActorInitInfo& info, const char* prefix)
{
    s32 objectName[2];
    s32 string[3];
    field<s32>(objectName, 0x0) = 0;
    al::tryGetObjectName((const char**)objectName, info);
    ItemType itemType = (ItemType)field<s32>(objectName, 0x0);
    if (itemType != cItemType_None) {
        u32 prefixLength = strlen(prefix);
        if (prefixLength > strlen((const char*)field<s32>(objectName, 0x0))) {
            itemType = cItemType_None;
        } else {
            u32 v7 = strlen(prefix);
            sead::constructSafeString(((sead::SafeString*)string), (const char*)(field<s32>(objectName, 0x0) + v7));
            itemType = rp::findItemType(((sead::SafeString*)string)->cstr());
        }
    }
    return itemType;
}

void rp::appearItem(ItemType itemType, al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    sead::Vector3f vector;
    sead::Quatf quatf;
    sead::Vector3f* vector3f5;
    sead::Vector3f* vector3f6;
    sead::Vector3f* vector3f7;
    sead::Vector3f* vector3f8;
    sead::Vector3f* vector3f9;
    sead::Vector3f* vector3f10;
    sead::Vector3f* vector3f11;
    f32 x53;
    f32 x54;
    al::ISceneObj* iSceneObj4;
    f32 y;
    f32 z;
    f32 w;
    s32 oneUp2;
    s32 oneUp4;
    s32 kinokoSuper;
    s32 item;
    al::ISceneObj* iSceneObj5;
    al::ISceneObj* iSceneObj;
    KickKoura* kickKoura;
    al::ISceneObj* iSceneObj2;
    al::ISceneObj* iSceneObj3;
    CountUpCoin* countUpCoin;
    sead::Vector3f* vector3f;
    sead::Vector3f* vector3f2;
    sead::Vector3f* vector3f3;
    sead::Vector3f* vector3f4;
    switch (itemType) {
    case cItemType_Coin:
        iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj, 0x50) != 0) goto L3C;
        break;
    case cItemType_Coin10:
        iSceneObj2 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj2, 0x50) != 0) goto L3C;
        return;
    case cItemType_CoinInfinity:
        iSceneObj3 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj3, 0x50) != 0) goto L3C;
        break;
    case cItemType_PopCoin:
        vector3f = &al::getGravity(actor);
        vector3f2 = &al::getTrans(actor);
        (s32&)quatf.x = 1;
        rp::appearPopCoins(actor, *vector3f2, *vector3f, trans, 0.7f, bits(quatf.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin3:
        vector3f3 = &al::getGravity(actor);
        vector3f4 = &al::getTrans(actor);
        (s32&)quatf.x = 3;
        rp::appearPopCoins(actor, *vector3f4, *vector3f3, trans, 0.7f, bits(quatf.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin5:
        vector3f5 = &al::getGravity(actor);
        vector3f6 = &al::getTrans(actor);
        (s32&)quatf.x = 5;
        rp::appearPopCoins(actor, *vector3f6, *vector3f5, trans, 0.7f, bits(quatf.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin5High:
        vector3f7 = &al::getGravity(actor);
        vector3f8 = &al::getTrans(actor);
        (s32&)quatf.x = 5;
        rp::appearPopCoins(actor, *vector3f8, *vector3f7, trans, 1.0f, bits(quatf.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoin10:
        vector3f9 = &al::getGravity(actor);
        vector3f10 = &al::getTrans(actor);
        (s32&)quatf.x = 0xA;
        rp::appearPopCoins(actor, *vector3f10, *vector3f9, trans, 0.7f, bits(quatf.x), (sead::Quatf*)&quat);
        return;
    case cItemType_PopCoinRandom5:
        vector3f11 = &al::getGravity(actor);
        x53 = -vector3f11->y;
        x54 = -vector3f11->z;
        vector.x = -vector3f11->x;
        vector.y = x53;
        vector.z = x54;
        quatf.x = 0.0f;
        rp::appearPopCoinsRandom(actor, trans, vector, 0xA, 0.9f, bits(quatf.x));
        return;
    case cItemType_OneUp:
        iSceneObj4 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj4, 0x52) == 0) {
            kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
            if (kinokoSuper == 0) goto L101;
            kinokoSuper += 0x64;
            goto L101;
        }
        y = quat.y;
        z = quat.z;
        w = quat.w;
        quatf.x = quat.x;
        quatf.y = y;
        quatf.z = z;
        quatf.w = w;
        al::rotateQuatYDirDegree(&quatf, quatf, -30.0f);
        oneUp2 = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (oneUp2 != 0) oneUp2 += 0x64;
        vcall<void>(oneUp2, 0x10, (s32)&trans, (s32)&quatf);
        al::rotateQuatYDirDegree(&quatf, quatf, 60.0f);
        oneUp4 = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUp(actor);
        if (oneUp4 != 0) oneUp4 += 0x64;
        vcall<void>(oneUp4, 0x10, (s32)&trans, (s32)&quatf);
        return;
    case cItemType_OneUpFast:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getOneUpFast(actor);
        if (item == 0) goto L1B2;
        goto LF8;
    case cItemType_KinokoSuper:
        kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (kinokoSuper == 0) goto L101;
        kinokoSuper += 0x60;
        goto L101;
    case cItemType_KinokoSuperFast:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuperFast(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_FireFlower:
        if (!rp::isPlayerFigureMini()) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
            if (item != 0) goto L116;
            goto L1B2;
        }
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_FireFlowerForce:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_SuperLeaf:
        rp::appearItemKinokoSuperOrLeafPopUp(actor, trans, quat);
        return;
    case cItemType_SuperLeafForce:
        iSceneObj5 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj5, 0x51) == 0) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
            if (item != 0) goto L116;
            goto L1B2;
        }
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_SuperLeafNormal:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_SuperLeafSpecial:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_BoomerangFlower:
        if (!rp::isPlayerFigureMini()) {
            item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
            if (item != 0) goto L116;
            goto L1B2;
        }
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_BoomerangFlowerForce:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_SuperStar:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperStar(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_Poison:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPoison(actor);
        if (item == 0) goto L1B2;
        goto LF8;
    case cItemType_PoisonFast:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPoisonFast(actor);
        if (item == 0) goto L1B2;
        goto LF8;
    case cItemType_PatapataWing:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPatapataWing(actor);
        if (item == 0) goto L1B2;
        goto L116;
    case cItemType_AssistItem:
        item = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getAssistItem(actor);
        if (item != 0) goto L116;
        goto L1B2;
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
L3C:;
    countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
    al::setTrans(countUpCoin, trans);
    al::resetPosition(countUpCoin);
    countUpCoin->appearCountUp(0);
    return;
L101:;
    vcall<void>(kinokoSuper, 0x10, (s32)&trans, (s32)&quat);
    return;
LF8:;
    item += 0x64;
    goto L1B2;
L116:;
    item += 0x60;
L1B2:;
    vcall<void>(item, 0x8, (s32)&trans, (s32)&quat);
}

void PresentBoxNrvOpen::execute(al::NerveKeeper* a1)
{
    PresentBox* host = (PresentBox*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::FormatFixedSafeString<32> string("Open%s", sPresentBoxColorNames[host->mBoxRank]);
        al::tryStartAction(host, string.cstr());
        host->appearItems();
        GuideMiiPresent* miiIcon = host->mMiiIcon;
        if (miiIcon) miiIcon->kill();
    }
    if (!al::isActionEnd(host)) return;
    al::startHitReactionEnd(host);
    host->kill();
}

void PresentBoxNrvWait::execute(al::NerveKeeper* a1)
{
    PresentBox* host = (PresentBox*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateClipping(host);
        sead::FormatFixedSafeString<32> string("Wait%s", sPresentBoxColorNames[host->mBoxRank]);
        al::tryStartAction(host, string.cstr());
    }
}
