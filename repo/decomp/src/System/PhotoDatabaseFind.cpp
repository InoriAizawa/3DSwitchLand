#include "System/PhotoDatabaseFind.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/JpegMpEntry.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Raw.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoFileFinder.hpp"
#include "System/PhotoFileListEntryPath.hpp"
#include "System/PhotoJpegReaderMakerNote.hpp"
#include "System/PhotoKey.hpp"
#include "System/PhotoListUpdater.hpp"
#include "System/PhotoRef.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"

extern const char* sPhotoDirectoryMaker;

PhotoRef* PhotoDatabase::findRef(PhotoKey* key)
{
    PhotoRef* photoRef = NULL;
    s32 archiveType = key->getArchiveType();
    PhotoRef* ref = mCaches[archiveType].getRef(key->getIndex());
    if (ref->getConstInfo()->isUsed()) photoRef = ref;
    return photoRef;
}

s32 PhotoDatabase::calcFreeEntryNum(s32 archiveType)
{
    s32 cacheBase = (s32)((u8*)this + archiveType * 72);
    bool isInitialized = ((PhotoArchiveCache*)(cacheBase + 8))->isInitialized();
    if (!isInitialized) return isInitialized;
    return ((PhotoArchiveCache*)(cacheBase + 8))->calcFreeEntryNum();
}

s32 PhotoDatabase::findInsertIndex(PhotoKeyArray* keys, PhotoKey* key)
{
    PhotoTime photoTime2;
    PhotoTime photoTime;
    s32 secondsHigh2;
    u32 secondsLow2;
    s32 isBefore;
    s32 newLow;
    u32 secondsLow;
    s32 secondsHigh;
    s32 keysSize = (s32)((u8*)keys->mEnd + -(s32)keys->mBegin);
    if (keysSize >> 3 == 0) return 0;
    s32 low = 0;
    s32 lastIndex = (keysSize >> 3) - 1;
    s32 high = lastIndex + 1;
    if (lastIndex + 1 != 0) {
        do {
            s32 middle = (u32)(low + high) >> 1;
            PhotoKey* photoKey = &keys->mBegin[middle];
            s32 day = photoKey->getDay();
            if (day != key->getDay()) {
                s32 day2 = photoKey->getDay();
                if (day2 < key->getDay()) goto LB6;
            } else {
                PhotoRef* photoRef = NULL;
                s32 archiveType = photoKey->getArchiveType();
                PhotoRef* ref = mCaches[archiveType].getRef(photoKey->getIndex());
                if (ref->getConstInfo()->isUsed()) photoRef = ref;
                PhotoRef* photoRef2 = NULL;
                s32 archiveType2 = key->getArchiveType();
                PhotoRef* ref3 = mCaches[archiveType2].getRef(key->getIndex());
                if (ref3->getConstInfo()->isUsed()) photoRef2 = ref3;
                if (!photoRef || !photoRef->getConstInfo()->isUsed()) {
                    PhotoTime::getMin(&photoTime);
                    secondsLow = photoTime.mSecondsLow;
                    secondsHigh = photoTime.mSecondsHigh;
                } else {
                    PhotoInfo* info = photoRef->getConstInfo();
                    secondsLow = info->mTakenTime.mSecondsLow;
                    secondsHigh = info->mTakenTime.mSecondsHigh;
                }
                if (!photoRef2 || !photoRef2->getConstInfo()->isUsed()) {
                    PhotoTime::getMin(&photoTime2);
                    secondsLow2 = photoTime2.mSecondsLow;
                    secondsHigh2 = photoTime2.mSecondsHigh;
                } else {
                    PhotoInfo* info2 = photoRef2->getConstInfo();
                    secondsLow2 = info2->mTakenTime.mSecondsLow;
                    secondsHigh2 = info2->mTakenTime.mSecondsHigh;
                }
                u32 takenLow = secondsLow;
                u32 takenLow2 = secondsLow2;
                if (secondsHigh != secondsHigh2 || (s32)takenLow != (s32)takenLow2) {
                    if (secondsHigh - secondsHigh2 - ((secondsLow >= secondsLow2) ^ 1) < 0) goto LB6;
                } else {
                    PhotoTime* noteTime = &photoRef->getConstInfo()->mNoteTime;
                    PhotoInfo* info3 = photoRef2->getConstInfo();
                    u32 noteLow2 = info3->mNoteTime.mSecondsLow;
                    u32 noteLow = noteTime->mSecondsLow;
                    if (noteTime->mSecondsHigh != info3->mNoteTime.mSecondsHigh || (s32)noteLow != (s32)noteLow2) {
                        PhotoTime* noteTime2 = &photoRef->getConstInfo()->mNoteTime;
                        PhotoInfo* info4 = photoRef2->getConstInfo();
                        s32 noteHigh2 = info4->mNoteTime.mSecondsHigh;
                        s32 noteHigh = noteTime2->mSecondsHigh;
                        u32 noteLow3 = noteTime2->mSecondsLow;
                        u32 noteLow4 = info4->mNoteTime.mSecondsLow;
                        if (noteHigh - noteHigh2 - ((noteLow3 >= noteLow4) ^ 1) < 0) goto LB6;
                    } else {
                        s32 photoType = photoKey->getType();
                        if (photoType != key->getType()) {
                            s32 photoType2 = photoKey->getType();
                            if ((u32)photoType2 < (u32)key->getType()) goto LB6;
                        } else {
                            s32 keyArchiveType = photoKey->getArchiveType();
                            if (keyArchiveType != key->getArchiveType()) {
                                s32 keyArchiveType2 = photoKey->getArchiveType();
                                if ((u32)keyArchiveType2 < (u32)key->getArchiveType()) goto LB6;
                            } else if (photoRef < photoRef2) {
                                goto LB6;
                            }
                        }
                    }
                }
            }
            isBefore = 0;
            goto LB9;
        LB6:;
            isBefore = 1;
        LB9:;
            if (isBefore == 0) {
                newLow = low;
                high = middle;
            } else {
                newLow = middle + 1;
                low = newLow;
            }
        } while ((u32)newLow < (u32)high);
    }
    return low;
}

// Whether the console itself has named the directory: NIN and two digits.
bool PhotoFileFinder::isOwnDirectory(s32* outNumber)
{
    s32 directory[6];
    mPhotoInfo.copyDirectoryName((const char16*)((s32)directory + 4));
    if (al::getStringLength((const char16*)((s32)directory + 4)) == 8) {
        const char* sPhotoDirectoryMaker2 = sPhotoDirectoryMaker;
        if ((s8)*sPhotoDirectoryMaker2 == field<u16>(directory, 0xA) && (s8)sPhotoDirectoryMaker2[1] == field<u16>(directory, 0xC) && (s8)sPhotoDirectoryMaker2[2] == field<u16>(directory, 0xE) && rp::parseDecimal((s32*)directory, (const char16*)((s32)directory + 16), 2)) {
            if (outNumber) *outNumber = field<s32>(directory, 0x0);
            return true;
        }
    }
    return false;
}

s32 PhotoListUpdater::findPhoto(PhotoInfo* photoInfo)
{
    s32 entryFile[5];
    s32 entryDirectory[5];
    s32 photoFile[5];
    s32 photoDirectory[5];
    photoInfo->copyDirectoryName((const char16*)photoDirectory);
    photoInfo->copyFileName((const char16*)photoFile);
    s32 index = -1;
    for (;;) {
        index++;
        if (index < 0 || mList.mEntryNum <= index) {
            index = -1;
        } else if ((lsl(1, mList.mEntries[index].mFlags & 7) & 6) == 0) {
            continue;
        }
        if (index < 0) break;
        PhotoFileListEntry* photoFileListEntry = &mList.mEntries[index];
        s32 j = 0;
        do {
            s32 directoryName = (s8)photoFileListEntry->mDirectoryName[j];
            if (directoryName == 0) break;
            if ((u32)(directoryName - 0x61) <= 0x19) directoryName -= 32;
            s32 outDirectoryChar = (s32)entryDirectory + (j << 1);
            j++;
            field<u16>(outDirectoryChar, 0x0) = (s8)directoryName;
        } while (j < 8);
        field<u16>(entryDirectory, j * 2) = 0;
        s32 k = 0;
        do {
            s32 fileName = (s8)photoFileListEntry->mFileName[k];
            if (fileName == 0) break;
            if ((u32)(fileName - 0x61) <= 0x19) fileName -= 32;
            s32 outFileChar = (s32)entryFile + (k << 1);
            k++;
            field<u16>(outFileChar, 0x0) = (s8)fileName;
        } while (k < 8);
        field<u16>(entryFile, k * 2) = 0;
        if (wcscmp((const char16*)photoDirectory, (const char16*)entryDirectory) == 0 && wcscmp((const char16*)photoFile, (const char16*)entryFile) == 0) return index;
        if (index < 0) break;
    }
    return -1;
}

void PhotoTime::get(s32* outYear, s32* outMonth, s32* outDay, s32* outHour, s32* outMinute, s32* outSecond)
{
    s32 day;
    s32 month;
    s32 year[3];
    s32 secondsHigh = mSecondsHigh;
    u32 v = mSecondsLow;
    u32 secondsLow = mSecondsLow;
    s32 secondsHigh2 = mSecondsHigh;
    nn::fnd::convertDaysToDate((s32*)year, &month, &day, secondsHigh - ((v >= 0) ^ 1) < 0 ? (s32)(join((s32)secondsLow - 0x1517F, secondsHigh2 - (((u32)((s32)secondsLow - 0x1517F) < (u32)-0x1517F) ^ 1)) / join(0x15180, 0)) : (s32)(join(secondsLow, secondsHigh2) / join(0x15180, 0)));
    year[2] = mSecondsLow;
    s32 secondsHigh3 = mSecondsHigh;
    year[1] = secondsHigh3;
    s32 year2 = year[2];
    s32 year3 = year[1];
    s32 restSeconds = year2 - (s32)((s64)((u64)(u32)(s32)(join(year[2], secondsHigh3) / join(0x15180, 0)) * (u32)0x15180));
    if (year3 - (((u32)year2 >= 0) ^ 1) < 0) restSeconds = (s32)(join(restSeconds + 0x15180, (restSeconds >> 0x1F) + ((u32)(restSeconds + 0x15180) < (u32)0x15180)) % join(0x15180, 0));
    s32 v3 = (s32)((join(0, restSeconds) + (s64)(s32)(s32)0x91A2B3C5 * restSeconds) >> 32);
    s32 hour = (v3 >> 0xB) - (v3 >> 0x1F);
    s32 restMinuteSeconds = restSeconds + (hour * (-0xE1) << 4);
    s32 v6 = (s32)((join(0, restMinuteSeconds) + (s64)(s32)(s32)0x88888889 * restMinuteSeconds) >> 32);
    s32 minute = (v6 >> 5) - (v6 >> 0x1F);
    if (outYear) *outYear = year[0];
    if (outMonth) *outMonth = month;
    if (outDay) *outDay = day;
    if (outHour) *outHour = hour;
    if (outMinute) *outMinute = minute;
    if (outSecond) *outSecond = restMinuteSeconds + (minute - (minute << 4) << 2);
}

void PhotoTime::format(const char* outString)
{
    s32 second;
    s32 minute;
    s32 hour;
    s32 day;
    s32 month;
    s32 year;
    get(&year, &month, &day, &hour, &minute, &second);
    rp::formatPhotoString(outString, "%04d:%02d:%02d %02d:%02d:%02d", year, month, day, hour, minute, second);
}

s32 PhotoArchiveCache::calcFreeEntryNum()
{
    PhotoInfoCacheHeader* infoData = mInfoData;
    s32 isExistInfo = (s32)infoData;
    PhotoIndexCacheHeader* indexData = mIndexData;
    if (infoData) isExistInfo = 1;
    PhotoIndexCacheHeader* isExistIndex = !indexData ? indexData : (PhotoIndexCacheHeader*)1;
    s32 result = isExistInfo | (s32)isExistIndex;
    if (result != 0) {
        s32 freeNum = 0;
        s32 index = freeNum;
        if (mMaxPhotoNum > 0) {
            do {
                if (isExistInfo != 0) {
                    PhotoInfoCacheHeader* header = mInfoCache.mHeader;
                    bool isUsed = ((PhotoInfo*)((u8*)header + header->mEntryOffset + index * 152))->isUsed();
                    if (isUsed) goto L25;
                }
                if (isExistIndex) {
                    PhotoIndexCacheHeader* header2 = mIndexCache.mHeader;
                    if ((field<s32>(header2, header2->mEntryOffset + index * 16 + 0xC) & 1) != 0) goto L25;
                }
                freeNum++;
            L25:;
                index++;
            } while (mMaxPhotoNum > index);
        }
        result = freeNum;
    }
    return result;
}
