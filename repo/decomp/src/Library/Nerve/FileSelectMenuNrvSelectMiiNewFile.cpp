#include "Library/Nerve/FileSelectMenuNrvSelectMiiNewFile.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectFileState.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvFileInfo.hpp"
#include "Library/Nerve/FileSelectMenuNrvSaveMii.hpp"
#include "Library/Nerve/FileSelectMenuNrvSaveNewFile.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectFile.hpp"
#include "Library/Nerve/MiiSelectorConfig.hpp"
#include "Library/Nerve/MiiSelectorWork.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Raw.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/SaveDataAccess.hpp"
#include "System/PhotoCache.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void GameDataFile::setMysteryBoxOrder(s32 order)
{
    if (order < 0) {
        order = 0;
    } else if (order > 0x1C) {
        order = 0x1C;
    }
    mMysteryBoxOrder = order;
}

void FileSelectMenu::exeSelectMii()
{
    cfl::StoreData storeData;
    cfl::AdditionalInfo additionalInfo;
    s32 boxOrder;
    if (al::isFirstStep(this)) {
        setActive(false, false);
        mFiles[0]->updateStarEffect(false);
        mFiles[1]->updateStarEffect(false);
        mFiles[2]->updateStarEffect(false);
    }
    if (!rp::isHomeOrPowerButtonPressed()) {
        nn::applet::preloadMiiSelector();
        if (!rp::selectMii(&storeData, true)) {
            if (!al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectMiiNewFile)) {
                al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvFileInfo);
                return;
            }
            mFileButtons->resume();
            al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectFile);
            return;
        }
        FileSelectFile* file = mFiles[mFileIndex];
        if (file->mGameDataFile->isEmpty()) {
            rp::getMiiInfo(&additionalInfo, &storeData);
            if (rp::isNoNameMii(&storeData)) {
                boxOrder = 0xC;
            } else {
                boxOrder = additionalInfo.mPersonal << 0x12 >> 0x1C;
            }
            file->mGameDataFile->setMysteryBoxOrder(boxOrder);
        }
        file->mGameDataFile->mSaveTime.setNow();
        file->mGameDataFile->setMii(&storeData);
        rp::startSaveDataSaveNoTime("SaveData_Save");
        rp::updateSaveDataAccess();
        file->updateMiiTexture();
        if (!al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectMiiNewFile)) {
            al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvSaveMii);
            return;
        }
        FileSelectFile* currentFile = mFiles[mFileIndex];
        currentFile->mState = cFileSelectFileState_Play;
        currentFile->updateView();
        al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvSaveNewFile);
    }
}

bool nn::applet::isRegistered(s32 appletId)
{
    u8 isFound;
    s32 v10;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcIsRegistered(appletId, &isFound);
    if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
    nn::applet::closeSession();
    s32 svcResult = ::svc<0x14, 0x1>(v10, sAptMutex);
    if ((s32)((u32)svcResult >> 0x1F) != 0) nn::err::handleFailedResult(svcResult);
    return (s8)isFound;
}

s32 nn::applet::startMiiSelector(MiiSelectorConfig* config, MiiSelectorWork* work)
{
    s32 senderId;
    u32 readSize;
    readSize = 0;
    senderId = 0;
    if (!nn::applet::isRegistered(0x402)) nn::applet::prepareToStartLibraryApplet(0x402);
    nn::applet::startLibraryApplet(0x402, config, 0x104, sNoHandle);
    s32 result = nn::applet::waitForStarting(&senderId, work, 0x84, &readSize, NULL, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    nn::applet::assignGraphicsRight(true);
    return result;
}

void nn::applet::preloadMiiSelector()
{
    nn::applet::preloadLibraryApplet(0x402);
}

void nn::applet::waitForPreloadedMiiSelector()
{
    nn::applet::waitForPreloadedLibraryApplet(0x402);
}

bool rp::isNoNameMii(cfl::StoreData* mii)
{
    cfl::AdditionalInfo additionalInfo;
    if (cfl::getAdditionalInfo(&additionalInfo, cCflDataSource_StoreDataOfficial, mii, 0, false) == cCflResult_Success && wcscmp((const char16*)&additionalInfo, L"no name") == 0 && additionalInfo.mCreatorName[0] == 0) {
        for (s32 v3 = 1; v3 < 0xB; v3 += 2) {
            u16* p = &additionalInfo.mName[v3];
            if (p[11] != 0 || p[12] != 0) return false;
        }
        return true;
    }
    return false;
}

bool rp::getMiiInfo(cfl::AdditionalInfo* info, cfl::StoreData* mii)
{
    s32 isSuccess;
    if (cfl::getAdditionalInfo(info, cCflDataSource_StoreDataOfficial, mii, 0, false) != cCflResult_Success) {
        isSuccess = 0;
    } else {
        isSuccess = 1;
    }
    return isSuccess;
}

bool rp::selectMii(cfl::StoreData* mii, bool isCancelEnabled)
{
    MiiSelectorWork miiSelectorWork;
    s32 isSelected;
    nn::applet::waitForPreloadedMiiSelector();
    miiSelectorWork.mConfig.mIsCancelEnabled = true;
    miiSelectorWork.mConfig.mIsGuestEnabled = false;
    miiSelectorWork.mConfig.mIsTopScreen = false;
    field<u8>(&miiSelectorWork, 0x87) = 1;
    field<u8>(&miiSelectorWork, 0x88) = 1;
    miiSelectorWork.mConfig.mIsGuestPageFirst = false;
    miiSelectorWork.mConfig.mInitialIndex = -1;
    field<u8>(&miiSelectorWork, 0x182) = 1;
    field<u8>(&miiSelectorWork, 0x183) = 1;
    miiSelectorWork.mConfig.mMagic = 0;
    miiSelectorWork.mConfig.mTitle[0] = 0;
    rp::fillGuestWhitelist(&miiSelectorWork.mConfig.mGuestWhitelist[0], 1);
    __aeabi_memset((void*)miiSelectorWork.mConfig.mMiiWhitelist, 0x64, 1);
    miiSelectorWork.mConfig.mIsGuestEnabled = true;
    field<u8>(&miiSelectorWork, 0x87) = 1;
    miiSelectorWork.mConfig.mMagic = 0x13DE28CF;
    field<u8>(&miiSelectorWork, 0x182) = 0;
    miiSelectorWork.mConfig.mIsCancelEnabled = isCancelEnabled;
    field<u8>(&miiSelectorWork, 0x183) = 0;
    nn::applet::startMiiSelector(&miiSelectorWork.mConfig, &miiSelectorWork);
    nngxUpdateState(1 * 0x3FFF);
    nngxValidateState(1 * 0x3FFF, true);
    if (miiSelectorWork.mResult.mIsCanceled != 0) {
        isSelected = 0;
    } else {
        memcpy(mii, &miiSelectorWork.mResult.mMii, 0x60);
        isSelected = 1;
    }
    return isSelected;
}

void FileSelectMenuNrvSelectMiiNewFile::execute(al::NerveKeeper* a1)
{
    ((FileSelectMenu*)a1->mHost)->exeSelectMii();
}

void rp::fillGuestWhitelist(u8* whitelist, u8 isAllowed)
{
    s32 v = (u8)isAllowed | (u8)isAllowed << 8;
    s32 v2 = v | v << 16;
    field<s32>(whitelist, 0x0) = v2;
    field<u16>(whitelist, 0x4) = v2;
}
