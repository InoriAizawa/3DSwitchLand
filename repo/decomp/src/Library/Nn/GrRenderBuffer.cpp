#include "Library/Nn/DspDebugInfo.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nn::gr::RenderBuffer::RenderBuffer()
{
    mColorAddress = 0;
    mColorFormat = 0;
    mIsBlock32 = false;
    mColorHeight = 0x190;
    mColorWidth = 0xF0;
    s32* clearColorPos = &mColorHeight;
    s32 i = 2;
    unk20 = this;
    do {
        (f32&)clearColorPos[1] = 0.0f;
        clearColorPos = &clearColorPos[2];
        i--;
        (f32&)*clearColorPos = 0.0f;
    } while (i != 0);
    mDepthAddress = 0;
    mDepthFormat = 3;
    mDepthHeight = 0x190;
    mDepthWidth = 0xF0;
    mClearDepth = 1.0f;
    mClearStencil = 0;
    unk3C = this;
    mHeight = 0x190;
    mWidth = 0xF0;
}

void nn::snd::VoiceManager::setDspDebugInfo(nn::snd::DspDebugInfo* info)
{
    memcpy(&mDspDebugInfo, info, 0x260);
}

s32 nn::snd::VoiceManager::getDspCycles()
{
    return mDspDebugInfo.mDspCycles;
}
