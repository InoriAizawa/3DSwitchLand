#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::snd::DspInterface::setUpSharedMemory(bool isWakeUp, s32 a2, nn::os::CriticalSection* a3)
{
    s32 addressTables[15];
    s32 mixBuffers[2];
    s32 adpcmCoefs[2];
    s32 voiceStatuses[2];
    s32 voiceConfigs[2];
    u16 readSize;
    u16 addressNum;
    s32 dspAddresses[8];
    s32 command[1];
    s32 v24;
    if (!mIsInitialized) {
        if (!isWakeUp) {
            field<u16>(command, 0x0) = 0;
        } else {
            field<u16>(command, 0x0) = 2;
            memcpy(mStatuses[0], &mSavedStatus, 0x1080);
            set_cp15<7, 10, 0, 4>(0);
        }
        nn::dsp::writePipe(2, (s32)command, 4);
        nn::dsp::setSemaphore(0x4000);
        waitForSync();
        nn::dsp::readPipe(2, (s32)&addressNum, 2, &readSize);
        nn::dsp::readPipe(2, (s32)dspAddresses, 0xFFFF & addressNum << 1, &readSize);
        addressTables[0] = (s32)mFrameCounters;
        addressTables[1] = (s32)voiceConfigs;
        addressTables[2] = (s32)voiceStatuses;
        addressTables[3] = (s32)adpcmCoefs;
        addressTables[4] = (s32)mConfigs;
        addressTables[5] = (s32)mStatuses;
        addressTables[7] = (s32)mixBuffers;
        addressTables[8] = (s32)mCompressorTables;
        addressTables[9] = (s32)mDebugInfos;
        addressTables[10] = (s32)((u8*)this + 0x1320);
        addressTables[6] = (s32)mFinalSamples;
        addressTables[11] = (s32)((u8*)this + 0x1328);
        addressTables[12] = (s32)((u8*)this + 0x1330);
        addressTables[13] = (s32)((u8*)this + 0x1338);
        addressTables[14] = (s32)((u8*)this + 0x1340);
        for (s32 i = 0; i < addressNum; i++) {
            s32 dspAddress = (s32)dspAddresses + (i << 1);
            nn::dsp::convertAddressFromDsp(field<u16>(dspAddress, 0x0), (s32*)addressTables[i]);
            nn::dsp::convertAddressFromDsp(field<u16>(dspAddress, 0x0) | 0x10000, (s32*)(addressTables[i] + 4));
        }
        mMixBuffers[0] = (s32*)field<s32>(mixBuffers, 0x0);
        mMixBuffers[1] = (s32*)(field<s32>(mixBuffers, 0x0) + 0xA00);
        mMixBuffers[2] = (s32*)field<s32>(mixBuffers, 0x4);
        mMixBuffers[3] = (s32*)(field<s32>(mixBuffers, 0x4) + 0xA00);
        s32 j = 0;
        do {
            s32 v18 = j * 3;
            s32 v19 = (s32)((u8*)this + j * 4 + 0x1000);
            field<s32>(v19, 0xB0) = field<s32>(voiceConfigs, 0x0) + (v18 << 6);
            field<s32>(v19, 0x170) = field<s32>(voiceStatuses, 0x0) + (v18 << 2);
            field<s32>(v19, 0x230) = field<s32>(adpcmCoefs, 0x0) + (j << 5);
            field<s32>(v19, 0x110) = field<s32>(voiceConfigs, 0x4) + (v18 << 6);
            field<s32>(v19, 0x1D0) = field<s32>(voiceStatuses, 0x4) + (v18 << 2);
            s32 v20 = field<s32>(adpcmCoefs, 0x4) + (j << 5);
            j++;
            field<s32>(v19, 0x290) = v20;
        } while (j < 0x18);
        nn::dsp::setSemaphore(0x4000);
        mFrameId = 4;
        *mFrameCounters[0] = 4;
        mFrameId++;
        s32 signalResult = ::svc<0x18, 0x1>(v24, mSemaphoreEvent);
        if ((s32)((u32)signalResult >> 0x1F) != 0) nn::err::handleFailedResult(signalResult);
        s32 side = mFrameId & 1;
        mWriteSide = side;
        mReadSide = side;
        mIsInitialized = true;
    }
}
