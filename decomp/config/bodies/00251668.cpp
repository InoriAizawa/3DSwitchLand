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
