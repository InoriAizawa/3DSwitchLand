#include "Library/Nn/Dsp.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CfgCommands.hpp"
#include "Library/Nn/DecodeParam.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/DspConfig.hpp"
#include "Library/Nn/JpegEncoder.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "Types.hpp"

extern nn::fnd::IAllocator* sSystemAllocator;
extern s32 sRegisteredInterrupts;

bool nn::jpeg::JpegDecoder::setUp(void* output, u32 outputSize, void* data, u32 dataSize, s32 maxWidth, s32 maxHeight, JpegPixelFormat format, bool isThumbnail, bool isHeaderOnly, nn::jpeg::DecodeParam* param)
{
    s32 newError;
    __aeabi_memclr(this, 0x2370);
    if (!isHeaderOnly) {
        s32 v3 = maxWidth;
        s32 v4 = 0;
        if (v3 != v4) {
            v3 = maxHeight;
            v4 = 0;
            if (v3 != v4) {
                v3 = maxWidth;
                v4 = 0x10000;
            }
        }
        if ((u32)v3 < (u32)v4) {
            v3 = maxHeight;
            v4 = 0x10000;
        }
        if ((u32)v3 < (u32)v4) {
            if (((s32)output & 3) != 0) {
                if (mError != cJpegError_None) return false;
                mError = (JpegError)253;
                return false;
            }
            s32 stride = param->mStride;
            switch (format) {
            case cJpegPixelFormat_Yuyv422:
                stride &= ~1;
                break;
            case cJpegPixelFormat_Rgb565: case cJpegPixelFormat_Rgb888: case cJpegPixelFormat_Rgba8888: case cJpegPixelFormat_Bgr888: case cJpegPixelFormat_Abgr8888:
                break;
            case cJpegPixelFormat_Rgb565Block8: case cJpegPixelFormat_Bgr888Block8: case cJpegPixelFormat_Abgr8888Block8:
                stride &= ~7;
                break;
            default:
                if (mError != cJpegError_None) return false;
                goto L48;
            }
            mPixelFormat = format;
            u32 flags = param->mFlags;
            mFlags = flags;
            if ((s32)(flags & 2) != 0) {
                mRequiredWidth = maxWidth;
                mRequiredHeight = maxHeight;
            }
            mStride = stride;
            if ((u32)stride < (u32)maxWidth) stride = maxWidth;
            switch (format) {
            case cJpegPixelFormat_Yuyv422:
                stride = stride + 1 & ~1;
                break;
            case cJpegPixelFormat_Rgb565: case cJpegPixelFormat_Rgb888: case cJpegPixelFormat_Rgba8888: case cJpegPixelFormat_Bgr888: case cJpegPixelFormat_Abgr8888:
                break;
            case cJpegPixelFormat_Rgb565Block8: case cJpegPixelFormat_Bgr888Block8: case cJpegPixelFormat_Abgr8888Block8:
                stride = stride + 7 & ~7;
                break;
            default:
                stride = 0;
                break;
            }
            s32 alignedHeight = maxHeight;
            switch (format) {
            case cJpegPixelFormat_Yuyv422: case cJpegPixelFormat_Rgb565: case cJpegPixelFormat_Rgb888: case cJpegPixelFormat_Rgba8888: case cJpegPixelFormat_Bgr888: case cJpegPixelFormat_Abgr8888:
                break;
            case cJpegPixelFormat_Rgb565Block8: case cJpegPixelFormat_Bgr888Block8: case cJpegPixelFormat_Abgr8888Block8:
                alignedHeight = alignedHeight + 7 & ~7;
                break;
            default:
                alignedHeight = 0;
                break;
            }
            s32 pictureSize = nn::jpeg::calcPictureSize(stride, alignedHeight, format);
            if (pictureSize != 0 && (u32)pictureSize <= outputSize) goto L6F;
            if (mError != cJpegError_None) return false;
            newError = -4;
            goto L75;
        }
        if (mError != cJpegError_None) return false;
    L48:;
        mError = cJpegError_InvalidArgument;
        return false;
    }
L6F:;
    if ((s32)dataSize != 0) {
        mData = (u8*)data;
        mDataSize = dataSize;
        mDataLast = (u8*)((u8*)data + dataSize - 0x1);
        mOutput = (u8*)output;
        mOutputSize = outputSize;
        mMaxWidth = maxWidth;
        mMaxHeight = maxHeight;
        mIsThumbnail = isThumbnail;
        mIsHeaderOnly = isHeaderOnly;
        return true;
    }
    if (mError != cJpegError_None) return false;
    newError = -0x3C;
L75:;
    mError = (JpegError)newError;
    return false;
}

u64 nn::cfg::getTransferableIdWithoutUniqueId()
{
    s64 q1;
    q1 = nn::cfg::getTransferableId(0);
    u64 idLow = (s32)q1;
    s32 idHigh = (s32)(q1 >> 32);
    return join(idLow, idHigh);
}

u64 nn::cfg::getTransferableId(s32 uniqueId)
{
    s32 transferableId[3];
    s32 result = nn::cfg::ipcGetTransferableId(uniqueId, (s32*)transferableId);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    return join(transferableId[0], transferableId[1]);
}

nn::fnd::IAllocator* nn::init::getAllocator()
{
    return sSystemAllocator;
}

nn::os::BarrierScopedLock::~BarrierScopedLock()
{
    s32 lockValue;
    s32 isStoreFailed;
    s32 result;
    s32 v5;
    nn::os::CriticalSection* criticalSection = mCriticalSection;
    s32 lockCount = criticalSection->mLockCount - 1;
    criticalSection->mLockCount = lockCount;
    if (lockCount == 0) {
        criticalSection->mOwner = 0;
        do {
            lockValue = ldrex((s32)criticalSection);
            isStoreFailed = strex(-lockValue, (s32)criticalSection);
        } while (isStoreFailed != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-lockValue > 1) result = ::svc<0x22, 0x3f>(v5, sAddressArbiter, (s32)criticalSection, 0, 1, (s32)this, 0);
    }
}

nn::os::BarrierScopedLock::BarrierScopedLock(nn::os::CriticalSection* criticalSection)
{
    s32 isStoreFailed;
    mCriticalSection = criticalSection;
    if (tls() != criticalSection->mOwner) {
        s32 isLocked = 1;
        do {
            s32 lockValue = ldrex((s32)criticalSection);
            if (lockValue <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            isStoreFailed = strex(-lockValue, (s32)criticalSection);
        } while (isStoreFailed != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (isLocked != 0) {
            criticalSection->mOwner = tls();
        } else {
            criticalSection->enterImpl();
        }
    }
    criticalSection->mLockCount++;
}

void nn::snd::AdpcmContext::copy(const nn::snd::AdpcmContext& other)
{
    mPredictorScale = other.mPredictorScale;
    mPreviousSample = (u16)other.mPreviousSample;
    mSecondPreviousSample = (u16)other.mSecondPreviousSample;
}

s32 nn::dsp::convertAddressFromDsp(s32 dspAddress, s32* address)
{
    *address = -1;
    void* sDspComponent2 = sDspComponent;
    if (sDspComponent2) nn::dsp::ipcConvertProcessAddressFromDspDram((s32*)sDspComponent2, dspAddress, address);
    return (s32)(s32)0xC8A0A7F8;
}

s32 nn::dsp::readPipe(s32 pipe, s32 buffer, s32 size, u16* readSize)
{
    s32 result = (s32)(s32)0xC8A0A7F8;
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) {
        *readSize = 0;
    } else {
        result = nn::dsp::ipcReadPipeIfPossible((s32*)sDspComponent2, pipe, 0, buffer, size, readSize);
    }
    return result;
}

s32 nn::dsp::setSemaphore(u16 mask)
{
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::ipcSetSemaphore((s32*)sDspComponent2, mask);
}

s32 nn::dsp::writePipe(s32 pipe, s32 data, s32 size)
{
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::ipcWriteProcessPipe((s32*)sDspComponent2, pipe, data, size);
}

s32 nn::dsp::registerInterruptEvent(s32 event, s32 interrupt, s32 pipe)
{
    s32 newInterrupts;
    s32 result = (s32)(s32)0xC8A0A7F8;
    void* sDspComponent2 = sDspComponent;
    if (sDspComponent2) {
        s32 interruptBit = lsl(1, interrupt + pipe);
        s32 isRegistered = sRegisteredInterrupts & interruptBit;
        if (event == 0) {
            if (isRegistered == 0) return result;
            result = nn::dsp::ipcRegisterInterruptEvents((s32*)sDspComponent2, event, interrupt, pipe);
            newInterrupts = sRegisteredInterrupts & ~interruptBit;
        } else {
            if (isRegistered != 0) return result;
            result = nn::dsp::ipcRegisterInterruptEvents((s32*)sDspComponent2, event, interrupt, pipe);
            newInterrupts = sRegisteredInterrupts | interruptBit;
        }
        sRegisteredInterrupts = newInterrupts;
    }
    return result;
}

void nn::snd::MasterSettings::callAuxCallback(s32 bus, s32* samples)
{
    if (!mIsInitialized) return;
    sDspMasterSettings.callAuxCallback(bus, samples);
}

bool nn::snd::DspInterface::setAuxEnabled(s32 bus, bool isEnabled)
{
    s32 dirtyFlags;
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        nn::snd::DspConfig* config = mConfigs[mWriteSide];
        config->mIsAuxEnabled[bus] = isEnabled;
        if (bus == 0) {
            dirtyFlags = config->mDirtyFlags | 0x100;
        } else {
            if (bus != 1) goto L18;
            dirtyFlags = config->mDirtyFlags | 0x200;
        }
        config->mDirtyFlags = dirtyFlags;
    L18:;
        isLoaded = true;
    }
    return isLoaded;
}
