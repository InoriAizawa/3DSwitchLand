#include "Library/Nn/AppletSession.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sound/MicInput.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

extern u8 data_0041F000[];

void al::MicInput::update()
{
    if (mIsSampling) {
        if (!mIsStopFailed) {
            if (mIsStartFailed) {
                mIsSampling = true;
                s32 startResult = nn::mic::StartSampling(3, 3, 0, mSampleNum << 1, true);
                if ((startResult & (s32)0x80000000) >= 0) {
                    mIsStartFailed = false;
                    s32 addressResult = nn::mic::GetLastSamplingAddress(&mCurrentAddress);
                    if ((s32)((u32)addressResult >> 0x1F) != 0) {
                        nn::dbg::callResultPanicHandler(addressResult, (const char*)data_003A2A94, 0, (const char*)data_003A2A94);
                        nn::dbg::Break(0);
                    }
                    mPrevAddress = mCurrentAddress;
                } else {
                    if (startResult != (s32)(s32)0xC9408C01 && (s32)((u32)startResult >> 0x1F) != 0) {
                        nn::dbg::callResultPanicHandler(startResult, (const char*)data_003A2A94, 0, (const char*)data_003A2A94);
                        nn::dbg::Break(0);
                    }
                    mIsStartFailed = true;
                }
            }
            mPrevAddress = mCurrentAddress;
            s32 addressResult2 = nn::mic::GetLastSamplingAddress(&mCurrentAddress);
            if ((s32)((u32)addressResult2 >> 0x1F) != 0) {
                nn::dbg::callResultPanicHandler(addressResult2, "", 0, "");
                nn::dbg::Break(0);
            }
        } else {
            mIsStartFailed = false;
            s32 stopResult = func_001F5BE0();
            if ((stopResult & (s32)0x80000000) >= 0) {
                mIsSampling = false;
            } else {
                if (stopResult != (s32)(s32)0xC9408C01 && (s32)((u32)stopResult >> 0x1F) != 0) {
                    nn::dbg::callResultPanicHandler(stopResult, (const char*)data_003A2A94, 0, (const char*)data_003A2A94);
                    nn::dbg::Break(0);
                }
                mIsStopFailed = true;
            }
        }
    }
}

al::MicInput::MicInput(u32 bufferSize)
{
    mSampleNum = 0;
    mIsSampling = false;
    mIsStartFailed = false;
    mIsStopFailed = false;
    mNoiseMin = 0;
    mNoiseMax = 0;
    mPrevAmpGain = 0x37;
    mBufferSize = bufferSize;
    mBuffer = (u8*)data_0041F000;
    mPrevAddress = (s32)data_0041F000;
    mCurrentAddress = (s32)data_0041F000;
}
