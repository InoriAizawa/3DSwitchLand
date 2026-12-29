#include "Library/Nerve/TitleSceneNrvTitleEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/TitleLogo.hpp"
#include "Layout/TitleLogoParts.hpp"
#include "Layout/TitleMenu.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/HiddenMiiData.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleLogoNrvAppear.hpp"
#include "Library/Nerve/TitleLogoNrvEnd.hpp"
#include "Library/Nerve/TitleLogoNrvFileAppear.hpp"
#include "Library/Nerve/TitleMenuNrvEnd.hpp"
#include "Library/Nerve/TitleSceneNrvFileSelect.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Library/Sead/DateTimeUnixTime.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/MessageQueue.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/TitleScene.hpp"
#include "System/ApplicationQuit.hpp"
#include "System/Heap.hpp"
#include "System/HiddenMiiReaderDestructor.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void cfl::unpackTime(u32* time, s32* year, s32* month, s32* day, s32* hour, s32* minute, s32* second)
{
    s32 second2 = second[18];
    *time = (s32)((u32)second2 >> 0x19) + 0x7D0;
    *year = (u32)(second2 << 7) >> 0x1C;
    *month = (u32)(second2 << 0xB) >> 0x1B;
    *day = (u32)(second2 << 16) >> 0x1B;
    *hour = (u32)(second2 << 0x15) >> 0x1A;
    *minute = (u32)(second2 << 0x1B) >> 0x1A;
}

// Order 0 gives the newest first, 1 the oldest. Returns how many there are.
s32 cfl::getHiddenMiiIndices(u16* indices, s32 order)
{
    u16 v7;
    s32 i = 0;
    bool v = cfl::isInitialized();
    if (v) {
        s32 isReady = 0;
        if (sCflDatabase && !cfl::isSuspended(1) && !cfl::isSuspended(0)) isReady = 1;
        if (isReady != 0) {
            u32* p = &sCflDatabase->mHiddenMagic;
            s32 index = order == 0 ? field<s16>(p, 0x6) : field<s16>(p, 0x4);
            while (index != -1) {
                indices[i] = index;
                s32 v4 = index;
                i++;
                index = -1;
                if (order == 0) {
                    if ((u32)v4 >= 0xBB8) goto L45;
                    cfl::CreateID* createID = (cfl::CreateID*)((u8*)p + v4 * 14 + 0x8);
                    bool v5 = cfl::isCreateIDEmpty(createID);
                    if (v5) goto L45;
                    v7 = field<u16>(createID, 0xC);
                    if (-0x20000 != v7 << 0x11) goto L42;
                } else {
                    if ((u32)v4 >= 0xBB8) goto L45;
                    cfl::CreateID* createID2 = (cfl::CreateID*)((u8*)p + v4 * 14 + 0x8);
                    bool v8 = cfl::isCreateIDEmpty(createID2);
                    if (v8) goto L45;
                    v7 = field<u16>(createID2, 0xA);
                    if (-0x20000 != v7 << 0x11) goto L42;
                }
                index = -1;
                goto L45;
            L42:;
                index = v7 & ~0x8000;
            L45:;
            }
        }
    }
    return (u16)i;
}

void TitleMenu::end()
{
    al::setNerve((al::LiveActor*)this, &sTitleMenuNrvEnd);
}

// Miis met since the last time take the place of those that haven't been met for longest.
s32 MetMiiList::update(HiddenMiiReader* reader)
{
    s32 b2c24[20];
    sead::DateTime sinceTime;
    sead::DateTime now;
    s32 links[68];
    cfl::HiddenMiiData hiddenMiiData;
    s32 b428[257];
    s32 v30;
    s32 v26;
    u8 lastIndex;
    s32 v28;
    s32 v29;
    s32 v = field<s32>(this, 0x0);
    s32 v2 = field<s32>(this, 0x4);
    field<s32>(b428, 0x3F8) = 0;
    field<s32>(b428, 0x3FC) = 0;
    if ((field<s32>(b428, 0x3FC) ^ v2 | field<s32>(b428, 0x3F8) ^ v) != 0) {
        field<s32>(&now, 0x0) = 0;
        field<s32>(&now, 0x4) = 0;
        now.setNow();
        s32 v5 = field<s32>(&now, 0x0);
        s32 v6 = field<s32>(&now, 0x4);
        s32 v7 = field<s32>(this, 0x4);
        s32 v8 = field<s32>(this, 0x0);
        if ((s32)((join(v6, 0) + join(~v7, 0) + join(((u32)v5 >= (u32)v8), 0)) >> 32) != 0) {
            field<s32>(&sinceTime, 0x0) = 0;
            field<s32>(&sinceTime, 0x4) = 0;
            getLatestSaveTime(&sinceTime, 1);
            s32 v9 = field<s32>(&sinceTime, 0x4);
            s32 v10 = field<s32>(this, 0x0);
            s32 v11 = field<s32>(this, 0x4);
            s32 v12 = field<s32>(&sinceTime, 0x0);
            s32 v13 = (s32)((join(v11, 0) + join(~v9, 0) + join(((u32)v10 >= (u32)v12), 0)) >> 32);
            s32 v14 = v11 - v9 - (((u32)v10 >= (u32)v12) ^ 1);
            if (v13 != 0) field<s32>(&sinceTime, 0x4) = v11;
            if (v13 != 0) field<s32>(&sinceTime, 0x0) = v10;
            ((sead::DateTime*)this)->setNow();
            s32 newNum = reader->getNewMiis(&hiddenMiiData, 128, &sinceTime, 1);
            s32 i = 1;
            s32 v18 = 0;
            s32 j = 128;
            field<u8>(links, 0x0) = 0;
            do {
                s32 v19 = (s32)links + (v18 << 1);
                s32 v20 = v18 - 1;
                field<u8>(v19, 0x1) = i;
                j--;
                i++;
                v18++;
                field<u8>(v19, 0x2) = v20;
            } while (j != 0);
            s32 v21 = newNum - 1;
            field<u8>(links, 0x2) = 0x7F;
            s32 k = 0;
            field<u8>(links, 0xFF) = 0;
            if (v21 >= 0) {
                do {
                    if (getMiiAdditionalInfo((cfl::AdditionalInfo*)b2c24, &(&hiddenMiiData)[v21]) && isValidCreateID((cfl::CreateID*)((s32)b2c24 + 0x2C))) {
                        k++;
                        cfl::CreateID* createID = &mCreateIDs[0];
                        field<s32>(b2c24, 0x4C) = (s32)b2c24 + 0x2C;
                        while (!isEqualCreateID(createID, (cfl::CreateID*)field<s32>(b2c24, 0x4C))) {
                            createID = (cfl::CreateID*)((u8*)createID + 0xA);
                            if ((s32)createID != (s32)&mNewNum) continue;
                        L7C:;
                            v26 = field<s32>(b2c24, 0x2C);
                            lastIndex = field<u8>(links, field<u8>(links, 0x0) * 2 + 0x2);
                            field<u8>(links, 0x0) = lastIndex;
                            v28 = (s32)((u8*)this + lastIndex * 10);
                            v29 = (s32)((u8*)this + lastIndex * 3);
                            field<s32>(v28, 0x188) = v26;
                            field<s32>(v28, 0x18C) = field<s32>(b2c24, 0x30);
                            field<u16>(v28, 0x190) = field<u16>(b2c24, 0x34);
                            v30 = 0;
                            field<u8>(v29, 0x8) = v30;
                            field<u8>(v29, 0x9) = v30;
                        LB1:;
                            field<u8>(v29, 0xA) = v30;
                            goto LB2;
                        }
                        s32 v24 = (s32)(((s64)0x66666667 * (s32)((u8*)createID + -(s32)this - 0x188)) >> 32);
                        s32 oldIndex = (v24 >> 2) - (v24 >> 0x1F);
                        if ((v24 >> 2) - (v24 >> 0x1F) < 0) goto L7C;
                        if (field<u8>(links, 0x0) != oldIndex) {
                            s32 v31 = (s32)links + (oldIndex << 1);
                            u8 v32 = field<u8>(v31, 0x1);
                            u8 v33 = field<u8>(v31, 0x2);
                            field<u8>(links, v32 * 2 + 0x2) = v33;
                            field<u8>(links, v33 * 2 + 0x1) = v32;
                            u8 v34 = field<u8>(links, field<u8>(links, 0x0) * 2 + 0x2);
                            field<u8>(links, v34 * 2 + 0x1) = oldIndex;
                            field<u8>(links, field<u8>(links, 0x0) * 2 + 0x2) = oldIndex;
                            field<u8>(v31, 0x1) = field<u8>(links, 0x0);
                            field<u8>(v31, 0x2) = v34;
                            field<u8>(links, 0x0) = oldIndex;
                        }
                        v29 = (s32)((u8*)this + oldIndex * 3);
                        field<u8>(v29, 0x8) &= ~128;
                        field<u8>(v29, 0x9) &= ~128;
                        v30 = field<u8>(v29, 0xA) & ~128;
                        goto LB1;
                    }
                LB2:;
                    v21--;
                } while (v21 >= 0);
            }
            u8 v35 = field<u8>(links, 0x0);
            s32 v36 = 0;
            s32 m = 64;
            do {
                field<u8>(b428, v35 + 0x378) = v36;
                u8 v37 = field<u8>(links, v35 * 2 + 0x1);
                s32 v38 = v36 + 1;
                m--;
                v36 += 2;
                field<u8>(b428, v37 + 0x378) = v38;
                v35 = field<u8>(links, v37 * 2 + 0x1);
            } while (m != 0);
            s32 place = 0;
            do {
                u8 rank = field<u8>(b428, place + 0x378);
                if (rank == place) {
                    place = (u8)(place + 1);
                } else {
                    s32 v41 = (s32)((u8*)this + place * 3);
                    field<u8>(b428, place + 0x378) = field<u8>(b428, rank + 0x378);
                    field<u8>(b428, rank + 0x378) = rank;
                    u16 v42 = field<u16>(v41, 0x8);
                    cfl::CreateID* createID2 = &mCreateIDs[place];
                    u8 v43 = field<u8>(v41, 0xA);
                    s32 v44 = (s32)((u8*)this + rank * 3);
                    s32 v45 = (s32)((u8*)this + rank * 10);
                    field<u16>(v41, 0x8) = field<u16>(v44, 0x8);
                    field<u8>(v41, 0xA) = field<u8>(v44, 0xA);
                    field<u16>(v44, 0x8) = v42;
                    field<u8>(v44, 0xA) = v43;
                    s32 v46 = field<s32>(createID2, 0x0);
                    field<s32>(b2c24, 0x44) = v46;
                    s32 v47 = field<s32>(createID2, 0x4);
                    field<s32>(b2c24, 0x48) = v47;
                    u16 value = createID2->mValue[4];
                    field<u16>(b2c24, 0x4C) = value;
                    field<s32>(createID2, 0x0) = field<s32>(v45, 0x188);
                    field<s32>(createID2, 0x4) = field<s32>(v45, 0x18C);
                    createID2->mValue[4] = field<u16>(v45, 0x190);
                    field<s32>(v45, 0x188) = v46;
                    field<s32>(v45, 0x18C) = v47;
                    field<u16>(v45, 0x190) = value;
                }
            } while ((u32)place < 128);
            mNewNum = k;
            return k;
        }
        field<s32>(this, 0x0) = v5;
        field<s32>(this, 0x4) = v6;
    } else {
        ((sead::DateTime*)this)->setNow();
    }
    return 0;
}

bool getLatestSaveTime(sead::DateTime* time, s32 isIgnoreFuture)
{
    sead::DateTime now;
    field<s32>(&now, 0x0) = 0;
    field<s32>(&now, 0x4) = 0;
    now.setNow();
    s32 isFound = 0;
    s32 latestLow = isFound;
    s32 latestHigh = isFound;
    for (s32 i = 0; i < 3; i++) {
        if (!getGameDataHolder()->getFile(i)->isEmpty()) {
            sead::DateTime* saveTime = &getGameDataHolder()->getFile(i)->mSaveTime;
            if (isIgnoreFuture != 0) {
                s32 v7 = field<s32>(&now, 0x4);
                s32 v8 = field<s32>(saveTime, 0x4);
                s32 v9 = field<s32>(&now, 0x0);
                s32 v10 = field<s32>(saveTime, 0x0);
                if ((s32)((join(v7, 0) + join(~v8, 0) + join(((u32)v9 >= (u32)v10), 0)) >> 32) == 0) goto L31;
            }
            s32 v11 = field<s32>(saveTime, 0x0);
            s32 v12 = field<s32>(saveTime, 0x4);
            if ((s32)((join(latestHigh, 0) + join(~v12, 0) + join(((u32)latestLow >= (u32)v11), 0)) >> 32) == 0) {
                isFound = 1;
                latestHigh = v12;
                latestLow = v11;
            }
        }
    L31:;
    }
    field<s32>(time, 0x0) = latestLow;
    field<s32>(time, 0x4) = latestHigh;
    return isFound;
}

s32 HiddenMiiReader::getNewMiis(cfl::HiddenMiiData* miis, s32 num, sead::DateTime* time, s32 isIgnoreFuture)
{
    sead::DateTime metTime;
    s32 now[3];
    s32 maxNum = num;
    field<s32>(now, 0x0) = 0;
    field<s32>(now, 0x4) = 0;
    ((sead::DateTime*)now)->setNow();
    void* buffer = mBuffer;
    bool v4 = mIsOpen;
    field<s32>(now, 0x8) = 0 & ~0xFF;
    if (!v4 && cfl::openHiddenDatabase(buffer) == cCflResult_Success) {
        field<s32>(now, 0x8) = field<s32>(now, 0x8) & ~0xFF | 1;
        mIsOpen = true;
    }
    u32 v6 = cfl::getHiddenDatabaseBufferSize();
    u16* indices = (u16*)((u8*)mBuffer + v6);
    s32 hiddenNum = cfl::getHiddenMiiIndices(indices, 0);
    if (maxNum >= hiddenNum) maxNum = hiddenNum;
    s32 i = 0;
    s32 v9 = i;
    if (maxNum > 0) {
        do {
            cfl::HiddenMiiData* hiddenMiiData = &miis[i];
            if (cfl::getHiddenMii(hiddenMiiData, indices[v9]) == cCflResult_Success) {
                field<s32>(&metTime, 0x0) = 0;
                field<s32>(&metTime, 0x4) = 0;
                getHiddenMiiTime(&metTime, hiddenMiiData);
                s32 v11 = field<s32>(&metTime, 0x4);
                s32 v12 = field<s32>(time, 0x4);
                s32 v13 = field<s32>(&metTime, 0x0);
                s32 v14 = field<s32>(time, 0x0);
                if ((s32)((join(v11, 0) + join(~v12, 0) + join(((u32)v13 >= (u32)v14), 0)) >> 32) == 0) break;
                if (isIgnoreFuture != 0) {
                    s32 v15 = field<s32>(&metTime, 0x4);
                    s32 v16 = field<s32>(now, 0x4);
                    s32 v17 = field<s32>(now, 0x0);
                    s32 v18 = field<s32>(&metTime, 0x0);
                    if ((s32)((join(v16, 0) + join(~v15, 0) + join(((u32)v17 >= (u32)v18), 0)) >> 32) == 0) goto L49;
                }
                i++;
            }
        L49:;
            v9++;
        } while (v9 < maxNum);
    }
    if ((s8)field<s32>(now, 0x8) != 0) {
        mIsOpen = false;
        cfl::closeHiddenDatabase();
    }
    return i;
}

void sead::DateTime::setDateTime(nn::fnd::DateTime* dateTime)
{
    nn::fnd::DateTimeParameters dateTimeParameters2;
    nn::fnd::DateTimeParameters dateTimeParameters;
    s32 calendarTime[7];
    s32 v9;
    nn::fnd::DateTime::getParameters(&dateTimeParameters, dateTime);
    dateTimeParameters2 = dateTimeParameters;
    new (calendarTime) sead::CalendarTime(&dateTimeParameters2);
    s32 month = field<s32>(calendarTime, 0x4);
    s32 dayOfYear = cDaysBeforeMonth[month] + field<s32>(calendarTime, 0x8) - 1;
    if ((u32)month > 2 && nn::fnd::isLeapYear(field<s32>(calendarTime, 0x0))) dayOfYear++;
    s32 year = field<s32>(calendarTime, 0x0);
    s32 i = 0x7B2;
    s32 dayNum = year * 0x16D + dayOfYear - 0xAF8CA;
    if ((u32)year > (u32)i) {
        do {
            bool isLeap = nn::fnd::isLeapYear(i);
            v9 = field<s32>(calendarTime, 0x0);
            if (isLeap) dayNum++;
            i++;
        } while ((u32)v9 > (u32)i);
    }
    s32 secondOfDay = field<s32>(calendarTime, 0x18) + ((field<s32>(calendarTime, 0x14) + (field<s32>(calendarTime, 0x10) * 0xF << 2)) * 0xF << 2);
    field<s32>(this, 0x4) = ((u32)(dayNum * 0x15180 + secondOfDay) < (u32)secondOfDay);
    field<s32>(this, 0x0) = dayNum * 0x15180 + secondOfDay;
}

void TitleLogo::appearLogo(s32 isHideTitle)
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sTitleLogoNrvAppear);
    if (isHideTitle == 0) return;
    al::hidePane(this, "Title");
}

bool TitleLogo::isEndLogo()
{
    s32 v3;
    if (al::isNerve((al::LiveActor*)this, &sTitleLogoNrvFileAppear) && al::isFirstStep(this)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

void TitleLogo::endLogo()
{
    al::setNerve((al::LiveActor*)this, &sTitleLogoNrvEnd);
}

void getHiddenMiiTime(sead::DateTime* time, cfl::HiddenMiiData* mii)
{
    u32 b28[8];
    cfl::unpackTime((u32*)b28, (s32*)&b28[1], (s32*)&b28[2], (s32*)&b28[3], (s32*)&b28[4], (s32*)&b28[5], (s32*)mii);
    nn::fnd::DateTime::fromParameters((nn::fnd::DateTime*)&b28[6], b28[0], b28[1], b28[2], b28[3], b28[4], b28[5], 0);
    time->setDateTime((nn::fnd::DateTime*)&b28[6]);
}

bool isEqualCreateID(cfl::CreateID* a, cfl::CreateID* b)
{
    bool v = cfl::isCreateIDEqual(a, b);
    if (v) v = true;
    return v;
}

bool isValidCreateID(cfl::CreateID* id)
{
    bool v = cfl::isCreateIDValid(id);
    if (v) v = true;
    return v;
}

bool getMiiAdditionalInfo(cfl::AdditionalInfo* info, cfl::HiddenMiiData* mii)
{
    cfl::StoreData storeData;
    s32 v4;
    cfl::makeStoreData(&storeData, mii, true, NULL);
    if (cfl::getAdditionalInfo(info, cCflDataSource_StoreDataOfficial, &storeData, 0, false) != cCflResult_Success) {
        v4 = 0;
    } else {
        v4 = 1;
    }
    return v4;
}

al::MiiSystem* al::getMiiSystem()
{
    al::getApplication()->getRootTask();
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    return systemKit->mMiiSystem;
}

void TitleSceneNrvTitleEnd::execute(al::NerveKeeper* a1)
{
    TitleScene* host = (TitleScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CommonLayoutHolder);
        if (iSceneObj) field<u8>(iSceneObj, 0x39) = 0;
        TitleLogo* titleLogo = host->mTitleLogo;
        if (!titleLogo->mIsAlive) titleLogo->appearLogo(host->mIsDemoEnd);
        host->mTitleLogo->endLogo();
        host->mTitleMenu->end();
    }
    al::holdSeVolume("\203\136\203\103\203\147\203\213\203\146\203\202" /* タイトルデモ */, 0, 0, 1);
    if (!host->mTitleLogo->isEndLogo()) return;
    host->mIsRequestChange3D = true;
    host->mIsRequestActive3D = false;
    host->mIsRequestChangePadReplay = true;
    al::MiiSystem* miiSystem = getMiiSystem();
    HiddenMiiReader* hiddenMiiReader = miiSystem->mHiddenMiiReader;
    getMetMiiList()->update(hiddenMiiReader);
    al::MiiSystem* miiSystem2 = al::getMiiSystem();
    if (miiSystem2->mIsDatabaseRecreated) {
        al::getMiiSystem()->mIsDatabaseRecreated = false;
        rp::showErrEula("Mii_00");
    }
    al::setNerve((al::LiveActor*)host, &sTitleSceneNrvFileSelect);
}
