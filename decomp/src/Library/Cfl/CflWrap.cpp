#include "Library/Cfl/CflWrap.hpp"

#include "Library/Cfl/AuthorID.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflCreateID.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003AC7AC[];
extern u8 data_003AC7AD[];

void cfl::startFileAccess(cfl::FileAccessor* file, void* buffer, s32 callback)
{
    if (cfl::isInitialized()) {
        cfl::getManager()->mIsBusy = true;
        cfl::getManager()->mResult = cCflResult_Busy;
    }
    file->mState = 0;
    file->mCallback = callback;
    file->mPosition = 0;
    file->mBuffer = buffer;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepGetFileSize;
    cfl::stepGetFileSize(file);
}

void cfl::setDrawEndCallback(s32 callback)
{
    s32 v = callback;
    cfl::Manager* manager = cfl::getManager();
    if (v == 0) v = (s32)&cfl::ignoreCallback;
    manager->mDrawEndCallback = v;
}

void cfl::setAsyncCallback(s32 callback)
{
    cfl::getManager()->mAsyncCallback = callback;
}

// Miis that are new to this console also go into its hidden database.
CflResult cfl::unwrapAsync(cfl::UnwrapWork* work, cfl::WrappedPack* pack, s32 packIndex, bool isRegisterHidden)
{
    s32 b98;
    s32 b94;
    s32 b90;
    s32 b8c;
    s32 b88;
    s32 b84;
    s32 hiddenMii[21];
    s32 v;
    CflResult cflResult;
    s32 v7;
    if (work) {
        v = packIndex;
        cflResult = cCflResult_InvalidParam;
        if (!pack) return cflResult;
    } else {
        v = packIndex;
        cflResult = cCflResult_InvalidParam;
        if (!work) return cflResult;
    }
    if (cfl::isInitialized()) {
        if (cfl::isInitialized()) {
            cfl::Manager* manager = cfl::getManager();
            if (manager->mIsBusy) goto L13;
        }
        cflResult = cfl::decryptPack(work, pack, v);
        if (cflResult != cCflResult_Success) return cflResult;
        if (cfl::isInitialized()) {
            cfl::getManager()->mIsBusy = true;
            cfl::getManager()->mResult = cCflResult_Busy;
        }
        if (cfl::isInitialized()) {
            s32 v4 = 0;
            if (sCflDatabase && !cfl::isSuspended(1) && !cfl::isSuspended(0)) v4 = 1;
            if (v4 != 0) {
                v7 = (sCflDatabase->mFlags & 0x100) >> 8;
                goto L41;
            }
        }
        v7 = 1;
    L41:;
        s32 v8 = v + ((u32)(v >> 0x1F) >> 0x1B);
        s32 flag = lsl(1, v - (v8 & ~0x1F));
        if (v7 == 0 && isRegisterHidden) {
            u8 numPerPack = work->mNumPerPack;
            u16 v10 = work->mOwnIndex;
            s32 v11 = v;
            s32 slot = 0;
            if (v10 != v11) {
                if (v10 <= (u32)v11) v = (u16)(v - 1);
                slot = v;
            }
            cfl::HiddenDatabase* sCflHiddenDatabase2 = sCflHiddenDatabase;
            s32 packAddress = (numPerPack * 0x60 + 0x18) * slot + work->mBuffer;
            sCflHiddenDatabase2->mCallback = 0;
            sCflHiddenDatabase2->mRegisterNum = 0;
            field<u8>(sCflHiddenDatabase2, 0x2A02) = 1;
            for (s32 i = 0; field<u16>(packAddress, 0x14) > i; i++) {
                s32 v14 = i + ((u32)(i >> 0x1F) >> 0x1B);
                s32 v15 = 0;
                if ((field<s32>(packAddress, (v14 >> 5) * 4 + 0x4) & lsl(1, i - (v14 & ~0x1F))) != 0) {
                    cfl::StoreData* storeData = (cfl::StoreData*)(packAddress + i * 0x60 + 0x18);
                    if (cfl::isStoreDataValid(storeData) && cfl::isCreateIDValid(&storeData->mCreateID) && (storeData->mFace & 1) == 0 && !cfl::findOfficialMii(NULL, &storeData->mCreateID)) v15 = 1;
                }
                if (v15 != 0) {
                    void* p = (void*)(packAddress + i * 0x60 + 0x18);
                    if ((u32)(s32)hiddenMii != (u32)(s32)p) memcpy(hiddenMii, p, 0x48);
                    field<u16>(hiddenMii, 0x18) &= (-0x3FF);
                    cfl::getCurrentTime(&b84, &b88, &b8c, &b90, &b94, &b98);
                    s32 v22 = b98;
                    s32 v23 = b94;
                    s32 v24 = b90;
                    s32 v25 = b88;
                    s32 v26 = b8c;
                    s32 yearOffset = b84 - 0x7D0;
                    if (yearOffset < 0) {
                        yearOffset = 0;
                    } else if (yearOffset > 0x7F) {
                        yearOffset = 0x7F;
                    }
                    field<s32>(hiddenMii, 0x48) = yearOffset << 0x19 | v25 << 0x15 | v26 << 16 | v24 << 0xB | v23 << 5 | (s32)(v22 + ((u32)v22 >> 0x1F)) >> 1;
                    field<s32>(hiddenMii, 0x4C) = 0;
                    field<s32>(hiddenMii, 0x50) = 0;
                    s32 v28 = sCflHiddenDatabase2->mRegisterNum * 7;
                    void* p3 = (u8*)sCflHiddenDatabase2 + v28 * 12;
                    memcpy(p3, hiddenMii, 0x54);
                    field<u16>(p3, 0x18) &= ~0x4000;
                    sCflHiddenDatabase2->mRegisterNum++;
                }
            }
            cfl::registerHiddenMiis(sCflHiddenDatabase2);
            cfl::getResult();
            s32 v34 = (s32)((u8*)work + (v8 >> 5) * 4);
            field<s32>(v34, 0x14) = flag | field<s32>(v34, 0x14);
        } else {
            s32 v35 = (s32)((u8*)work + (v8 >> 5) * 4);
            field<s32>(v35, 0x14) = flag | field<s32>(v35, 0x14);
            cfl::getManager()->mIsBusy = false;
            cfl::Manager* manager2 = cfl::getManager();
            CflResult result = manager2->mResult;
            if (result == cCflResult_Success || result == cCflResult_Busy) {
                cfl::getManager()->mResult = cCflResult_Success;
                cfl::getManager()->mDetailResult = 0;
            }
        }
        return cfl::getResult();
    }
L13:;
    cflResult = cCflResult_NotInitialized;
    return cflResult;
}

void cfl::setBusy(bool isBusy)
{
    cfl::getManager()->mIsBusy = isBusy;
}

void cfl::swapRflMiiEndian(cfl::RflMiiData* out, cfl::RflMiiData* in, s32 size)
{
    s32 src = (s32)in;
    if ((u32)in < (u32)&in->mHeight) {
        do {
            u16 v2 = field<u16>(src, 0x0);
            src += 2;
            out->mPersonal = rev16(v2);
            out = (cfl::RflMiiData*)out->mName;
        } while ((u32)src < (u32)(s32)&in->mHeight);
    }
    while ((u32)src < (u32)(s32)&in->mFace) {
        u16 v3 = field<u16>(src, 0x0);
        src += 2;
        out->mPersonal = v3;
        out = (cfl::RflMiiData*)out->mName;
    }
    while ((u32)src < (u32)(s32)((u8*)in + 0x36)) {
        u16 v4 = field<u16>(src, 0x0);
        src += 2;
        out->mPersonal = rev16(v4);
        out = (cfl::RflMiiData*)out->mName;
    }
    s32 v5 = (s32)((u8*)in + (size & ~1));
    while ((u32)v5 > (u32)src) {
        u16 v6 = field<u16>(src, 0x0);
        src += 2;
        out->mPersonal = rev16(v6);
        out = (cfl::RflMiiData*)out->mName;
    }
}

void cfl::unmountResource()
{
    if (sIsCflResourceMounted) {
        nn::fs::Unmount("$CFLRES:");
        sIsCflResourceMounted = false;
    }
}

static const u16 cUnknownName[] = {'?', '?', '?', 0};

bool cfl::convertRflMii(cfl::CharInfo* charInfo, cfl::RflMiiData* data, u16* creatorName)
{
    u16 name;
    s32 v14;
    u16 creatorName2;
    s32 v29;
    charInfo->mVersion = 3;
    charInfo->mFaceType = data->mFace >> 0xD;
    charInfo->mSkinColor = (u32)(data->mFace << 0x13) >> 0x1D;
    charInfo->mFaceWrinkle = data_003AC7AC[(0x1E & data->mFace >> 5)];
    charInfo->mFaceMakeup = data_003AC7AD[(0x1E & data->mFace >> 5)];
    charInfo->mHairType = data->mHair >> 9;
    charInfo->mHairColor = (u32)(data->mHair << 0x17) >> 0x1D;
    charInfo->mHairFlip = (u32)(data->mHair << 0x1A) >> 0x1F;
    charInfo->mEyeType = field<u16>(data, 0x28) >> 0xA;
    charInfo->mEyeColor = field<u16>(data, 0x2A) >> 0xD;
    u16 v = field<u16>(data, 0x2A);
    charInfo->mEyeAspect = 3;
    charInfo->mEyeScale = (u32)(v << 0x13) >> 0x1C;
    charInfo->mEyeRotate = (u32)(field<u16>(data, 0x28) << 0x16) >> 0x1B;
    charInfo->mEyeSpacing = (u32)(field<u16>(data, 0x2A) << 0x17) >> 0x1C;
    charInfo->mEyeY = field<u16>(data, 0x28) & 0x1F;
    charInfo->mEyebrowType = field<u16>(data, 0x24) >> 0xB;
    charInfo->mEyebrowColor = field<u16>(data, 0x26) >> 0xD;
    u16 v2 = field<u16>(data, 0x26);
    charInfo->mEyebrowAspect = 3;
    charInfo->mEyebrowScale = (u32)(v2 << 0x13) >> 0x1C;
    charInfo->mEyebrowRotate = (u32)(field<u16>(data, 0x24) << 0x15) >> 0x1B;
    charInfo->mEyebrowSpacing = field<u16>(data, 0x26) & 0xF;
    charInfo->mEyebrowY = (u32)(field<u16>(data, 0x26) << 0x17) >> 0x1B;
    charInfo->mNoseType = data->mNose >> 0xC;
    charInfo->mNoseScale = (u32)(data->mNose << 0x14) >> 0x1C;
    charInfo->mNoseY = (u32)(data->mNose << 0x18) >> 0x1B;
    charInfo->mMouthType = data->mMouth >> 0xB;
    charInfo->mMouthColor = (u32)(data->mMouth << 0x15) >> 0x1E;
    u16 mouth = data->mMouth;
    charInfo->mMouthAspect = 3;
    charInfo->mMouthScale = (u32)(mouth << 0x17) >> 0x1C;
    charInfo->mMouthY = data->mMouth & 0x1F;
    charInfo->mMustacheType = data->mBeard >> 0xE;
    charInfo->mBeardType = (u32)(data->mBeard << 0x12) >> 0x1E;
    charInfo->mBeardColor = (u32)(data->mBeard << 0x14) >> 0x1D;
    charInfo->mMustacheScale = (u32)(data->mBeard << 0x17) >> 0x1C;
    charInfo->mMustacheY = data->mBeard & 0x1F;
    charInfo->mGlassType = data->mGlass >> 0xC;
    charInfo->mGlassColor = (u32)(data->mGlass << 0x14) >> 0x1D;
    charInfo->mGlassScale = (u32)(data->mGlass << 0x17) >> 0x1C;
    charInfo->mGlassY = data->mGlass & 0x1F;
    charInfo->mMoleType = data->mMole >> 0xF;
    charInfo->mMoleScale = (u32)(data->mMole << 0x11) >> 0x1C;
    charInfo->mMoleX = (u32)(data->mMole << 0x1A) >> 0x1B;
    charInfo->mMoleY = (u32)(data->mMole << 0x15) >> 0x1B;
    charInfo->mHeight = data->mHeight;
    charInfo->mBuild = data->mBuild;
    charInfo->mGender = (u32)(data->mPersonal << 0x11) >> 0x1F;
    charInfo->mFavoriteColor = (u32)(data->mPersonal << 0x1B) >> 0x1C;
    charInfo->mIsFavorite = data->mPersonal & 1;
    charInfo->mIsCopyable = 0;
    charInfo->mHasNgWord = 0;
    charInfo->mIsLocalOnly = (u32)(data->mFace & 4) >> 2;
    charInfo->mRegionMove = 0;
    charInfo->mFontRegion = 0;
    charInfo->mRoomIndex = 0;
    charInfo->mPositionInRoom = 0;
    charInfo->mAuthorType = 0;
    field<s32>(charInfo, 0x118) = 0;
    field<s32>(charInfo, 0x11C) = 0;
    memcpy((void*)charInfo->mName, (void*)data->mName, 0x14);
    s32 i = 0;
    s32 v5 = i;
    charInfo->mName[10] = 0;
    for (;;) {
        name = charInfo->mName[v5];
        if (name != 0) {
            s32 v6 = name;
            s32 v7 = 0x25;
            if (v6 != v7) {
                v6 = name;
                v7 = 0x5C;
            }
            s32 v8 = v6 == v7 ? 1 : 0;
            s32 v9 = v8 == 0 && name != 64 && name != 0xFF20 ? 0 : 1;
            if (v9 != 0 || (u32)(name - 0xE000) < 0x1900) break;
            bool v10 = cfl::isNumberLetter(name);
            if (v10) {
                i++;
                if (i > 5) break;
            }
            v5++;
            if (v5 < 0xA) continue;
        }
        v14 = 0;
    LE3:;
        cfl::clearCreateID(&charInfo->mCreateID);
        cfl::copyAuthorID((cfl::AuthorID*)&charInfo->mCreateID, (cfl::AuthorID*)data->mCreateID);
        charInfo->mBirthMonth = (u32)(data->mPersonal << 0x12) >> 0x1C;
        charInfo->mBirthDay = (u32)(data->mPersonal << 0x16) >> 0x1B;
        if (!creatorName) {
            __aeabi_memclr((void*)charInfo->mCreatorName, 0x14);
        } else {
            memcpy((void*)charInfo->mCreatorName, creatorName, 0x14);
        }
        s32 j = 0;
        s32 v20 = j;
        charInfo->mCreatorName[10] = 0;
        for (;;) {
            creatorName2 = charInfo->mCreatorName[v20];
            if (creatorName2 != 0) {
                s32 v21 = creatorName2;
                s32 v22 = 0x25;
                if (v21 != v22) {
                    v21 = creatorName2;
                    v22 = 0x5C;
                }
                s32 v23 = v21 == v22 ? 1 : 0;
                s32 v24 = v23 == 0 && creatorName2 != 64 && creatorName2 != 0xFF20 ? 0 : 1;
                if (v24 != 0 || (u32)(creatorName2 - 0xE000) < 0x1900) break;
                bool v25 = cfl::isNumberLetter(creatorName2);
                if (v25) {
                    j++;
                    if (j > 0) break;
                }
                v20++;
                if (v20 < 0xA) continue;
            }
            v29 = 0;
        L124:;
            s32 v30 = cfl::isMadeOnThisPlatform(&charInfo->mCreateID);
            charInfo->mBirthPlatform = v30 == 0 ? 1 : 2;
            s32 v31 = v14 | v29;
            if (v31 != 0) v31 = 1;
            return v31;
        }
        cfl::copyString(&charInfo->mCreatorName[0], (u16*)cUnknownName, 0xA);
        v29 = 1;
        goto L124;
    }
    cfl::copyString(&charInfo->mName[0], (u16*)cUnknownName, 0xA);
    v14 = 1;
    goto LE3;
}

void cfl::decryptStoreData(cfl::StoreData* data, void* wrapped)
{
    nn::applet::unwrap(data, wrapped, 0x70, 0xC, 0xA);
}

void cfl::encryptStoreData(void* wrapped, cfl::StoreData* data)
{
    nn::applet::wrap(wrapped, data, 0x60, 0xC, 0xA);
}
