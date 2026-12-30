static s32 findPlayerIndex(s32 playerId)
{
    for (s32 i = 0; i < 7; i++) {
        if (sWaterSoundPlayerIds[i] == playerId) return i;
    }
    return -1;
}

void al::WaterSoundModifier::modify(al::Se* se)
{
    const al::SoundProperty* property = se->getProperty();
    if (!property || (property->mBitFlag & 2) == 0) {
        s32 index = findPlayerIndex(se->getPlayerId());
        if (index >= 0) se->addVolumeControl(mUnderWaterControls->mVolumeControls.unsafeAt(index));
    }
    if (property && (property->mBitFlag & 4) != 0) {
        s32 index = findPlayerIndex(se->getPlayerId());
        if (index >= 0) se->addVolumeControl(mAboveWaterControls->mVolumeControls.unsafeAt(index));
    }
}
