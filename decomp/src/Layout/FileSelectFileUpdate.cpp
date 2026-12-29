#include "Layout/FileSelectFileUpdate.hpp"

#include "Boss/SphereHitInfo.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/Collider.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectFileState.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/PaneWorldText.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Collision/CollidedCeiling.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WindowConfirmNrvCancel.hpp"
#include "Library/Nerve/WindowConfirmNrvDecide.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include "Util/FloorCodeUtil.hpp"

extern const char* sStarEffectNames[5];

bool WindowConfirm::isCanceled()
{
    return al::isNerve((al::LiveActor*)this, &sWindowConfirmNrvCancel);
}

MetMiiList* getMetMiiList()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    return gameDataHolder->mCommonData->mMetMiiList;
}

bool WindowConfirm::isDecided()
{
    return al::isNerve((al::LiveActor*)this, &sWindowConfirmNrvDecide);
}

void FileSelectFile::updateView()
{
    s32 text[36];
    s32 courseId[2];
    s32 isEnableStarEffect;
    sead::SafeString* seName;
    al::IUseAudioKeeper* seUser;
    FileSelectFileState state = mState;
    mIsEnableInfo = true;
    FileSelectMenu* menu = mMenu;
    s32 fileIndex = mFileIndex;
    const char* animName = NULL;
    switch (state) {
    case cFileSelectFileState_New:
        animName = "NewWait";
        mIsEnableInfo = false;
        goto L41;
    case cFileSelectFileState_Play:
        animName = "PlayWait";
        goto L41;
    case cFileSelectFileState_CopyOverNew:
        al::startPaneGroupAnim(menu, sFileButtonPaneNames[fileIndex], "NewWait", 0);
        mIsEnableInfo = false;
        new (((sead::FormatFixedSafeString<128>*)text)) sead::SafeString("SeSyFileMenuCopyAnim");
        seUser = (al::IUseAudioKeeper*)(void*)mMenu;
        animName = "NewFile";
        seName = ((sead::FormatFixedSafeString<128>*)text);
        if (!seUser) goto L29;
        break;
    case cFileSelectFileState_CopyOverPlay:
        al::startPaneGroupAnim(menu, sFileButtonPaneNames[fileIndex], "PlayWait", 0);
        mIsEnableInfo = false;
        new (((sead::FormatFixedSafeString<128>*)text)) sead::SafeString("SeSyFileMenuCopyAnim");
        seUser = (al::IUseAudioKeeper*)(void*)mMenu;
        animName = "NewFile";
        seName = ((sead::FormatFixedSafeString<128>*)text);
        if (!seUser) goto L29;
        break;
    case cFileSelectFileState_CopySource:
        animName = "CopyWait";
        goto L47;
    case cFileSelectFileState_Disable:
        animName = "Disable";
        goto L41;
    default:
        if (1 == 0) goto L47;
        goto L41;
    }
    seUser = (al::IUseAudioKeeper*)((u8*)seUser + 0x4);
L29:;
    al::startSeByName(seUser, *seName);
    goto L41;
L47:;
    rp::disableButton(menu->mFileButtons, fileIndex);
    goto L49;
L41:;
    rp::enableButton(mMenu->mFileButtons, mFileIndex);
L49:;
    if (animName) {
        al::startPaneGroupAnim(mMenu, sFileButtonPaneNames[mFileIndex], animName, 0);
        rp::getButton(mMenu->mInfoButtons, mFileIndex + 3)->setWaitAnim(animName);
        rp::getButton(mMenu->mFileButtons, mFileIndex)->setWaitAnim(animName);
    }
    updateInfoButton();
    FileSelectFileState newState = mState;
    if (newState != cFileSelectFileState_New && newState != cFileSelectFileState_CopyOverNew) {
        new (courseId) CourseId(mGameDataFile->mCourseIndex);
        new (((sead::FormatFixedSafeString<128>*)text)) sead::FormatFixedSafeString<128>("TxtWorld%d", mFileIndex + 1);
        const char* worldPaneName = ((sead::FormatFixedSafeString<128>*)text)->cstr();
        rp::setPaneWorldText(mMenu, worldPaneName, *(CourseId*)courseId);
    }
    setStarNum(mGameDataFile->calcStarNum());
    s32 starNum = mGameDataFile->calcStarNum();
    if (mState == cFileSelectFileState_Play && starNum >= 1 && mGameDataFile->isAssistBlockUnused()) {
        isEnableStarEffect = 1;
    } else {
        isEnableStarEffect = 0;
    }
    mIsEnableStarEffect = isEnableStarEffect;
}

void FileSelectFile::updateMiiTexture()
{
    cfl::StoreData* mii = mGameDataFile->mMii;
    al::MiiSystem* miiSystem = getMiiSystem();
    if (miiSystem->mIconDrawer) {
        if (mii) {
            u8 firstByte = field<u8>(mii, 0x0);
            s32 byteIndex = 0;
            while (firstByte == 0) {
                byteIndex += 2;
                if (byteIndex >= 0x60) goto L1A;
            }
            al::MiiSystem* drawMiiSystem = getMiiSystem();
            drawMiiSystem->mIconDrawer->drawStoreData(mii, mMiiTexture, 0);
            goto L20;
        }
    L1A:;
        al::MiiSystem* defaultMiiSystem = getMiiSystem();
        defaultMiiSystem->mIconDrawer->drawDefault(mFileIndex, mMiiTexture);
    }
L20:;
    sead::FormatFixedSafeString<16> paneName("PicMii%d", mFileIndex + 1);
    al::setPaneMiiTexture(mMenu, paneName.mStringTop, mMiiTexture->mBuffer);
    sead::FormatFixedSafeString<16> shadowPaneName("ShaMii%d", mFileIndex + 1);
    al::setPaneMiiTexture(mMenu, shadowPaneName.mStringTop, mMiiTexture->mBuffer);
}

// Leaves the file's time of saving as it is; for copying and deleting files.
void rp::startSaveDataSaveNoTime(const char* messageLabel)
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mSaveDataAccessSequence->startSave(messageLabel, false, true);
}

bool GameDataFile::isEmpty()
{
    return isMiiFilled(mMii) ^ 1;
}

void FileSelectFile::updateStarEffect(bool isOn)
{
    s32 isTurnOn = isOn;
    s32 off = 0;
    bool isStarEffectOn = mIsStarEffectOn;
    if (isTurnOn != off) {
        isTurnOn = mIsEnableStarEffect;
        off = 0;
    }
    if (isTurnOn == off) {
        if (isStarEffectOn) {
            sead::FormatFixedSafeString<32> effectName("%s%d", sStarEffectNames[mStarEffectIndex], mFileIndex + 1);
            const char* oldNameTmp = effectName.cstr();
            al::IUseEffectKeeper* oldEffectUser = (al::IUseEffectKeeper*)(void*)mMenu;
            const char* oldName = oldNameTmp;
            if (oldEffectUser) oldEffectUser = (al::IUseEffectKeeper*)((u8*)oldEffectUser + 0x8);
            al::deleteEffect(oldEffectUser, oldName);
            mIsStarEffectOn = false;
            mStarEffectIndex = 0;
        }
    } else if (!isStarEffectOn) {
        mIsStarEffectOn = true;
        s32 starEffectIndex = mStarNum - 1;
        mStarEffectIndex = starEffectIndex;
        sead::FormatFixedSafeString<32> effectName2("%s%d", sStarEffectNames[starEffectIndex], mFileIndex + 1);
        const char* newNameTmp = effectName2.cstr();
        al::IUseEffectKeeper* newEffectUser = (al::IUseEffectKeeper*)(void*)mMenu;
        const char* newName = newNameTmp;
        if (newEffectUser) newEffectUser = (al::IUseEffectKeeper*)((u8*)newEffectUser + 0x8);
        al::emitEffect(newEffectUser, newName, NULL);
    }
}

void FileSelectMenu::setActive(bool isActive, bool isBackActive)
{
    mIsActive = isActive;
    ButtonGroup* fileButtons = mFileButtons;
    if (!isActive) {
        fileButtons->invalidateButtons();
        mInfoButtons->invalidateButtons();
    } else {
        fileButtons->validateButtons();
        mInfoButtons->validateButtons();
    }
    mButtonBack->setActive(isBackActive);
}

bool rp::isCollidedFloorCode3(al::LiveActor* actor)
{
    if (al::isCollidedGround(actor)) {
        al::SphereHitInfo* floorHitInfo = &actor->mCollider->mFloorHitInfo;
        if (al::getFloorCode(floorHitInfo->mTriangle) == 3 || al::getFloor2Code(floorHitInfo->mTriangle) == 3) return true;
    }
    if (al::isCollidedWall(actor)) {
        al::SphereHitInfo* wallHitInfo = &actor->mCollider->mWallHitInfo;
        if (al::getFloorCode(wallHitInfo->mTriangle) == 3 || al::getFloor2Code(wallHitInfo->mTriangle) == 3) return true;
    }
    if (al::isCollidedCeiling(actor)) {
        al::SphereHitInfo* ceilingHitInfo = &actor->mCollider->mCeilingHitInfo;
        if (al::getFloorCode(ceilingHitInfo->mTriangle) == 3 || al::getFloor2Code(ceilingHitInfo->mTriangle) == 3) return true;
    }
    return false;
}

bool rp::isCollidedFloorCode2(al::LiveActor* actor)
{
    if (al::isCollidedGround(actor)) {
        al::SphereHitInfo* floorHitInfo = &actor->mCollider->mFloorHitInfo;
        if (al::getFloorCode(floorHitInfo->mTriangle) == 2 || al::getFloor2Code(floorHitInfo->mTriangle) == 2) return true;
    }
    if (al::isCollidedWall(actor)) {
        al::SphereHitInfo* wallHitInfo = &actor->mCollider->mWallHitInfo;
        if (al::getFloorCode(wallHitInfo->mTriangle) == 2 || al::getFloor2Code(wallHitInfo->mTriangle) == 2) return true;
    }
    if (al::isCollidedCeiling(actor)) {
        al::SphereHitInfo* ceilingHitInfo = &actor->mCollider->mCeilingHitInfo;
        if (al::getFloorCode(ceilingHitInfo->mTriangle) == 2 || al::getFloor2Code(ceilingHitInfo->mTriangle) == 2) return true;
    }
    return false;
}

bool al::isMsg50(u32 msg)
{
    return (s32)msg == 0x32 ? 1 : 0;
}

void al::calcQuatFaceToCamera(sead::Quatf* out, const sead::Vector3f& up)
{
    sead::Vector3f lookDir;
    sead::Vector3f toCamera;
    lookDir = *&sead::Vector3f::ez;
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit_ = al::getLiveActorKit();
    sead::Matrix34f* viewMtx = &liveActorKit_->mSceneCameraInfo->mLookAtCamera->mMatrix;
    f32 dirX = viewMtx->m[2][0];
    f32 dirY = viewMtx->m[2][1];
    f32 dirZ = viewMtx->m[2][2];
    lookDir.x = dirX;
    lookDir.y = dirY;
    lookDir.z = dirZ;
    lookDir.x = -dirX;
    lookDir.y = -dirY;
    lookDir.z = -dirZ;
    if (!al::isParallelDirection(lookDir, up, 0.01f)) {
        f32 toCameraZ = -lookDir.z;
        f32 toCameraY = -lookDir.y;
        toCamera.x = -lookDir.x;
        toCamera.y = toCameraY;
        toCamera.z = toCameraZ;
        al::makeQuatUpFront(out, up, toCamera);
    }
}
