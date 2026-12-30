#include "System/PhotoTime.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/JpegMpEntry.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Raw.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"

extern bool sIsPhotoTimeMinMade;
extern bool sIsPhotoTimeMaxMade;
extern PhotoTime sPhotoTimeMin;
extern PhotoTime sPhotoTimeMax;
extern u8 data_003F13B0[];
extern u8 data_003F13B8[];
extern s32 data_003F13C0;

bool rp::parseDecimal(s32* outValue, const char* text, s32 maxLength)
{
    if (maxLength > 0) {
        *outValue = 0;
        for (;;) {
            maxLength--;
            if (maxLength < 0) break;
            s32 text2 = (s8)*text;
            if (text2 == 0) break;
            if ((u32)(text2 - 0x30) >= 0xA) return false;
            s32 outValue2 = *outValue;
            text = &text[1];
            *outValue = text2 + outValue2 * 0xA - 0x30;
        }
        return true;
    }
    return false;
}

bool PhotoTime::set(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second)
{
    PhotoTime photoTime3;
    PhotoTime photoTime2;
    PhotoTime photoTime;
    photoTime2.mSecondsLow = 0;
    photoTime3.mSecondsHigh = second;
    photoTime3.mSecondsLow = minute;
    bool isValid = nn::fnd::isValidDateTime(year, month, day, hour, photoTime3.mSecondsLow, photoTime3.mSecondsHigh, photoTime2.mSecondsLow);
    if (isValid) {
        s32 days = nn::fnd::convertDateToDays(year, month, day);
        s32 daysInSeconds = (s32)((s64)((u64)(u32)days * (u32)0x15180));
        s32 secondsOfDay = second + ((minute + (hour * 0xF << 2)) * 0xF << 2);
        s32 totalHigh = days * 0 + ((days >> 0x1F) * 0x15180 + (s32)(((s64)((u64)(u32)days * (u32)0x15180)) >> 32)) + (secondsOfDay >> 0x1F) + ((u32)(daysInSeconds + secondsOfDay) < (u32)secondsOfDay);
        PhotoTime::getMin(&photoTime);
        s32 secondsHigh = photoTime.mSecondsHigh;
        u32 v8 = photoTime.mSecondsLow;
        if (totalHigh - secondsHigh - (((u32)(daysInSeconds + secondsOfDay) >= v8) ^ 1) >= 0) {
            PhotoTime::getMax(&photoTime2);
            s32 secondsHigh2 = photoTime2.mSecondsHigh;
            u32 v9 = photoTime2.mSecondsLow;
            if (secondsHigh2 - totalHigh - ((v9 >= (u32)(daysInSeconds + secondsOfDay)) ^ 1) >= 0) {
                mSecondsLow = daysInSeconds + secondsOfDay;
                mSecondsHigh = totalHigh;
            } else {
                PhotoTime::getMax(&photoTime3);
                *this = photoTime3;
            }
        } else {
            PhotoTime::getMin(&photoTime2);
            *this = photoTime2;
        }
        isValid = true;
    }
    return isValid;
}

bool nn::fnd::isValidDateTime(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 millisecond)
{
    if (!nn::fnd::isValidDate(year, month, day) || hour < 0 || hour >= 0x18 || minute < 0 || minute >= 0x3C || second < 0 || second >= 0x3C || millisecond < 0 || millisecond >= 0x3E8) return false;
    return true;
}

void PhotoTime::getMax(PhotoTime* outTime)
{
    if (!sIsPhotoTimeMaxMade) {
        nn::fnd::isValidDateTime(0x866, 0xC, 0x1F, 0x17, 0x3B, 0x3B, 0);
        s32 days = nn::fnd::convertDateToDays(0x866, 0xC, 0x1F);
        s32 daysInSeconds = (s32)((s64)((u64)(u32)days * (u32)0x15180));
        sPhotoTimeMax.mSecondsLow = daysInSeconds + 0x1517F;
        sPhotoTimeMax.mSecondsHigh = days * 0 + ((days >> 0x1F) * 0x15180 + (s32)(((s64)((u64)(u32)days * (u32)0x15180)) >> 32)) + ((u32)(daysInSeconds + 0x1517F) < (u32)0x1517F);
        sIsPhotoTimeMaxMade = true;
    }
    *outTime = *&sPhotoTimeMax;
}

void PhotoTime::getMin(PhotoTime* outTime)
{
    if (!sIsPhotoTimeMinMade) {
        nn::fnd::isValidDateTime(0x76C, 1, 1, 0, 0, 0, 0);
        s32 days = nn::fnd::convertDateToDays(0x76C, 1, 1);
        sPhotoTimeMin.mSecondsHigh = days * 0 + ((days >> 0x1F) * 0x15180 + (s32)(((s64)((u64)(u32)days * (u32)0x15180)) >> 32));
        sPhotoTimeMin.mSecondsLow = (s32)((s64)((u64)(u32)days * (u32)0x15180));
        sIsPhotoTimeMinMade = true;
    }
    *outTime = *&sPhotoTimeMin;
}

void PhotoInfo::setDirectory(DcfNumber* number, bool isTwl)
{
    s32 b14[3];
    rp::formatPhotoString((const char*)b14, "%03d%s", number->mDirectoryIndex + 0x64, field<s32>(!isTwl ? (void*)data_003F13B0 : (void*)data_003F13B8, 0x0));
    rp::copyPhotoNameUpper(&mDirectoryName[0], 8, (const char*)b14);
}

void PhotoInfo::setFile(DcfNumber* number)
{
    s32 b14[3];
    rp::formatPhotoString((const char*)b14, "%s%04d", data_003F13C0, number->mFileIndex + 1);
    rp::copyPhotoNameUpper(&mFileName[0], 8, (const char*)b14);
}

void PhotoTime::setNow()
{
    nn::fnd::DateTimeParameters dateTimeParameters;
    nn::fnd::DateTime dateTime;
    PhotoTime photoTime;
    nn::fnd::DateTime::getNow(&dateTime);
    nn::fnd::DateTime::getParameters(&dateTimeParameters, &dateTime);
    photoTime.set(dateTimeParameters.mYear, dateTimeParameters.mMonth, dateTimeParameters.mDay, dateTimeParameters.mHour, dateTimeParameters.mMinute, dateTimeParameters.mSecond);
    *this = photoTime;
}

// Bit 0 of mUsedAndNumber says that the entry is in use, 1 to 10 are the directory, 11 to 17 the file.
void PhotoIndexEntry::setNumber(DcfNumber* number)
{
    s32 v = 0x7FF & number->mDirectoryIndex << 1 | mUsedAndNumber & (-0x7FF);
    mUsedAndNumber = v;
    mUsedAndNumber = 0x3F800 & number->mFileIndex << 0xB | v & ~0x3F800;
}
