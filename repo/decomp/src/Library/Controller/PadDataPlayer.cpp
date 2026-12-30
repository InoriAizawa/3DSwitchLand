#include "Library/Controller/PadDataFrame.hpp"

#include "Library/Controller/PadDataPlayer.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::PadDataPlayer::readNext(al::PadDataFrame* out)
{
    if (!mIsEnd) {
        s32 index = mIndex;
        al::PadDataFrame* padDataFrame = &mFrames[index];
        mIndex = index + 1;
        out->unk0 = padDataFrame->unk0;
        field<s32>(out, 0x4) = field<s32>(padDataFrame, 0x4);
        field<s32>(out, 0x8) = field<s32>(padDataFrame, 0x8);
        field<s32>(out, 0xC) = field<s32>(padDataFrame, 0xC);
        if (mFrames[mIndex].unk0 == -1) mIsEnd = true;
    }
}

al::PadDataPlayer::PadDataPlayer()
{
    mFrames = NULL;
    mIndex = 0;
    mIsEnd = false;
    al::findOrCreateResource("ObjectData/PadData");
}

void al::PadDataPlayer::end()
{

}

s32 al::PadDataPlayer::getRestNum()
{
    return mFrameNum - mIndex;
}

bool al::PadDataPlayer::isEnd()
{
    return mIsEnd;
}
