static f32 clampRate(f32 rate, f32 minRate, f32 maxRate)
{
    if (rate < minRate) return minRate;
    if (rate > maxRate) return maxRate;
    return rate;
}

void PlayerSound::update()
{
    PlayerModel* model = mModelHolder->mModels[mModelHolder->mFigure];
    f32 frame = al::getSklAnimFrame(model, 0);
    f32 frameRate = al::getSklAnimFrameRate(model, 0);
    PlayerConst* playerConst = rp::getPlayerConst();
    if (!al::isEqualString(al::getPlayingActionName(model), "Move") && !al::isEqualString(al::getPlayingActionName(model), "LuigiMove")) {
        mLastMoveFrame = -1.0f;
    } else {
        f32 pitch;
        f32 volume;
        if (mInput->isHoldDash()) {
            pitch = clampRate(playerConst->getDashSePitchOffset() + (data_003EFAD8 + frameRate * data_003EFADC), 0.3f, 2.0f);
            volume = clampRate(playerConst->getDashSeVolumeOffset() + (data_003EFAD0 + frameRate * data_003EFAD4), 0.0f, 2.0f);
        } else {
            pitch = clampRate(data_003EFAD8 + frameRate * data_003EFADC - playerConst->getWalkSePitchOffset(), 0.3f, 2.0f);
            volume = clampRate(playerConst->getWalkSeVolumeRate() * (data_003EFAD0 + frameRate * data_003EFAD4), 0.0f, 2.0f);
        }

        if (isPassFrame(0)) {
            al::startSeByNameWithPitchAndVolume(model, "SePmFootNoteR", pitch, volume);
        } else if (isPassFrame(15)) {
            al::startSeByNameWithPitchAndVolume(model, "SePmFootNoteL", pitch, volume);
        } else if (isPassFrame(5)) {
            al::startSeByNameWithPitchAndVolume(model, "SePmFootNoteRAdd", pitch, volume);
        } else if (isPassFrame(20)) {
            al::startSeByNameWithPitchAndVolume(model, "SePmFootNoteLAdd", pitch, volume);
        }
        mLastMoveFrame = frame;
    }

    mIsInWater = al::isInWater(al::getTrans(model));
    if (mIsInWater) al::holdSeByName(model, "SeAtLvInWater", 2);
    rp::setBgmInWater(mIsInWater);
    if (mIsInWater != mIsInWaterBefore) {
        if (al::isExistSceneAudio()) {
            al::WaterSoundModifier* soundModifier = al::getSceneAudio()->mSoundModifier;
            if (soundModifier) soundModifier->setInWater(mIsInWater);
        }
        mIsInWaterBefore = mIsInWater;
    }
}
