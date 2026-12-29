#include "Save/GameDataFileWrite.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Layout/WipeSimpleNrvOpenTypes.hpp"
#include "Library/Layout/WipeSimpleOpen.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvHide.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Stage/CourseType.hpp"
#include "Types.hpp"

void sead::Stream::writeS8(s8 value)
{
    sead::TextStreamFormat* format = mFormat;
    format->writeS8(mSrc, field<u8>(this, 0xC), value);
}

void GameDataFile::write(sead::Stream* stream)
{
    stream->writeS8(mCoinNum);
    stream->writeS8(unk5);
    stream->writeU8(mPowerUp);
    stream->writeU8(mCourseIndex);
    stream->writeS8(mStockItem);
    stream->writeS32(mTotalCoinNum);
    stream->writeU8(mIsLuigi);
    stream->writeS8(mMysteryBoxOrder);
    stream->writeS8(mPlayedMysteryBoxStageType);
    stream->writeMemBlock(&mMysteryBoxCoinFlags, 4);
    stream->writeMemBlock(&mMysteryBoxLongCoinFlags, 2);
    stream->writeMemBlock(&mPhotoFlags, 2);
    stream->writeMemBlock(mFlags, 4);
    stream->writeMemBlock(mMii, 0x60);
    stream->writeU64(*(u64*)&mSaveTime);
    s32 courseNum = mCourseNum;
    for (s32 i = 0; courseNum > i; i++) {
        GameDataCourse* gameDataCourse = (u32)courseNum > (u32)i ? &mCourses[i] : NULL;
        CourseType courseType = mCourseList->getCourseType(i);
        if (courseType != cCourseType_Dokan && mCourseList->getCourseType(i) != cCourseType_Empty) {
            stream->writeU8(gameDataCourse->mState);
            stream->writeMemBlock(gameDataCourse->mFlags, 4);
            for (s32 j = 0; j < 2; j++) {
                stream->writeU16(gameDataCourse->mMissNums[j]);
            }
            stream->writeS8(gameDataCourse->mGoalHeightRate);
            MysteryBoxData* mysteryBox = gameDataCourse->mMysteryBox;
            if (!mysteryBox) {
                KinopioHousePresentData* kinopioHousePresent = gameDataCourse->mKinopioHousePresent;
                if (!kinopioHousePresent) {
                    stream->writeU16(gameDataCourse->mBestTime);
                } else {
                    kinopioHousePresent->write(stream);
                }
            } else {
                mysteryBox->write(stream);
            }
        }
        courseNum = mCourseNum;
    }
    stream->writeS32(mMetMiiIndex);
    stream->writeS8((s8)mKinopioGameOverIndex);
    stream->writeMemBlock(&mMysteryBoxLongCoinFlags2, 2);
    stream->writeMemBlock(&mReserved, 1);
    stream->writeS16(mPlayerLeft);
    stream->writeS16(mCollectCoinNum);
    stream->writeMemBlock((void*)mReserved2, 0x18);
}

void sead::Stream::writeMemBlock(void* buffer, u32 size)
{
    sead::TextStreamFormat* format = mFormat;
    format->writeMemBlock(mSrc, (u8*)buffer, size);
}

void CourseSelectPlayer::hide()
{
    al::hideModelIfShow(mActor);
    al::setNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvHide);
}

void al::WipeSimple::tryStartOpen(s32 frameNum)
{
    if (mIsAlive && !al::isNerve((al::LiveActor*)this, &sWipeSimpleNrvOpen)) {
        mFrameNum = frameNum;
        al::startLayoutAnim(this, "End");
        al::setNerve((al::LiveActor*)this, &sWipeSimpleNrvOpen);
    }
}

void rp::startSaveDataSaveShowCompleted(const char* messageLabel)
{
    getGameDataHolder()->getCurrentFile()->mSaveTime.setNow();
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mSaveDataAccessSequence->startSave(messageLabel, true, false);
}

void rp::setCurrentCourseIndex(s32 courseIndex)
{
    getGameDataHolder()->getCurrentFile()->mCourseIndex = courseIndex;
}
