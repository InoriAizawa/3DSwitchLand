bool rp::tryUseStockItem()
{
    sead::Quatf itemQuat;
    sead::Vector3f itemPos;
    sead::Quatf playerQuat;
    sead::Vector3f downOffset;
    sead::Vector3f vector2;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemStockDirector);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x8);
    al::ISceneObj* director = iSceneObj;
    s32 v2 = field<u8>(field<s32>(iSceneObj, 0xC), 0x3C);
    if (v2 != 0) {
        StockItem stockItem = rp::getStockItem();
        if (stockItem == cStockItem_PatapataWing) {
            if (rp::isPlayerBind() || rp::isPlayerBlinkFigure() || func_002D1928() != 0 || rp::isPlayerPuppetActive()) {
                v2 = 0;
                return v2;
            }
            al::setNerve((al::LiveActor*)director, &sItemStockDirectorNrvConfirm);
        } else {
            rp::setPlaySessionStockItem(cStockItem_None);
            itemPos = *&sead::Vector3f::zero;
            rp::getPlayerLookAtPos(&itemPos);
            vector2.setMul(*rp::getPlayerUp(), -50.0f);
            downOffset = vector2;
            itemPos.setAdd(itemPos, downOffset);
            f32 x24 = sead::Quatf::unit.x;
            f32 s_00430504 = flt((s32)data_00430504);
            f32 x25 = data_00430508;
            playerQuat.w = flt((s32)data_0043050C);
            playerQuat.x = x24;
            playerQuat.y = s_00430504;
            playerQuat.z = x25;
            rp::calcPlayerQuat(&playerQuat);
            al::makeQuatUpFront(&itemQuat, sead::Vector3f::ey, *rp::getPlayerFront());
            if (stockItem == cStockItem_KinokoSuper) {
                rp::takeOutItemKinokoSuper((al::LiveActor*)director, itemPos, itemQuat);
            } else if (stockItem == cStockItem_FireFlower) {
                rp::takeOutItemFireFlower((al::LiveActor*)director, itemPos, itemQuat);
            } else if (stockItem == cStockItem_SuperLeaf) {
                rp::takeOutItemSuperLeaf((al::LiveActor*)director, itemPos, itemQuat);
            } else if (stockItem == cStockItem_SuperStar) {
                rp::takeOutItemSuperStar((al::LiveActor*)director, itemPos, itemQuat);
            } else if (stockItem == cStockItem_BoomerangFlower) {
                rp::takeOutItemBoomerangFlower((al::LiveActor*)director, itemPos, itemQuat);
            }
            al::IUseAudioKeeper* iUseAudioKeeper = (al::IUseAudioKeeper*)field<s32>(director, 0xC);
            if (iUseAudioKeeper) iUseAudioKeeper = (al::IUseAudioKeeper*)((u8*)iUseAudioKeeper + 0x4);
            al::startSeByName(iUseAudioKeeper, "SeSyItemGoOutOfStock");
        }
        return true;
    }
    return v2;
}
