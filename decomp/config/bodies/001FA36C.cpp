// How many frames of the sound processor (4.888 ms, 160 samples) a time takes. The game takes at least 4.888 ms,
// but the console rounds toward zero, and so that comes out as no frame at all.
static s32 framesOf(u32 milliSeconds)
{
    return milliSeconds > 4.888f ? (u32)(milliSeconds * 0.20458265f) : 0;
}

// Both channels' lines, and room to align them.
s32 nn::snd::SoftwareReverb::getWorkBufferSize()
{
    s32 length = framesOf(mParam.mEarlyReflectionTime) * 160 + framesOf(mParam.mPreDelayTime) * 160;
    length += mFilterSize.mCombLengths[0] + mFilterSize.mCombLengths[1] + mFilterSize.mAllPassLength;
    return length * sizeof(s32) * 2 + 32;
}
