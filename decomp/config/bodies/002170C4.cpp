void MysteryBoxData::write(sead::Stream* stream)
{
    stream->writeMemBlock(this, 0x60);
    stream->writeS8(mStageType);
    stream->writeS8(mStarNum);
    stream->writeU8(mIsEmpty);
    stream->writeU64(*(u64*)&mTime);
}
