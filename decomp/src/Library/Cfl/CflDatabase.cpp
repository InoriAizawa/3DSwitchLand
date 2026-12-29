#include "Library/Cfl/CflDatabase.hpp"

#include "Library/Cfl/AuthorID.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflColor.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Nn/CfgRegion.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003EF068;

CflResult cfl::loadDatabaseAsync(s32 callback)
{
    CflResult v = cCflResult_NoDatabase;
    if (cfl::isInitialized()) {
        if (cfl::isInitialized()) {
            cfl::Manager* manager = cfl::getManager();
            if (manager->mIsBusy) return v;
        }
        cfl::Database* sCflDatabase2 = sCflDatabase;
        if (sCflDatabase2) {
            sCflDatabase2->mLoadCallback = callback;
            sCflDatabase2->mLoadEndCallback = (s32)&cfl::callLoadCallback;
            cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
            sCflDatabaseFile2->mIsWrite = false;
            sCflDatabaseFile2->mIsFlush = true;
            cfl::openFile(sCflDatabaseFile2, (s32)&cfl::onDatabaseFileOpened);
            v = cfl::getResult();
        }
    }
    return v;
}

void cfl::clearCreatorName(cfl::MiiDataOfficial* data)
{
    field<s32>(data, 0x48) = 0;
    field<s32>(data, 0x4C) = 0;
    field<s32>(data, 0x50) = 0;
    field<s32>(data, 0x54) = 0;
    field<s32>(data, 0x58) = 0;
}

// Special Miis (gold trousers) can only be copied with the right password.
void cfl::setSpecialMiiPassword(s32 password)
{
    sIsSpecialMiiAllowed = password != 0x13DE28CF ? 0 : 1;
}

void cfl::finishAsync(CflResult result, s32 detailResult)
{
    cfl::getManager()->mIsBusy = false;
    cfl::Manager* manager = cfl::getManager();
    CflResult result2 = manager->mResult;
    if (result2 == cCflResult_Success || result2 == cCflResult_Busy) {
        cfl::getManager()->mResult = result;
        cfl::getManager()->mDetailResult = detailResult;
    }
}

void cfl::closeDatabase(bool isWithoutSave)
{
    s32 v16;
    if (!isWithoutSave) {
        if (cfl::isInitialized()) {
            cfl::Database* sCflDatabase2 = sCflDatabase;
            if (sCflDatabase2 && sCflDatabase2->mIsRecentChanged) {
                CflResult v = cCflResult_NotInitialized;
                s32 v2 = 0;
                if (!cfl::isSuspended(v) && !cfl::isSuspended(0)) v2 = 1;
                if (v2 != 0) {
                    sCflDatabase2->mSaveCallback = 0;
                    sCflDatabase2->mSaveEndCallback = (s32)&cfl::callSaveCallback;
                    sCflDatabase2->mSaveKind = 1;
                    cfl::setCrc16(0, &sCflDatabase2->mRecentMagic, 0x1CA0);
                    cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
                    sCflDatabaseFile2->mIsWrite = true;
                    sCflDatabaseFile2->mIsFlush = true;
                    cfl::openFile(sCflDatabaseFile2, (s32)&cfl::writeRecentMiis);
                    v = cfl::getResult();
                }
                if (v == cCflResult_Busy) cfl::waitAsync();
            }
        }
        cfl::Database* sCflDatabase3 = sCflDatabase;
        if (sCflDatabase3) {
            s32 v12 = 0;
            if (!cfl::isSuspended(1) && !cfl::isSuspended(0)) v12 = 1;
            if (v12 != 0) {
                if (!sCflDatabase3->mIsHiddenChanged && cfl::isFileExist("$CFLDB:/CFL_OldDB.dat")) {
                    if (!sCflDatabase3->mIsSaved) goto L51;
                    v16 = 0xE4C0;
                } else {
                    v16 = -1;
                }
                cfl::copyFile("$CFLDB:/CFL_OldDB.dat", "$CFLDB:/CFL_DB.dat", v16);
            }
        }
    }
L51:;
    sCflHiddenDatabase = NULL;
    sCflDatabase = NULL;
    cfl::FileAccessor* sCflDatabaseFile3 = sCflDatabaseFile;
    vcall<void>(sCflDatabaseFile3, 0x4);
    sCflDatabaseFile = NULL;
    if (sIsCflDatabaseMounted) {
        nn::fs::Unmount("$CFLDB:");
        sIsCflDatabaseMounted = false;
    }
}

void cfl::deleteFileAccessor(cfl::FileAccessor* file)
{
    vcall<void>(file, 0x4);
}

void cfl::closeResource()
{
    cfl::deleteFileAccessor(sCflResourceFile);
    sCflResourceFile = NULL;
}

CflResult cfl::closeFile(cfl::FileAccessor* file)
{
    s32 fileResult = file->mFile.tryFlush();
    file->mFileResult = fileResult;
    s32 result = (fileResult >> 0x1F) + 1 == 0 ? 0xB : 0;
    file->mResult = (CflResult)result;
    if ((fileResult >> 0x1F) + 1 == 0) result = -0x80;
    file->mDetailResult = result;
    return file->mResult;
}

void cfl::makeAdditionalInfo(cfl::AdditionalInfo* info, cfl::CharInfo* charInfo, bool isCheckFontRegion)
{
    s32 isFontSame;
    s32 v11;
    if (charInfo->mHasNgWord != 0) {
        cfl::AuthorID* authorID = cfl::getOwnAuthorID();
        if (charInfo->mAuthorID.mValue[0] != authorID->mValue[0] || charInfo->mAuthorID.mValue[1] != authorID->mValue[1] || charInfo->mAuthorID.mValue[2] != authorID->mValue[2] || charInfo->mAuthorID.mValue[3] != authorID->mValue[3]) {
            cfl::copyString(&info->mName[0], (u16*)data_003EF068, 0xB);
            cfl::copyString(&info->mCreatorName[0], (u16*)data_003EF068, 0xB);
            goto L7D;
        }
    }
    copy<5>(info, (void*)charInfo->mName);
    info->mName[10] = 0;
    memcpy((void*)info->mCreatorName, (void*)charInfo->mCreatorName, 0x14);
    info->mCreatorName[10] = 0;
    for (s32 i = 0; i < 0xA; i++) {
        u16* p = &info->mName[i];
        u16 p2 = *p;
        if (p2 == 0) break;
        if (p2 < 32 || p2 == 0x7F) *p = 0x3F;
    }
    for (s32 j = 0; j < 0xA; j++) {
        u16* p3 = &info->mCreatorName[j];
        u16 p32 = *p3;
        if (p32 == 0) break;
        if (p32 < 32 || p32 == 0x7F) *p3 = 0x3F;
    }
    if (isCheckFontRegion) {
        s32 fontRegion = charInfo->mFontRegion;
        s32 v3 = nn::cfg::getRegion();
        if (fontRegion == 0) {
            if (v3 == 0 || v3 == 1 || v3 == 2 || v3 == 3) goto L58;
        } else if (fontRegion == 1) {
            if (v3 == 4) goto L58;
        } else if (fontRegion == 2) {
            if (v3 == 5) goto L58;
        } else {
            if (fontRegion != 3) goto L68;
            if (v3 == 6) goto L58;
        }
        isFontSame = 0;
        goto L66;
    L58:;
        isFontSame = 1;
    L66:;
        if (isFontSame != 0) goto L7D;
    L68:;
        s32 k = 0;
        do {
            u16* p4 = &info->mName[k];
            u16 p42 = *p4;
            if (p42 == 0) break;
            k++;
            if (p42 >= 128) *p4 = 0x3F;
        } while (k < 0xA);
        s32 m = 0;
        do {
            u16* p5 = &info->mCreatorName[m];
            u16 p52 = *p5;
            if (p52 == 0) break;
            m++;
            if (p52 >= 128) *p5 = 0x3F;
        } while (m < 0xA);
    }
L7D:;
    cfl::copyCreateID(&info->mCreateID, &charInfo->mCreateID);
    s32 isBirthdayValid = 0;
    info->mPersonal = info->mPersonal & ~1 | charInfo->mGender & 1;
    s32 birthMonth = charInfo->mBirthMonth;
    s32 birthDay = charInfo->mBirthDay;
    if ((birthMonth | birthDay) == 0 || (birthMonth != 0 && birthDay != 0 && (u32)(birthMonth - 1) <= 0xB && cfl::getDayNum(birthMonth) >= birthDay)) isBirthdayValid = 1;
    u32 personal = info->mPersonal;
    if (isBirthdayValid == 0) {
        v11 = personal & (-0x3FF);
    } else {
        s32 v12 = personal & ~0x1E | 0x1E & charInfo->mBirthMonth << 1;
        info->mPersonal = v12;
        v11 = v12 & ~0x3E0 | 0x3E0 & charInfo->mBirthDay << 5;
    }
    info->mPersonal = v11;
    s32 v13 = v11 & ~0x3C00 | 0x3C00 & charInfo->mFavoriteColor << 0xA;
    info->mPersonal = v13;
    s32 v14 = v13 & ~0x4000 | 0x4000 & charInfo->mIsFavorite << 0xE;
    info->mPersonal = v14;
    s32 build = charInfo->mBuild;
    s32 v15 = (u8)charInfo->mHeight;
    if ((u32)v15 > 0x7F) v15 = 0x7F;
    s32 v16 = (u8)build;
    s32 v17 = 0x3F8000 & v15 << 0xF | v14 & ~0x3F8000;
    if ((u32)v16 > 0x7F) v16 = 0x7F;
    s32 v18 = v17 & ~0x1FC00000 | 0x1FC00000 & v16 << 0x16;
    info->mPersonal = v18;
    s32 v19 = charInfo->mHasNgWord == 0 ? v18 & ~0x20000000 : v18 | 0x20000000;
    info->mPersonal = v19;
    info->mPersonal = v19 & 0x3FFFFFFF | charInfo->mFontRegion << 0x1E;
    s32 v20 = info->mRoomAndPosition & ~0xF | charInfo->mRoomIndex & 0xF;
    info->mRoomAndPosition = v20;
    info->mRoomAndPosition = (u16)v20 & ~0xF0 | 0xF0 & charInfo->mPositionInRoom << 4;
    s32 v21 = info->mHeadType & ~0xF | charInfo->mFaceType & 0xF;
    info->mHeadType = v21;
    s32 v22 = v21 & ~0xFF0 | 0xFF0 & charInfo->mHairType << 4;
    info->mHeadType = v22;
    info->mHeadType = v22 & ~0x1000 | 0x1000 & charInfo->mHairFlip << 0xC;
    info->mSkinColor = cfl::getSkinColor(charInfo->mSkinColor);
    info->mRoomAndPosition &= ~0xFF00;
    info->mHeadType &= 0x1FFF;
}
