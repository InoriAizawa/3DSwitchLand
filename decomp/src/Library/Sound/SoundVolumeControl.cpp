#include "Library/Sound/SoundVolumeControlParts.hpp"

#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Sound/SePauseHold.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

al::SoundControlParam* al::SoundVolumeControl::getParam()
{
    return &mParam;
}

bool al::SoundVolumeControl::addParent(al::SoundVolumeControl* parent)
{
    s32 isAdded;
    s32 i = 0;
    s32 parentNum = mParentNum;
    if (parentNum > 0) {
        al::SoundVolumeControlLink* parents = mParents;
        s32 maxParentNum = mMaxParentNum;
        s32 firstParentIndex = mFirstParentIndex;
        for (;;) {
            s32 ringIndex = firstParentIndex + i;
            if (maxParentNum <= ringIndex) ringIndex -= maxParentNum;
            if (parents[ringIndex].mControl == parent) break;
            i++;
            if (parentNum <= i) goto L15;
        }
        if (i >= 0) {
            isAdded = 0;
            return isAdded;
        }
    }
L15:;
    s32 maxParentNum2 = mMaxParentNum;
    if (parentNum < maxParentNum2) {
        mParentNum = parentNum + 1;
        al::SoundVolumeControlLink* parents2 = mParents;
        s32 newIndex = parentNum + mFirstParentIndex;
        if (newIndex >= maxParentNum2) newIndex -= maxParentNum2;
        al::SoundVolumeControlLink* newLink = &parents2[newIndex];
        newLink->mControl = parent;
        newLink->mChangeCount = 0;
    }
    isAdded = 1;
    return isAdded;
}

void al::SoundVolumeControl::setChanged()
{
    mIsChanged = true;
}

al::SoundControlParam::SoundControlParam()
{
    s32 i = 0;
    mVolume = 1.0f;
    mPitch = 1.0f;
    mLpfFreq = 0.0f;
    mIsPause = false;
    mPauseFadeFrames = -1;
    mResumeFadeFrames = -1;
    mPauseHoldFrames = -1;
    do {
        void* p = operator new(4);
        s32 v2 = (s32)((u8*)this + i * 4);
        if (p) field<f32>(p, 0x0) = 0.0f;
        i++;
        field<s32>(v2, 0xC) = (s32)p;
    } while (i < 2);
    if (mVolume != 1.0f) mVolume = 1.0f;
    if (mPitch != 1.0f) mPitch = 1.0f;
    if (mLpfFreq != 0.0f) mLpfFreq = 0.0f;
    f32* fxSends = mFxSends[0];
    if (*fxSends != 0.0f) *fxSends = 0.0f;
    f32* fxSends2 = mFxSends[1];
    if (*fxSends2 != 0.0f) *fxSends2 = 0.0f;
    if (mIsPause) mIsPause = false;
    if (mPauseFadeFrames != -1) mPauseFadeFrames = -1;
    if (mResumeFadeFrames != -1) mResumeFadeFrames = -1;
    mPauseHoldFrames = -1;
}

void al::SoundControlParam::reset()
{
    if (mVolume != 1.0f) mVolume = 1.0f;
    if (mPitch != 1.0f) mPitch = 1.0f;
    if (mLpfFreq != 0.0f) mLpfFreq = 0.0f;
    f32* fxSends = mFxSends[0];
    if (*fxSends != 0.0f) *fxSends = 0.0f;
    f32* fxSends2 = mFxSends[1];
    if (*fxSends2 != 0.0f) *fxSends2 = 0.0f;
    if (mIsPause) mIsPause = false;
    if (mPauseFadeFrames != -1) mPauseFadeFrames = -1;
    if (mResumeFadeFrames != -1) mResumeFadeFrames = -1;
    mPauseHoldFrames = -1;
}

void al::SoundVolumeControl::resetParam()
{
    getParam()->reset();
    setChanged();
}

al::SoundVolumeControl::SoundVolumeControl(s32 maxParentNum)
{
    mParents = NULL;
    mMaxParentNum = 0;
    mFirstParentIndex = 0;
    mParentNum = 0;
    mIsChanged = false;
    mChangeCount = 0;
    if (maxParentNum > 0) {
        void* p3 = allocFromHeap(maxParentNum << 3, NULL, 4);
        if (p3) constructArray(p3, (void*)&construct<al::SoundVolumeControlLink>, 8, maxParentNum);
        if (p3) {
            mParentNum = 0;
            mParents = (al::SoundVolumeControlLink*)p3;
            mMaxParentNum = maxParentNum;
            mFirstParentIndex = 0;
        }
    }
    resetParam();
    mCombinedParam.reset();
    mIsChanged = false;
    mChangeCount = 0;
}

al::SoundControlParam* al::SoundVolumeControl::getParamConst()
{
    return &mParam;
}
