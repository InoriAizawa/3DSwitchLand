#include "Save/GameDataFileRead.hpp"

#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/BinaryStreamFormat.hpp"
#include "Library/Sead/RamReadStream.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/sead__RamWriteStream.hpp"
#include "Raw.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Stage/CourseType.hpp"
#include "System/GameSystem.hpp"
#include "System/RootTask.hpp"
#include "Types.hpp"

void sead::Stream::flush()
{
    sead::TextStreamFormat* format = mFormat;
    format->flush(mSrc);
    sead::StreamSrc* src = mSrc;
    vcall<void>(src, 0x14);
}

void GameDataFile::read(sead::Stream* stream)
{
    s32 luigiByte[2];
    s32 saveTime[3];
    clear();
    stream->readS8(&mCoinNum);
    stream->readS8(&unk5);
    stream->readU8(&mPowerUp);
    stream->readU8(&mCourseIndex);
    stream->readS8(&mStockItem);
    stream->readS32(&mTotalCoinNum);
    stream->readU8((u8*)luigiByte);
    s32 isLuigi = field<u8>(luigiByte, 0x0);
    if (isLuigi != 0) isLuigi = 1;
    mIsLuigi = isLuigi;
    stream->readS8(&mMysteryBoxOrder);
    stream->readS8(&mPlayedMysteryBoxStageType);
    stream->readMemBlock(&mMysteryBoxCoinFlags, 4);
    stream->readMemBlock(&mMysteryBoxLongCoinFlags, 2);
    stream->readMemBlock(&mPhotoFlags, 2);
    stream->readMemBlock(mFlags, 4);
    stream->readMemBlock(mMii, 0x60);
    stream->readU64((u64*)saveTime);
    copy<2>(&mSaveTime, saveTime);
    for (s32 i = 0; mCourseNum > i; i++) {
        GameDataCourse* gameDataCourse = (u32)mCourseNum > (u32)i ? &mCourses[i] : NULL;
        CourseType courseType = mCourseList->getCourseType(i);
        if (courseType != cCourseType_Dokan && mCourseList->getCourseType(i) != cCourseType_Empty) {
            stream->readU8(&gameDataCourse->mState);
            stream->readMemBlock(gameDataCourse->mFlags, 4);
            for (s32 j = 0; j < 2; j++) {
                stream->readU16(&gameDataCourse->mMissNums[j]);
            }
            stream->readS8(&gameDataCourse->mGoalHeightRate);
            MysteryBoxData* mysteryBox = gameDataCourse->mMysteryBox;
            if (!mysteryBox) {
                KinopioHousePresentData* kinopioHousePresent = gameDataCourse->mKinopioHousePresent;
                if (!kinopioHousePresent) {
                    stream->readU16(&gameDataCourse->mBestTime);
                } else {
                    kinopioHousePresent->read((sead::RamReadStream*)stream);
                }
            } else {
                mysteryBox->read((sead::RamReadStream*)stream);
            }
        }
    }
    stream->readS32(&mMetMiiIndex);
    stream->readS8((s8*)&mKinopioGameOverIndex);
    stream->readMemBlock(&mMysteryBoxLongCoinFlags2, 2);
    stream->readMemBlock(&mReserved, 1);
    stream->readS16(&mPlayerLeft);
    stream->readS16(&mCollectCoinNum);
    stream->readMemBlock((void*)mReserved2, 0x18);
}

sead::RamWriteStream::RamWriteStream(void* buffer, u32 size, s32 mode)
{
    field<s32>(this, 0x0) = (s32)data_003D9C0C;
    mRamSrc.mPos = 0;
    mRamSrc.mBuffer = (u8*)buffer;
    mRamSrc.mSize = size;
    mSrc = (sead::StreamSrc*)&mRamSrc;
    setMode(mode);
}

void MetMiiList::clear()
{
    mNewNum = 0;
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    __aeabi_memclr((void*)mMetCounts, 0x180);
    __aeabi_memclr((void*)mCreateIDs, 0x500);
}

s32 rp::getBestTimeOfAllFiles(s32 courseIndex, s32* fileIndex)
{
    s32 result;
    s32 bestFileIndex = -1;
    s32 bestTimeOfAll = 0xFFFF;
    for (s32 i = 0; i < 3; i++) {
        GameDataFile* file = getGameDataHolder()->getFile(i);
        if (!file->isEmpty()) {
            s32 bestTime = file->getBestTime(courseIndex);
            if (bestTime != 0 && (u32)bestTime < (u32)bestTimeOfAll) {
                bestTimeOfAll = bestTime;
                bestFileIndex = i;
            }
        }
    }
    if (bestTimeOfAll == 0xFFFF) {
        result = 0;
    } else {
        result = bestTimeOfAll;
        if (fileIndex) *fileIndex = bestFileIndex;
    }
    return result;
}

CourseList* rp::getCourseList()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mGameSystem->mCourseList;
}
