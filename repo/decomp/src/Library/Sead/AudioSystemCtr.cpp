#include "Library/Sead/AudioSystemCtr.hpp"

#include "Enemy/KuriboTowerChildFollow.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflManager.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/BiquadFilterCoefs.hpp"
#include "Library/Nn/CfgCommands.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/DspConfig.hpp"
#include "Library/Nn/DspStatus.hpp"
#include "Library/Nn/DspVoiceConfig.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/LowPassFilterCoefs.hpp"
#include "Library/Nn/NngxTextureUnit.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SndAllocVoice.hpp"
#include "Library/Nn/SndDspInterfaceMasterParam.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndOutputMode.hpp"
#include "Library/Nn/SndSendParameter.hpp"
#include "Library/Nn/SndSleep.hpp"
#include "Library/Nn/SndSoftwareReverb.hpp"
#include "Library/Nn/SndSoundThreadTick.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nn/SndVoiceState.hpp"
#include "Library/Nn/SndWaitForDspSync.hpp"
#include "Library/Nn/SndWaveBufferStatus.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/DisposeCallback.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/InternalPoolImpl.hpp"
#include "Library/Nw/LfoTarget.hpp"
#include "Library/Nw/LinkListConstruct.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SoundArchiveLoaderItem.hpp"
#include "Library/Nw/SoundThreadInstance.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/SoundUtilCalc.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/TaskThread.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/S_003F9428.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/S_00430E34.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern s32 data_003A20D4;
extern s32 data_003A276C;
extern s32 sSndCyclesPerRate[3][2];
extern s32 sSndInterpolationCycles[3][2];
extern s32 sSndFilterCycles[4][2];
extern u8 data_003D907C[];
extern nn::applet::SleepHandler* sLastSleepHandler;
extern u8 data_003E2684[];
extern u8 data_003E31B0[];
extern bool sIsSoundThreadCreated;
extern bool sIsDriverCommandInitialized;
extern s32 sSoundVoiceNum;
extern s32 sChannelManagerGuard;
extern s32 sTaskDriverCommandManagerGuard;
extern s32 sTaskManagerGuard;
extern s32 sMultiVoiceManagerGuard;
extern nw::snd::internal::driver::ChannelManager sChannelManager;
extern nw::snd::internal::DriverCommandManager sTaskDriverCommandManager;
extern u8 data_00425C26[];
extern nw::snd::internal::TaskManager sTaskManager;
extern nw::snd::internal::driver::MultiVoiceManager sMultiVoiceManager;
extern nn::snd::FxManager sFxManager;
extern nn::snd::FxConfigs sFxConfigs;
extern nn::snd::DspMasterParam sDspMasterParam;
extern u16 data_0042AEBE;
extern S_00430E34* data_00430E34;

void nw::snd::internal::TaskManager::initialize()
{
    s32 v2;
    do {
        s32 v = ldrex((s32)&mLock);
        v2 = strex(1, (s32)&mLock);
    } while (v2 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
    mQueue.initialize(&mQueueBuffer[0], 32);
}

void nn::cfg::finalize()
{
    s32 v2;
    s32 sCfgInitializeCount2 = sCfgInitializeCount;
    if (sCfgInitializeCount2 > 0) {
        sCfgInitializeCount2--;
        sCfgInitializeCount = sCfgInitializeCount2;
    }
    if (sCfgInitializeCount2 != 0) return;
    if (!sIsCfgInitialized) return;
    sIsCfgInitialized = false;
    s32 sCfgSession2 = sCfgSession;
    if (sCfgSession2 != 0) {
        s32 result = ::svc<0x23, 0x1>(v2, sCfgSession2);
        if ((s32)((u32)result >> 0x1F) != 0) {
            nn::dbg::callResultPanicHandler(result, "", 0, "");
            nn::dbg::Break(0);
        }
        sCfgSession = data_003A20D4;
    }
}

s32 nn::dsp::initialize()
{
    s32 result;
    if (!sDspComponent) {
        result = nn::srv::initialize();
        if ((s32)((u32)result >> 0x1F) == 0) {
            result = nn::srv::GetServiceHandle(&sDspSession, "dsp::DSP", strlen("dsp::DSP"), 0);
            if ((s32)((u32)result >> 0x1F) == 0) {
                sDspComponent = (void*)data_003E2684;
                (s32&)data_003E2684 = sDspSession.mValue;
                s32 i = 0;
                s32 j = 8;
                do {
                    sDspOrderToWaitForFinalizeCallbacks[i] = 0;
                    sDspWakeUpCallbacks[i] = 0;
                    sDspSleepCallbacks[i] = 0;
                    j--;
                    i++;
                } while (j != 0);
                sIsDspComponentLoaded = false;
                sDspComponentData = 0;
                sDspComponentSize = 0;
                sDspProgramMask = 0;
                sDspDataMask = 0;
                sIsDspSleeping = false;
                nn::applet::registerSleepHandler(&sDspSleepHandler);
                return 0;
            }
        }
    } else {
        result = 0;
    }
    return result;
}

s32 nn::dsp::flushDataCache(void* address, s32 size)
{
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::ipcFlushDataCache((s32*)sDspComponent2, data_003A2768, address, size);
}

s32 nn::dsp::isRecvDataReady(s32 index, bool* isReady)
{
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::ipcIsRecvDataReady((s32*)sDspComponent2, index, isReady);
}

s32 nn::dsp::unloadComponent()
{
    s32 result = 0;
    if (sIsDspComponentLoaded) {
        result = nn::dsp::ipcUnloadComponent((s32*)sDspComponent);
        sIsDspComponentLoaded = false;
    }
    return result;
}

s32 nn::dsp::loadDefaultComponent()
{
    sDspComponentData = (s32)data_003E31B0;
    sDspComponentSize = 0xBE44;
    sDspProgramMask = 0xFF;
    sDspDataMask = 0xFF;
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2 || sIsDspComponentLoaded) return (s32)(s32)0xC8A0A7FC;
    return nn::dsp::ipcLoadComponent((s32*)sDspComponent2, (s32)data_003E31B0, 0xBE44, 0xFF, 0xFF, &sIsDspComponentLoaded);
}

s32 nn::dsp::setSemaphoreMask(s32 mask)
{
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::ipcSetSemaphoreMask((s32*)sDspComponent2, mask);
}

s32 nn::dsp::getSemaphoreEvent(s32* event)
{
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::ipcGetSemaphoreEvent((s32*)sDspComponent2, event);
}

bool nn::dsp::unregisterSleepCallbacks(s32 sleep)
{
    s32 i = 0;
    while (sDspSleepCallbacks[i] != sleep) {
        i++;
        if (i >= 8) return false;
    }
    sDspSleepCallbacks[i] = 0;
    sDspWakeUpCallbacks[i] = 0;
    sDspOrderToWaitForFinalizeCallbacks[i] = 0;
    return true;
}

bool nn::dsp::registerSleepCallbacks(s32 sleep, s32 wakeUp, s32 orderToWaitForFinalize)
{
    for (s32 i = 0; i < 8; i++) {
        if (sDspSleepCallbacks[i] == 0) {
            sDspSleepCallbacks[i] = sleep;
            sDspWakeUpCallbacks[i] = wakeUp;
            sDspOrderToWaitForFinalizeCallbacks[i] = orderToWaitForFinalize;
            return true;
        }
    }
    return false;
}

// When the console goes to sleep: calls the callbacks and takes the program out of the DSP.
void nn::dsp::enterSleep()
{
    s32 isAwake = sIsDspComponentLoaded & ~sIsDspSleeping;
    if (isAwake != 0) {
        for (s32 i = 0; i < 8; i++) {
            s32 sDspSleepCallbacks2 = sDspSleepCallbacks[i];
            if (sDspSleepCallbacks2 != 0) ((void (*)())sDspSleepCallbacks2)();
        }
        if (sIsDspComponentLoaded) {
            nn::dsp::ipcUnloadComponent((s32*)sDspComponent);
            sIsDspComponentLoaded = false;
        }
        isAwake = 1;
        sIsDspSleeping = isAwake;
    }
    sIsDspWakeUpPending = isAwake;
}

s32 nn::dsp::ipcSetSemaphore(s32* session, u16 mask)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x70040;
    field<u16>(tls(), 0x84) = mask;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::dsp::ipcFlushDataCache(s32* session, s32 process, void* address, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x90) = process;
    field<s32>(tls(), 0x84) = (s32)address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0;
    field<s32>(tls(), 0x80) = 0x130082;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::dsp::ipcIsRecvDataReady(s32* session, u16 index, bool* isReady)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20040;
    field<u16>(tls(), 0x84) = index;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *(u8*)isReady = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::dsp::ipcSetSemaphoreMask(s32* session, u16 mask)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x170040;
    field<u16>(tls(), 0x84) = mask;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::dsp::ipcWriteProcessPipe(s32* session, s32 pipe, s32 data, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x84) = pipe;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0x400 | size << 0xE | 2;
    field<s32>(tls(), 0x90) = data;
    field<s32>(tls(), 0x80) = 0xD0082;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::dsp::ipcGetHeadphoneStatus(s32* session, bool* isConnected)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x1F0000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *(u8*)isConnected = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::dsp::ipcReadPipeIfPossible(s32* session, s32 pipe, s32 peer, s32 buffer, u16 size, u16* readSize)
{
    s32 args[] = { size, (s32)readSize };
    s32 v6;
    s32 v = field<s32>(args, 0x4);
    field<s32>(tls(), 0x84) = pipe;
    field<s32>(tls(), 0x88) = peer;
    field<s32>(tls(), 0x80) = 0x1000C0;
    u16 v2 = field<u16>(args, 0x0);
    field<u16>(tls(), 0x8C) = v2;
    s32 savedDescriptor = field<s32>(tls(), 0x180);
    s32 savedBuffer = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | v2 << 0xE | 2;
    field<s32>(tls(), 0x184) = buffer;
    s32 result = ::svc<0x32, 0x1>(v6, *session);
    field<s32>(tls(), 0x180) = savedDescriptor;
    field<s32>(tls(), 0x184) = savedBuffer;
    if ((result & (s32)0x80000000) >= 0) {
        field<u16>(v, 0x0) = field<u16>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::dsp::ipcInvalidateDataCache(s32* session, s32 process, void* address, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x90) = process;
    field<s32>(tls(), 0x84) = (s32)address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0;
    field<s32>(tls(), 0x80) = 0x140082;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::dsp::ipcGetSemaphoreEvent(s32* session, s32* event)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x160000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *event = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::dsp::ipcRegisterInterruptEvents(s32* session, s32 event, s32 interrupt, s32 pipe)
{
    s32 v2;
    field<s32>(tls(), 0x90) = event;
    field<s32>(tls(), 0x84) = interrupt;
    field<s32>(tls(), 0x88) = pipe;
    field<s32>(tls(), 0x8C) = 0;
    field<s32>(tls(), 0x80) = 0x150082;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::dsp::ipcConvertProcessAddressFromDspDram(s32* session, s32 dspAddress, s32* address)
{
    s32 v2;
    field<s32>(tls(), 0x84) = dspAddress;
    field<s32>(tls(), 0x80) = 0xC0040;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *address = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::dsp::ipcRecvData(s32* session, u16 index, u16* data)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x10040;
    field<u16>(tls(), 0x84) = index;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *data = field<u16>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

void sead::AudioSystemCtr::finalizeNnSnd()
{
    s32 v8;
    nn::snd::finalize();
    nn::dsp::unloadComponent();
    if (sDspComponent) {
        nn::applet::unregisterSleepHandler(&sDspSleepHandler);
        s32 v7 = svc<0x23, 0x1>(v8, sDspSession.mValue);
        sDspSession.mValue = data_003A276C;
        sDspComponent = NULL;
    }
}

s32 sead::AudioSystemCtr::initializeNnSnd()
{
    s32 result;
    nn::dsp::initialize();
    nn::dsp::loadDefaultComponent();
    if (!sIsSndInitialized) {
        result = nn::srv::initialize();
        if ((s32)((u32)result >> 0x1F) == 0) {
            result = sDspInterface.initialize(false);
            if ((s32)((u32)result >> 0x1F) == 0) {
                if ((nn::dsp::getHeadphoneStatus(&sIsSndHeadphoneConnected) & (s32)0x80000000) < 0) sIsSndHeadphoneConnected = false;
                sMasterSettings.setHeadphoneConnected(sIsSndHeadphoneConnected);
                sVoiceManager.initialize();
                sMasterSettings.initialize();
                nn::snd::FxManager::getInstance()->initialize();
                nn::dsp::registerSleepCallbacks((s32)&nn::snd::sleep, (s32)&nn::snd::wakeUp, (s32)&nn::snd::orderToWaitForFinalize);
                sIsSndSleeping = false;
                sIsSndSleepRequested = false;
                sIsSndWaitingForFinalize = false;
                sIsSndParameterSent = true;
                sIsSndInitialized = true;
                return 0;
            }
        }
    } else {
        result = 0x820ABF9;
    }
    return result;
}

nn::snd::WaveBuffer::WaveBuffer()
{

}

void nn::snd::clearAuxEffects(s32 bus)
{
    sMasterSettings.clearAuxEffects(bus);
}

s32 nn::snd::FxManager::getRequiredDspCycles()
{
    s32 cycles = 0;
    s32 v2 = cycles;
    do {
        bool* p = &mIsDelayUsed[(s8)v2];
        bool* p2 = &mIsReverbUsed[(s8)v2];
        v2++;
        cycles = cycles + ((p[4] ? p[8] : 0) * 0x271 << 4) + ((p2[4] ? p2[8] : 0) * 0x271 << 6);
    } while (v2 < 2);
    return cycles;
}

s32 nn::snd::getDspCycles()
{
    return sVoiceManager.getDspCycles();
}

// With all voices in use, takes away the one with the lowest priority, unless that is higher than the new one's.
nn::snd::Voice* nn::snd::VoiceManager::alloc(s32 priority, s32 callback, s32 callbackArg)
{
    s32 v16;
    s32 v17;
    s32 v;
    s32 v18;
    s32 v19;
    s32 isLocked;
    s32 v23;
    s32 v24;
    s32 v26;
    if ((u32)priority < 0x8000) {
        if (tls() != mLock.mOwner) {
            for (;;) {
                v = ldrex((s32)&mLock);
                if (v > 0) {
                    s32 v3 = strex(-v, (s32)&mLock);
                    if (v3 != 0) continue;
                    break;
                }
                clrex();
                isLocked = 0;
            L16:;
                set_cp15<7, 10, 0, 4>(0);
                if (isLocked != 0) {
                    mLock.mOwner = tls();
                    goto L1D;
                }
                mLock.enterImpl();
                goto L1D;
            }
            isLocked = 1;
            goto L16;
        }
    L1D:;
        mLock.mLockCount++;
        if (nn::snd::countOneBits(mUsedMask) == 0x18) {
            nn::snd::Voice* last = mLast;
            s32 lastPriority = last->mPriority;
            if (lastPriority - 0x7F00 == 0xFF || lastPriority > priority) {
                s32 v22 = mLock.mLockCount - 1;
                mLock.mLockCount = v22;
                if (v22 != 0) return NULL;
                mLock.mOwner = 0;
                do {
                    v23 = ldrex((s32)&mLock);
                    v24 = strex(-v23, (s32)&mLock);
                } while (v24 != 0);
                set_cp15<7, 10, 0, 4>(0);
                if (-v23 <= 1) return NULL;
                s32 v25 = ::svc<0x22, 0x3f>(v26, sAddressArbiter, (s32)&mLock, 0, 1, (s32)&mLock, (s32)this);
                return NULL;
            }
            s32 lastCallback = last->mCallback;
            s32 lastCallbackArg = last->mCallbackArg;
            free(last);
            if (lastCallback != 0) ((void (*)(s32, s32))lastCallback)((s32)last, lastCallbackArg);
        }
        s32 usedMask = mUsedMask;
        nn::snd::Voice* voice = NULL;
        s32 index = 0x1F - clz(usedMask + 1 & ~usedMask);
        if (index != -1) {
            if (index >= 0x18) goto L63;
        } else if (index >= -1) {
            goto L63;
        }
        mUsedMask = usedMask | lsl(1, index);
        mUsedCount++;
        voice = mVoices[index];
        voice->initialize();
    L63:;
        voice->mPriority = priority;
        nn::snd::Voice* other = mFirst;
        if (!other) {
            voice->mPrev = NULL;
            mFirst = voice;
            voice->mNext = NULL;
            mLast = voice;
        } else {
            while (other->mPriority > priority) {
                nn::snd::Voice* next = other->mNext;
                if (!next) {
                    other->mNext = voice;
                    voice->mPrev = other;
                    voice->mNext = NULL;
                    mLast = voice;
                    goto L80;
                }
                other = next;
            }
            nn::snd::Voice* prev = other->mPrev;
            voice->mPrev = prev;
            voice->mNext = other;
            if (!prev) {
                voice->mPrev = NULL;
                mFirst = voice;
            } else {
                prev->mNext = voice;
            }
            other->mPrev = voice;
        }
    L80:;
        s32 lockCount = mLock.mLockCount - 1;
        mLock.mLockCount = lockCount;
        if (lockCount == 0) {
            mLock.mOwner = 0;
            do {
                v16 = ldrex((s32)&mLock);
                v17 = strex(-v16, (s32)&mLock);
            } while (v17 != 0);
            set_cp15<7, 10, 0, 4>(0);
            if (-v16 > 1) v18 = ::svc<0x22, 0x3f>(v19, sAddressArbiter, (s32)&mLock, 0, 1, (s32)voice, (s32)this);
        }
        voice->mImpl->setState(cSndVoiceState_Pause);
        nn::snd::VoiceImpl* impl = voice->mImpl;
        impl->mSyncCount = (u16)impl->mSyncCount + 1;
        voice->mCallback = callback;
        voice->mCallbackArg = callbackArg;
        return voice;
    }
    return NULL;
}

void nn::snd::VoiceManager::initialize()
{
    s32 v2;
    mFirst = NULL;
    mLast = NULL;
    mUsedMask = 0;
    mUsedCount = 0;
    do {
        s32 v = ldrex((s32)&mLock);
        v2 = strex(1, (s32)&mLock);
    } while (v2 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
}

// Moves the voice to its new place in the list, which is in order of priority.
void nn::snd::VoiceManager::changePriority(nn::snd::Voice* voice, s32 priority)
{
    s32 v5;
    s32 v9;
    s32 v10;
    s32 isLocked = 1;
    s32 v2 = tls();
    s32 v3 = mLock.mOwner;
    if (v2 != v3) {
        do {
            s32 v4 = ldrex((s32)&mLock);
            if (v4 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v5 = strex(-v4, (s32)&mLock);
        } while (v5 != 0);
        set_cp15<7, 10, 0, 4>(0);
        v2 = isLocked;
        v3 = 0;
        if (v2 != v3) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImpl();
        }
    }
    mLock.mLockCount++;
    nn::snd::Voice* prev = voice->mPrev;
    nn::snd::Voice* next = voice->mNext;
    if (((s32)prev | (s32)next) == 0) {
        mFirst = NULL;
        mLast = NULL;
    } else {
        if (next) {
            next->mPrev = prev;
            if (!prev) mFirst = next;
        }
        if (prev) {
            nn::snd::Voice* next2 = voice->mNext;
            prev->mNext = next2;
            if (!next2) mLast = prev;
        }
    }
    nn::snd::Voice* other = mFirst;
    if (!other) {
        voice->mPrev = NULL;
        mFirst = voice;
        voice->mNext = NULL;
        mLast = voice;
    } else {
        while (other->mPriority > priority) {
            nn::snd::Voice* next3 = other->mNext;
            if (!next3) {
                other->mNext = voice;
                voice->mPrev = other;
                voice->mNext = NULL;
                mLast = voice;
                goto L4C;
            }
            other = next3;
        }
        nn::snd::Voice* prev2 = other->mPrev;
        voice->mPrev = prev2;
        voice->mNext = other;
        if (!prev2) {
            voice->mPrev = NULL;
            mFirst = voice;
        } else {
            prev2->mNext = voice;
        }
        other->mPrev = voice;
    }
L4C:;
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            v9 = ldrex((s32)&mLock);
            v10 = strex(-v9, (s32)&mLock);
        } while (v10 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-v9 > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
    }
}

void nn::snd::VoiceManager::sendParameter()
{
    for (s32 i = 0; i < 0x18; i++) {
        mVoices[i]->mImpl->sendParameter();
    }
}

void nn::snd::VoiceManager::resendParameter()
{
    for (s32 i = 0; i < 0x18; i++) {
        mVoices[i]->mImpl->resendParameter();
    }
}

// Starts the voices as long as the DSP has the time for them; those with the lowest priority, for which it does not, are taken away.
void nn::snd::VoiceManager::distributeCycles(s32 usedCycles)
{
    s32 v4;
    nn::os::CriticalSection* criticalSection;
    s32 v20;
    s32 v21;
    s32 v17;
    s32 v18;
    s32 totalCycles = usedCycles;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 v3 = ldrex((s32)&mLock);
            if (v3 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v4 = strex(-v3, (s32)&mLock);
        } while (v4 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImpl();
        }
    }
    mLock.mLockCount++;
    nn::snd::Voice* first = mFirst;
    if (first) {
        do {
            nn::snd::VoiceImpl* impl = first->mImpl;
            if (impl->mState == cSndVoiceState_Play && impl->mFirstBuffer) {
                s32 newTotalCycles = totalCycles + impl->mDspCycles;
                if (newTotalCycles <= mCycleLimit || first->mPriority == 0x7FFF) {
                    first->mImpl->sendSyncCount();
                    nn::snd::VoiceImpl* impl2 = first->mImpl;
                    if (!impl2->mIsPlaying) impl2->start();
                    totalCycles = newTotalCycles;
                } else {
                    free(first);
                    s32 callback = first->mCallback;
                    if (callback != 0) ((void (*)(s32, s32))callback)((s32)first, first->mCallbackArg);
                }
            }
            first = first->mNext;
        } while (first);
        criticalSection = &mLock;
        s32 lockCount = mLock.mLockCount - 1;
        mLock.mLockCount = lockCount;
        if (lockCount == 0) {
            nn::os::CriticalSection* criticalSection2 = criticalSection;
            criticalSection->mOwner = 0;
            do {
                v17 = ldrex((s32)criticalSection2);
                v18 = strex(-v17, (s32)criticalSection2);
            } while (v18 != 0);
            set_cp15<7, 10, 0, 4>(0);
            if (-v17 > 1) goto L65;
        }
    } else {
        criticalSection = &mLock;
        s32 v19 = mLock.mLockCount - 1;
        mLock.mLockCount = v19;
        if (v19 == 0) {
            nn::os::CriticalSection* criticalSection3 = criticalSection;
            criticalSection->mOwner = 0;
            do {
                v20 = ldrex((s32)criticalSection3);
                v21 = strex(-v20, (s32)criticalSection3);
            } while (v21 != 0);
            set_cp15<7, 10, 0, 4>(0);
            if (-v20 > 1) goto L65;
        }
    }
    return;
L65:;
    nn::os::arbitrateAddress(sAddressArbiter, criticalSection, 0, 1);
}

void nn::snd::VoiceManager::sendWaveBuffers()
{
    for (s32 i = 0; i < 0x18; i++) {
        mVoices[i]->mImpl->sendWaveBuffersIfPlaying();
    }
}

void nn::snd::VoiceManager::finalize()
{
    mLock.mLockCount = -1;
}

nn::snd::VoiceManager::~VoiceManager()
{

}

void nn::snd::MasterSettings::initialize()
{
    s32 soundOutputMode[1];
    s32 v15;
    if (!mIsInitialized) {
        mIsInitialized = true;
        sDspMasterSettings.initialize();
        mMasterVolume = 1.0f;
        mAuxReturnVolumes[0] = 1.0f;
        mAuxReturnVolumes[1] = 1.0f;
        mAuxCallbacks[0] = 0;
        mAuxCallbacks[1] = 0;
        mAuxCallbackArgs[0] = 0;
        mAuxCallbackArgs[1] = 0;
        mIsAuxFrontBypass[0] = false;
        mIsAuxFrontBypass[1] = false;
        mRearRatio = 1.0f;
        mSurroundDepth = 1.0f;
        mClippingMode = 1;
        sDspMasterSettings.reset();
        nn::cfg::initialize();
        s32 v7 = nn::cfg::ipcGetConfigInfoBlk2(soundOutputMode, 1, 0x70001);
        nn::cfg::finalize();
        s32 outputMode = 1;
        if ((v7 >> 0x1F) + 1 != 0) {
            u8 configMode = field<u8>(soundOutputMode, 0x0);
            if (configMode == 0) {
                outputMode = 0;
            } else if (configMode == 1) {
                outputMode = 1;
            } else if (configMode == 2) {
                outputMode = 2;
            }
        }
        mOutputMode = (SndOutputMode)outputMode;
        sDspMasterSettings.setOutputMode((SndOutputMode)outputMode);
        mDroppedFrameCount = 0;
        mAuxEffects[0].mDelay = NULL;
        mAuxEffects[0].mReverb = NULL;
        mAuxEffects[1].mDelay = NULL;
        mAuxEffects[1].mReverb = NULL;
        do {
            s32 v14 = ldrex((s32)&mLock);
            v15 = strex(1, (s32)&mLock);
        } while (v15 != 0);
        mLock.mOwner = 0;
        mLock.mLockCount = 0;
    }
}

s32 nn::snd::MasterSettings::getRequiredDspCycles()
{
    s32 cycles = 0xCD78;
    SndOutputMode outputMode = mOutputMode;
    if (outputMode == cSndOutputMode_Mono) {
        cycles = 0xDF0C;
    } else if (outputMode == cSndOutputMode_Stereo) {
        cycles = 0xD930;
    } else if (outputMode == cSndOutputMode_Surround) {
        if (!isHeadphoneConnected()) {
            cycles = 0x37140;
        } else {
            cycles = 0x30BB0;
        }
    }
    u8 clippingMode = mClippingMode;
    if (clippingMode == 0) return cycles + 0x5DC;
    if (clippingMode == 1) cycles += 0x2710;
    return cycles;
}

void nn::snd::MasterSettings::processAuxEffect(s32 bus, s32* samples)
{
    nn::snd::AuxBusData auxBusData;
    s32 v3;
    s32 v11;
    s32 v12;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 v2 = ldrex((s32)&mLock);
            if (v2 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v3 = strex(-v2, (s32)&mLock);
        } while (v3 != 0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImplWithoutBarrier();
        }
    }
    s32 v6 = (s32)((u8*)this + bus * 8);
    mLock.mLockCount++;
    auxBusData.mFrontRight = &samples[160];
    auxBusData.mRearLeft = &samples[320];
    auxBusData.mFrontLeft = samples;
    auxBusData.mRearRight = &samples[480];
    nn::snd::SoftwareDelay* softwareDelay = (nn::snd::SoftwareDelay*)field<s32>(v6, 0x30);
    if (!softwareDelay) {
        nn::snd::SoftwareReverb* softwareReverb = (nn::snd::SoftwareReverb*)field<s32>(v6, 0x34);
        if (softwareReverb) softwareReverb->process(&auxBusData);
    } else {
        softwareDelay->process(&auxBusData);
    }
    s32 v9 = mLock.mLockCount - 1;
    mLock.mLockCount = v9;
    if (v9 == 0) {
        mLock.mOwner = 0;
        do {
            s32 v10 = ldrex((s32)&mLock);
            v9 = -v10;
            v11 = strex(v9, (s32)&mLock);
        } while (v11 != 0);
        if (v9 > 1) v9 = ::svc<0x22, 0x3f>(v12, sAddressArbiter, (s32)&mLock, 0, 1, (s32)&mLock, (s32)this);
    }
}

void nn::snd::MasterSettings::setClippingMode(s32 mode)
{
    mClippingMode = mode;
    sDspMasterSettings.setClippingMode(mode);
}

void nn::snd::MasterSettings::setMasterVolume(f32 volume)
{
    if (!mIsInitialized) return;
    mMasterVolume = volume;
    sDspMasterSettings.setMasterVolume(volume);
}

void nn::snd::MasterSettings::clearAuxCallback(s32 bus)
{
    s32 v = (s32)((u8*)this + bus * 4);
    field<s32>(v, 0x10) = 0;
    field<s32>(v, 0x18) = 0;
    sDspMasterSettings.setAuxCallback(bus, 0, 0);
}

void nn::snd::MasterSettings::setSurroundDepth(f32 depth)
{
    mSurroundDepth = depth;
    sDspMasterSettings.setSurroundDepth(depth);
}

SndOutputMode nn::snd::MasterSettings::getOutputMode()
{
    return mOutputMode;
}

void nn::snd::MasterSettings::setAuxReturnVolume(s32 bus, f32 volume)
{
    if (!mIsInitialized) return;
    mAuxReturnVolumes[bus] = volume;
    sDspMasterSettings.setAuxReturnVolume(bus, volume);
}

void nn::snd::MasterSettings::registerAuxCallback(s32 bus, s32 callback, s32 arg)
{
    s32 v = (s32)((u8*)this + bus * 4);
    field<s32>(v, 0x10) = callback;
    field<s32>(v, 0x18) = arg;
    sDspMasterSettings.setAuxCallback(bus, callback, arg);
}

void nn::snd::MasterSettings::setSpeakerPosition(s32 position)
{
    mSpeakerPosition = position;
    sDspMasterSettings.setSpeakerPosition(position);
}

void nn::snd::MasterSettings::updateDroppedFrameCount()
{
    s32 droppedFrameNum = sDspInterface.getDroppedFrameNum();
    if (droppedFrameNum >= 0) mDroppedFrameCount = droppedFrameNum + mDroppedFrameCount;
}

void nn::snd::MasterSettings::finalize()
{
    if (mIsInitialized) {
        sDspMasterSettings.finalize();
        mLock.mLockCount = -1;
        mIsInitialized = false;
    }
}

bool nn::snd::MasterSettings::setAuxDelay(s32 bus, nn::snd::SoftwareDelay* delay)
{
    s32 v5;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    if (!delay) return false;
    clearAuxEffects(bus);
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 v4 = ldrex((s32)&mLock);
            if (v4 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v5 = strex(-v4, (s32)&mLock);
        } while (v5 != 0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImplWithoutBarrier();
        }
    }
    mLock.mLockCount++;
    mAuxEffects[bus].mDelay = delay;
    delay->initialize();
    sDspMasterSettings.setAuxEnabled(bus, true);
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            v13 = ldrex((s32)&mLock);
            v14 = strex(-v13, (s32)&mLock);
        } while (v14 != 0);
        if (-v13 > 1) v15 = ::svc<0x22, 0x3f>(v16, sAddressArbiter, (s32)&mLock, 0, 1, (s32)&mLock, (s32)this);
    }
    return true;
}

bool nn::snd::MasterSettings::setAuxReverb(s32 bus, nn::snd::SoftwareReverb* reverb)
{
    s32 v5;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    if (!reverb) return false;
    clearAuxEffects(bus);
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 v4 = ldrex((s32)&mLock);
            if (v4 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v5 = strex(-v4, (s32)&mLock);
        } while (v5 != 0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImplWithoutBarrier();
        }
    }
    mLock.mLockCount++;
    mAuxEffects[bus].mReverb = reverb;
    reverb->initialize();
    sDspMasterSettings.setAuxEnabled(bus, true);
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            v13 = ldrex((s32)&mLock);
            v14 = strex(-v13, (s32)&mLock);
        } while (v14 != 0);
        if (-v13 > 1) v15 = ::svc<0x22, 0x3f>(v16, sAddressArbiter, (s32)&mLock, 0, 1, (s32)&mLock, (s32)this);
    }
    return true;
}

void nn::snd::OutputCapture::append(void* samples, s32 sampleNum)
{
    memcpy((void*)(mBuffer + (mPosition << 2)), samples, sampleNum << 2);
    s32 newPosition = mPosition + sampleNum;
    mPosition = newPosition;
    if (newPosition >= mCapacity) mPosition = 0;
}

s32 nn::snd::SoundThread::create(s32 userCallback, s32 userCallbackArg, s32 stack, s32 stackSize, s32 priority, s32 core)
{
    nn::os::ThreadArgumentInfo threadArgumentInfo;
    s32 argument[1];
    s32 v8;
    s32 v3;
    s32 v = priority;
    if (!mIsCreated) {
        if (core == 1) v += 0x5109D500;
        do {
            s32 v2 = ldrex((s32)&mLock);
            v3 = strex(1, (s32)&mLock);
        } while (v3 != 0);
        mLock.mOwner = 0;
        mLock.mLockCount = 0;
        threadArgumentInfo.mSize = 4;
        threadArgumentInfo.mCopy = (void*)&nn::snd::copyThreadParameter;
        threadArgumentInfo.mDestroy = (void*)&nn::os::destroyThreadParameter;
        field<s32>(argument, 0x0) = 0;
        threadArgumentInfo.mInvoke = (void*)&nn::os::invokeThreadFunction;
        s32 result = nn::os::startThread(&mThread, &threadArgumentInfo, (void*)&nn::snd::SoundThread::threadFunction, argument, stackSize + stack, v, core, false);
        if ((result & 0x7E00000) != 0x600000 && (s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
        v8 = result;
        if ((result >> 0x1F) + 1 != 0) {
            mFrameCallback = 0;
            mUserCallback = userCallback;
            mUserCallbackArg = userCallbackArg;
            s32 v9 = 1 - core;
            mFrameCallbackArg = 0;
            if (1 < (u32)core) v9 = 0;
            mIsCreated = true;
            sDspInterface.mCallsAuxCallbacks = v9;
            unk31 = 0;
            field<s32>(this, 0x0) = 0;
            field<s32>(this, 0x4) = 0;
            mCore = core;
            return v8;
        }
        mLock.mLockCount = -1;
    } else {
        v8 = 0x820ABF9;
    }
    return v8;
}

s32 nn::snd::SoundThread::start(nn::snd::ThreadParameter* parameter, s32 frameCallback, s32 frameCallbackArg, nn::snd::ThreadParameter* auxParameter, s32 userCallback, s32 userCallbackArg, s32 core)
{
    s32 result = create(userCallback, userCallbackArg, parameter->mStack, parameter->mStackSize, parameter->mPriority, core);
    if ((s32)((u32)result >> 0x1F) == 0) {
        mFrameCallback = frameCallback;
        mFrameCallbackArg = frameCallbackArg;
        if (auxParameter) {
            s32 auxResult = createAuxThread(auxParameter->mStack, auxParameter->mStackSize, auxParameter->mPriority);
            if ((auxResult & (s32)0x80000000) < 0) {
                finalize();
                result = auxResult;
                return result;
            }
        }
        return 0;
    }
    return result;
}

void nn::snd::finalizeSoundThread()
{
    nn::snd::SoundThread::getInstance()->finalize();
}

void nn::snd::SoundThread::finalize()
{
    s32 auxSignaledIndex;
    nn::Handle handle2;
    s32 signaledIndex;
    nn::Handle handle;
    s32 v8;
    s32 v18;
    if (mIsAuxCreated) {
        mIsAuxRunning = false;
        handle.mValue = mAuxThread.mHandle;
        s32 waitResult = nn::svc::WaitSynchronizationN(&signaledIndex, &handle, 1, false, -1, -1);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
        mAuxThread.mCanFinalize = true;
        mAuxThread.join();
        s32 handle3 = mAuxThread.mHandle;
        if (handle3 != 0) {
            s32 v7 = ::svc<0x23, 0x1>(v8, handle3);
            mAuxThread.mHandle = 0;
        }
        mIsAuxCreated = false;
        set_cp15<7, 10, 0, 4>(0);
        mAuxDoneEvent.signal();
    }
    if (mIsCreated) {
        mIsRunning = false;
        handle2.mValue = mThread.mHandle;
        s32 auxWaitResult = nn::svc::WaitSynchronizationN(&auxSignaledIndex, &handle2, 1, false, -1, -1);
        if ((s32)((u32)auxWaitResult >> 0x1F) != 0) nn::err::handleFailedResult(auxWaitResult);
        mThread.mCanFinalize = true;
        mThread.join();
        s32 handle4 = mThread.mHandle;
        if (handle4 != 0) {
            s32 v17 = ::svc<0x23, 0x1>(v18, handle4);
            mThread.mHandle = 0;
        }
        mFrameCallback = 0;
        mUserCallback = 0;
        mCore = 0;
        mLock.mLockCount = -1;
        sDspInterface.mCallsAuxCallbacks = true;
        mIsCreated = false;
    }
}

void nn::snd::SoundThread::threadFunction(nn::snd::SoundThread* thread)
{
    nn::snd::SoundThread::getInstance()->run();
}

void nn::snd::SoundThread::run()
{
    s32 auxCallbackArg1;
    s32 auxCallbackArg0;
    s32 auxCallback1;
    s32 auxCallback0;
    nn::os::Tick tick;
    s32 v26;
    s32 v27;
    s32 v30;
    s32 v32;
    s32 v31;
    s32 v8;
    s32 v38;
    s32 v39;
    s32 v40;
    s32 v41;
    s32 endTickHigh;
    s32 isAuxStarted;
    s32 v16;
    s32 v18;
    s32 v17;
    s32 v24;
    s32 v25;
    mIsRunning = true;
    do {
        field<s32>(&tick, 0x0) = 0;
        field<s32>(&tick, 0x4) = 0;
        s32 startTickLow = 0;
        s32 startTickHigh = 0;
        if (!mIsTickEnabled) {
            nn::snd::waitForDspSync();
        } else {
            nn::snd::waitForDspSync(&tick);
            s32 v7 = ::svc<0x28, 0x0>(v8);
            startTickLow = v7;
            startTickHigh = v8;
        }
        bool isAuxCreated = mIsAuxCreated;
        s32 userCallback = mUserCallback;
        s32 hasUserCallback = userCallback == 0 ? userCallback : 1;
        if (!isAuxCreated) {
            isAuxStarted = (0 | hasUserCallback) & isAuxCreated;
            if (isAuxStarted == 0) goto L32;
        } else {
            sMasterSettings.getAuxCallback(0, &auxCallback0, &auxCallbackArg0);
            sMasterSettings.getAuxCallback(1, &auxCallback1, &auxCallbackArg1);
            s32 v11 = auxCallback0 | auxCallback1;
            if (v11 != 0) {
                isAuxStarted = (1 | hasUserCallback) & isAuxCreated;
                if (isAuxStarted == 0) goto L32;
            } else {
                isAuxStarted = (v11 | hasUserCallback) & isAuxCreated;
                if (isAuxStarted == 0) goto L32;
            }
        }
        set_cp15<7, 10, 0, 4>(0);
        mAuxStartEvent.signal();
    L32:;
        if (mCore == 0) {
            s32 userCallback2 = mUserCallback;
            if (userCallback2 != 0) ((void (*)(s32))userCallback2)(mUserCallbackArg);
        }
        if (mFrameCallback != 0) {
            if (tls() != mLock.mOwner) {
                for (;;) {
                    v16 = ldrex((s32)&mLock);
                    if (v16 <= 0) break;
                    v18 = strex(-v16, (s32)&mLock);
                    if (v18 != 0) continue;
                    v17 = 1;
                L49:;
                    set_cp15<7, 10, 0, 4>(0);
                    if (v17 != 0) {
                        mLock.mOwner = tls();
                        goto L50;
                    }
                    mLock.enterImpl();
                    goto L50;
                }
                clrex();
                v17 = 0;
                goto L49;
            }
        L50:;
            mLock.mLockCount++;
            ((void (*)(s32))mFrameCallback)(mFrameCallbackArg);
            s32 v23 = mLock.mLockCount - 1;
            mLock.mLockCount = v23;
            if (v23 == 0) {
                mLock.mOwner = 0;
                do {
                    v24 = ldrex((s32)&mLock);
                    v25 = strex(-v24, (s32)&mLock);
                } while (v25 != 0);
                set_cp15<7, 10, 0, 4>(0);
                if (-v24 > 1) v26 = ::svc<0x22, 0x3f>(v27, sAddressArbiter, (s32)&mLock, 0, 1, (s32)this, (s32)&mLock);
            }
        }
        if (isAuxStarted != 0) mAuxDoneEvent.wait();
        if (tls() != mLock.mOwner) {
            for (;;) {
                v30 = ldrex((s32)&mLock);
                if (v30 <= 0) break;
                v32 = strex(-v30, (s32)&mLock);
                if (v32 != 0) continue;
                v31 = 1;
            L7C:;
                set_cp15<7, 10, 0, 4>(0);
                if (v31 != 0) {
                    mLock.mOwner = tls();
                    goto L83;
                }
                mLock.enterImpl();
                goto L83;
            }
            clrex();
            v31 = 0;
            goto L7C;
        }
    L83:;
        mLock.mLockCount++;
        nn::snd::sendParameterToDsp();
        s32 v37 = mLock.mLockCount - 1;
        mLock.mLockCount = v37;
        if (v37 == 0) {
            mLock.mOwner = 0;
            do {
                v38 = ldrex((s32)&mLock);
                v39 = strex(-v38, (s32)&mLock);
            } while (v39 != 0);
            set_cp15<7, 10, 0, 4>(0);
            if (-v38 > 1) v40 = ::svc<0x22, 0x3f>(v41, sAddressArbiter, (s32)&mLock, 0, 1, (s32)this, (s32)&mLock);
        }
        if (mIsTickEnabled) {
            s32 endTickLow = ::svc<0x28, 0x0>(endTickHigh);
            s32 v44 = field<s32>(&tick, 0x0);
            s32 v45 = field<s32>(&tick, 0x4) + (endTickHigh - startTickHigh - (((u32)endTickLow >= (u32)startTickLow) ^ 1)) + ((u32)(v44 + (endTickLow - startTickLow)) < (u32)(endTickLow - startTickLow));
            field<s32>(this, 0x0) = v44 + (endTickLow - startTickLow);
            field<s32>(this, 0x4) = v45;
        }
    } while (mIsRunning);
}

s32 nn::snd::SoundThread::createAuxThread(s32 stack, s32 stackSize, s32 priority)
{
    nn::os::ThreadArgumentInfo threadArgumentInfo;
    s32 argument[1];
    s32 v3;
    s32 v5;
    s32 result = (s32)(s32)0xE0E0ABEE;
    if (mIsCreated) {
        if (!mIsAuxCreated) {
            if (mCore == 1) {
                do {
                    s32 v2 = ldrex((s32)&mAuxDoneEvent);
                    v3 = strex(-1, (s32)&mAuxDoneEvent);
                } while (v3 != 0);
                do {
                    s32 v4 = ldrex((s32)&mAuxStartEvent);
                    v5 = strex(-1, (s32)&mAuxStartEvent);
                } while (v5 != 0);
                threadArgumentInfo.mSize = 4;
                threadArgumentInfo.mCopy = (void*)&nn::snd::copyThreadParameter;
                threadArgumentInfo.mDestroy = (void*)&nn::os::destroyThreadParameter;
                field<s32>(argument, 0x0) = 0;
                threadArgumentInfo.mInvoke = (void*)&nn::os::invokeThreadFunction;
                s32 startResult = nn::os::startThread(&mAuxThread, &threadArgumentInfo, (void*)&nn::snd::SoundThread::auxThreadFunction, argument, stack + stackSize, priority, 0, false);
                if ((startResult & 0x7E00000) != 0x600000 && (s32)((u32)startResult >> 0x1F) != 0) nn::err::handleFailedResult(startResult);
                mIsAuxCreated = (startResult >> 0x1F) + 1;
                return startResult;
            }
        } else {
            result = 0x820ABF9;
        }
    }
    return result;
}

void nn::snd::enableSoundThreadTickCounter(bool isEnabled)
{
    nn::snd::SoundThread::getInstance()->mIsTickEnabled = isEnabled;
}

nn::snd::SoundThread* nn::snd::SoundThread::destruct()
{
    s32 v8;
    s32 v4;
    mAuxThread.join();
    s32 handle = mAuxThread.mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mAuxThread.mHandle = 0;
    }
    mThread.join();
    s32 handle2 = mThread.mHandle;
    if (handle2 != 0) {
        s32 v7 = ::svc<0x23, 0x1>(v8, handle2);
        mThread.mHandle = 0;
    }
    return this;
}

void nn::snd::getAuxCallback(s32 bus, s32* outCallback, s32* outArg)
{
    sMasterSettings.getAuxCallback(bus, outCallback, outArg);
}

void nn::snd::setMasterVolume(f32 volume)
{
    sMasterSettings.setMasterVolume(volume);
}

void nn::snd::clearAuxCallback(s32 bus)
{
    sMasterSettings.clearAuxCallback(bus);
}

void nn::snd::FxManager::initialize()
{
    mIsDelayUsed[0] = false;
    mIsDelayEnabled[0] = false;
    mDelayChannelNum[0] = 0;
    mIsReverbUsed[0] = false;
    mIsReverbEnabled[0] = false;
    mReverbChannelNum[0] = 0;
    mIsDelayUsed[1] = false;
    mIsDelayEnabled[1] = false;
    mDelayChannelNum[1] = 0;
    mIsReverbUsed[1] = false;
    mIsReverbEnabled[1] = false;
    mReverbChannelNum[1] = 0;
    nn::snd::initializeFxConfigs(nn::snd::getFxConfigs());
}

void nn::snd::initializeFxConfigs(nn::snd::FxConfigs* configs)
{
    nn::snd::FxReverbConfig fxReverbConfig;
    s32 i = 0;
    s32 v = i;
    nn::snd::FxReverbConfig* fxReverbConfig2 = &fxReverbConfig;
    do {
        fxReverbConfig.mCombFilterFrames[1] = v;
        fxReverbConfig.mCombFilterFrames[0] = 1;
        copy<5>(&configs->mDelays[(s8)i], (void*)fxReverbConfig.mCombFilterFrames);
        sDspInterface.setDelay((s8)i, (nn::snd::FxDelayConfig*)fxReverbConfig.mCombFilterFrames);
        fxReverbConfig.mIsEnabled = v;
        fxReverbConfig.mDirtyFlags = 1;
        nn::snd::FxReverbConfig* fxReverbConfig3 = &configs->mReverbs[(s8)i];
        copy<5>(fxReverbConfig3, fxReverbConfig2);
        u16* p = &fxReverbConfig2->mFusedGain;
        copy<5>(&fxReverbConfig3->mBufferAddresses[3], &fxReverbConfig2->mBufferAddresses[3]);
        fxReverbConfig2 = (nn::snd::FxReverbConfig*)&p[-20];
        copy<3>(&fxReverbConfig3->mFusedGain, p);
        sDspInterface.setReverb((s8)i, &fxReverbConfig);
        i++;
    } while (i < 2);
}

void nn::snd::sendFxConfigs(nn::snd::FxConfigs* configs)
{
    for (s32 i = 0; i < 2; i++) {
        sDspInterface.setDelay((s8)i, &configs->mDelays[(s8)i]);
        sDspInterface.setReverb((s8)i, &configs->mReverbs[(s8)i]);
    }
}

nn::snd::FxConfigs* nn::snd::finalizeFxConfigs()
{
    return nn::snd::getFxConfigs();
}

s32 nn::snd::startSoundThread(nn::snd::ThreadParameter* parameter, s32 frameCallback, nw::snd::internal::driver::SoundThread* frameCallbackArg, nn::snd::ThreadParameter* auxParameter, s32 userCallback, s32 userCallbackArg, s32 core)
{
    return nn::snd::SoundThread::getInstance()->start(parameter, frameCallback, (s32)frameCallbackArg, auxParameter, userCallback, userCallbackArg, core);
}

void nn::snd::DspMasterSettings::initialize()
{
    s32 v2;
    if (mIsInitialized) return;
    do {
        s32 v = ldrex((s32)&mLock);
        v2 = strex(1, (s32)&mLock);
    } while (v2 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
    mIsInitialized = true;
}

void nn::snd::DspMasterSettings::callAuxCallback(s32 bus, s32* samples)
{
    s32 channels[4];
    s32 v3;
    s32 v10;
    s32 v11;
    if (mIsInitialized) {
        s32 isLocked = 1;
        if (tls() != mLock.mOwner) {
            do {
                s32 v2 = ldrex((s32)&mLock);
                if (v2 <= 0) {
                    clrex();
                    isLocked = 0;
                    break;
                }
                v3 = strex(-v2, (s32)&mLock);
            } while (v3 != 0);
            set_cp15<7, 10, 0, 4>(0);
            if (isLocked != 0) {
                mLock.mOwner = tls();
            } else {
                mLock.enterImpl();
            }
        }
        mLock.mLockCount++;
        s32 v6 = (s32)((u8*)this + bus * 4);
        if (field<s32>(v6, 0x10) != 0) {
            field<s32>(channels, 0x4) = (s32)&samples[160];
            field<s32>(channels, 0x8) = (s32)&samples[320];
            field<s32>(channels, 0x0) = (s32)samples;
            field<s32>(channels, 0xC) = (s32)&samples[480];
            ((void (*)(s32, s32, s32))field<s32>(v6, 0x10))((s32)channels, 0xA0, field<s32>(v6, 0x18));
        }
        s32 lockCount = mLock.mLockCount - 1;
        mLock.mLockCount = lockCount;
        if (lockCount == 0) {
            mLock.mOwner = 0;
            do {
                v10 = ldrex((s32)&mLock);
                v11 = strex(-v10, (s32)&mLock);
            } while (v11 != 0);
            set_cp15<7, 10, 0, 4>(0);
            if (-v10 > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
        }
    }
}

void nn::snd::DspMasterSettings::reset()
{
    if (mIsInitialized) {
        mMasterVolume = 1.0f;
        sDspInterface.setMasterVolume(1.0f);
    }
    if (mIsInitialized) {
        mAuxReturnVolumes[0] = 1.0f;
        sDspInterface.setAuxReturnVolume(0, 1.0f);
    }
    if (mIsInitialized) {
        mAuxReturnVolumes[1] = 1.0f;
        sDspInterface.setAuxReturnVolume(1, 1.0f);
    }
    setAuxCallback(0, 0, 0);
    setAuxCallback(1, 0, 0);
    mIsAuxFrontBypass[0] = false;
    sDspInterface.setAuxFrontBypass(0, false);
    mIsAuxFrontBypass[1] = false;
    sDspInterface.setAuxFrontBypass(1, false);
    mRearRatio = 0x8000;
    sDspInterface.setRearRatio(0x8000);
    mSurroundDepth = 0x7FFF;
    sDspInterface.setSurroundDepth(0x7FFF);
    if (nn::dsp::isComponentLoaded()) {
        mClippingMode = 1;
        sDspInterface.setClippingMode(1);
    }
    mIsAuxEnabled[0] = false;
    mIsAuxEnabled[1] = false;
    mOutputBufferNum = 2;
    sDspInterface.setOutputBufferNum(2);
}

void nn::snd::DspMasterSettings::setClippingMode(s32 mode)
{
    if (!nn::dsp::isComponentLoaded()) return;
    mClippingMode = mode;
    sDspInterface.setClippingMode(mode);
}

void nn::snd::DspMasterSettings::setMasterVolume(f32 volume)
{
    if (!mIsInitialized) return;
    mMasterVolume = volume;
    sDspInterface.setMasterVolume(volume);
}

void nn::snd::DspMasterSettings::setSurroundDepth(f32 depth)
{
    if (depth < 0.0f) depth = 0.0f;
    if (depth > 1.0f) depth = 1.0f;
    s32 fixedDepth = toUInt(depth * 32767.0f);
    mSurroundDepth = fixedDepth;
    sDspInterface.setSurroundDepth((u16)fixedDepth);
}

void nn::snd::DspMasterSettings::resendParameter()
{
    sDspInterface.setMasterVolume(mMasterVolume);
    for (s32 i = 0; i < 2; i++) {
        s32 v3 = (s32)((u8*)this + (s8)i * 4);
        sDspInterface.setAuxReturnVolume((s8)i, field<f32>(v3, 0x8));
        sDspInterface.setAuxEnabled((s8)i, field<s32>(v3, 0x10) == 0 && !mIsAuxEnabled[(s8)i] ? 0 : 1);
        sDspInterface.setAuxFrontBypass((s8)i, mIsAuxFrontBypass[(s8)i]);
    }
    sDspInterface.setOutputMode(mOutputMode);
    sDspInterface.setClippingMode(mClippingMode);
    sDspInterface.setSurroundDepth(mSurroundDepth);
    sDspInterface.setSpeakerPosition(mSpeakerPosition);
    sDspInterface.setRearRatio(mRearRatio);
    sDspInterface.setOutputBufferNum(mOutputBufferNum);
    unk28 = 0;
}

void nn::snd::DspMasterSettings::setAuxReturnVolume(s32 bus, f32 volume)
{
    if (!mIsInitialized) return;
    mAuxReturnVolumes[bus] = volume;
    sDspInterface.setAuxReturnVolume(bus, volume);
}

void nn::snd::DspMasterSettings::setOutputMode(SndOutputMode mode)
{
    if (!nn::dsp::isComponentLoaded()) return;
    mOutputMode = mode;
    sDspInterface.setOutputMode(mode);
}

void nn::snd::DspMasterSettings::setHeadphoneConnected(bool isConnected)
{
    sDspInterface.setHeadphoneConnected(isConnected);
}

bool nn::snd::DspMasterSettings::setSpeakerPosition(s32 position)
{
    if (position != 0 && position != 1) return false;
    mSpeakerPosition = position;
    return sDspInterface.setSpeakerPosition(position);
}

void nn::snd::DspMasterSettings::finalize()
{
    if (mIsInitialized) {
        mLock.mLockCount = -1;
        mIsInitialized = false;
    }
}

nn::snd::DspMasterSettings::~DspMasterSettings()
{

}

bool nn::snd::getHeadphoneStatus()
{
    return isHeadphoneConnected();
}

bool isHeadphoneConnected()
{
    return sIsSndHeadphoneConnected;
}

SndOutputMode nn::snd::getOutputMode()
{
    return sMasterSettings.getOutputMode();
}

void nn::snd::Voice::initialize()
{
    s32 initialMix[12];
    mState = cSndVoiceState_Pause;
    mSampleRate = 0x7FD8;
    mPitch = 1.0f;
    mInterpolationType = 0;
    mFilterFlags = 0;
    field<s32>(this, 0x8) = 0;
    cfl::clearCreateID((cfl::CreateID*)&mBiquadCoefs);
    mVolume = 1.0f;
    field<f32>(initialMix, 0x20) = 0.0f;
    field<f32>(initialMix, 0x10) = 0.0f;
    field<f32>(initialMix, 0x24) = 0.0f;
    field<f32>(initialMix, 0x14) = 0.0f;
    field<f32>(initialMix, 0x28) = 0.0f;
    field<f32>(initialMix, 0x18) = 0.0f;
    field<f32>(initialMix, 0x8) = 0.0f;
    field<f32>(initialMix, 0x2C) = 0.0f;
    field<f32>(initialMix, 0x1C) = 0.0f;
    field<f32>(initialMix, 0xC) = 0.0f;
    field<f32>(initialMix, 0x0) = 1.0f;
    field<f32>(initialMix, 0x4) = 1.0f;
    copy<5>(&mMix, initialMix);
    copy<5>(&mMix.mAuxBusA[1], (void*)((s32)initialMix + 0x14));
    copy<2>(&mMix.mAuxBusB[2], (void*)((s32)initialMix + 0x28));
    mPriority = 0;
    mPrev = NULL;
    mNext = NULL;
    mCallback = 0;
    mCallbackArg = 0;
    mImpl->initialize();
}

bool nn::snd::DspInterface::setRearRatio(s32 ratio)
{
    s32 v = ratio;
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        if ((u32)v > 0x8000) v = 0x8000;
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mRearRatio = v;
        configs->mDirtyFlags |= (s32)0x80000000;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::setDelay(s32 bus, nn::snd::FxDelayConfig* config)
{
    s32 lowPassCoefs;
    s32 newDirtyFlags;
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 v2 = bus * 5;
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        if ((config->mDirtyFlags & 1) != 0) {
            lowPassCoefs = (s32)((u8*)configs + v2 * 4 + 0x4);
            field<u16>(lowPassCoefs, 0x2A) = config->mIsEnabled;
        }
        if ((config->mDirtyFlags & 4) != 0) {
            s32 v3 = (s32)((u8*)configs + v2 * 4 + 0x4);
            field<u16>(v3, 0x2E) = config->mChannelNum;
            field<u16>(v3, 0x34) = config->mDelayFrames;
            field<u16>(v3, 0x36) = config->mFeedbackGain;
            field<u16>(v3, 0x38) = config->mLowPassCoefs[0];
            lowPassCoefs = config->mLowPassCoefs[1];
            field<u16>(v3, 0x3A) = lowPassCoefs;
        }
        s32 dirtyFlags = config->mDirtyFlags;
        s32 isDirty = dirtyFlags & 2;
        if (isDirty != 0) {
            dirtyFlags = config->mBufferAddress;
            lowPassCoefs = (s32)((u8*)configs + v2 * 4 + 0x4);
        }
        s32 v5 = (s32)((u8*)configs + v2 * 4 + 0x4);
        if (isDirty != 0) field<s32>(lowPassCoefs, 0x30) = dirtyFlags;
        field<u16>(v5, 0x28) |= config->mDirtyFlags;
        if (bus == 0) {
            newDirtyFlags = configs->mDirtyFlags | 0x400;
        } else {
            if (bus != 1) goto L34;
            newDirtyFlags = configs->mDirtyFlags | 0x800;
        }
        configs->mDirtyFlags = newDirtyFlags;
    L34:;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::stopVoice(s32 voice)
{
    s32 isStopped = 0;
    if (nn::dsp::isComponentLoaded()) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        isStopped = 1;
        field<u16>(voiceConfigs, 0xA0) &= ~0xFF;
        voiceConfigs->mDirtyFlags |= 0x10000;
    }
    return isStopped;
}

bool nn::snd::DspInterface::setReverb(s32 bus, nn::snd::FxReverbConfig* config)
{
    s32 newDirtyFlags;
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 v2 = bus * 0xD;
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        if ((config->mDirtyFlags & 1) != 0) field<u16>(configs, v2 * 4 + 0x56) = config->mIsEnabled;
        if ((config->mDirtyFlags & 4) != 0) {
            s32 v3 = (s32)((u8*)configs + v2 * 4 + 0x4);
            field<u16>(v3, 0x56) = config->mChannelNum;
            field<u16>(v3, 0x6C) = config->mEarlyReflectionFrames;
            field<u16>(v3, 0x6E) = config->mPreDelayFrames;
            field<u16>(v3, 0x70) = config->mCombFilterFrames[0];
            field<u16>(v3, 0x72) = config->mCombFilterFrames[1];
            field<u16>(v3, 0x74) = config->mAllPassFilterFrames;
            field<u16>(v3, 0x76) = config->mEarlyGain;
            field<u16>(v3, 0x78) = config->mFusedGain;
            field<u16>(v3, 0x7A) = config->mColoration;
            field<u16>(v3, 0x7C) = config->mCombFilterGains[0];
            field<u16>(v3, 0x7E) = config->mCombFilterGains[1];
            field<u16>(v3, 0x80) = config->mDampingCoefs[0];
            field<u16>(v3, 0x82) = config->mDampingCoefs[1];
        }
        if ((config->mDirtyFlags & 2) != 0) {
            s32 v4 = (s32)((u8*)configs + v2 * 4 + 0x4);
            field<s32>(v4, 0x58) = config->mBufferAddresses[0];
            field<s32>(v4, 0x5C) = config->mBufferAddresses[1];
            field<s32>(v4, 0x60) = config->mBufferAddresses[2];
            field<s32>(v4, 0x64) = config->mBufferAddresses[3];
            field<s32>(v4, 0x68) = config->mBufferAddresses[4];
        }
        s32 v5 = (s32)((u8*)configs + v2 * 4 + 0x4);
        field<u16>(v5, 0x50) |= config->mDirtyFlags;
        if (bus == 0) {
            newDirtyFlags = configs->mDirtyFlags | 0x1000;
        } else {
            if (bus != 1) goto L4E;
            newDirtyFlags = configs->mDirtyFlags | 0x2000;
        }
        configs->mDirtyFlags = newDirtyFlags;
    L4E:;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::setOutputMode(u16 mode)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mOutputMode = mode;
        configs->mDirtyFlags |= 0x4000000;
        isAvailable = true;
    }
    return isAvailable;
}

void nn::snd::DspInterface::startVoice(s32 voice)
{
    if (nn::dsp::isComponentLoaded()) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mIsPlaying = 1;
        voiceConfigs->mDirtyFlags |= 0x10000;
    }
}

bool nn::snd::DspInterface::setVoiceSyncCount(s32 voice, s16 count)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mSyncCount = count;
        voiceConfigs->mDirtyFlags |= 0x10000000;
        isAvailable = true;
    }
    return isAvailable;
}

s32 nn::snd::DspInterface::getDroppedFrameNum()
{
    if (nn::dsp::isComponentLoaded()) return mStatuses[mReadSide]->mDroppedFrameNum;
    return -1;
}

bool nn::snd::DspInterface::setVoiceAdpcmCoefs(s32 voice, s16* coefs, nn::snd::DspInterface* unused)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        u16 writeSide = mWriteSide;
        s32 configSide = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configSide][voice];
        memcpy(mAdpcmCoefs[writeSide][voice], coefs, 32);
        voiceConfigs->mDirtyFlags |= 4;
        isLoaded = true;
    }
    return isLoaded;
}

void nn::snd::DspInterface::setOutputBufferNum(u16 num)
{
    nn::snd::DspConfig* configs = mConfigs[mWriteSide];
    configs->mOutputBufferNum = num;
    configs->mDirtyFlags |= 0x8000;
}

bool nn::snd::DspInterface::setHeadphoneConnected(bool isConnected)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mIsHeadphoneConnected = isConnected;
        configs->mDirtyFlags |= 0x10000000;
        isLoaded = true;
    }
    return isLoaded;
}

bool nn::snd::SoftwareDelay::initialize()
{
    if (mIsInitialized) return false;
    mMaxDelayTime = mParam.mDelayTime;
    mIsMaxSurround = mParam.mIsSurround;
    s32 delayFrames = mDelayFrames;
    s32 alignedBuffer = mWorkBuffer + 0x1F & ~0x1F;
    s32 channelNum = mChannelNum;
    if (channelNum != 0) {
        s32 i = 0;
        do {
            channelNum--;
            s32 line = delayFrames * 0x280 * i + alignedBuffer;
            s32 v3 = (s32)((u8*)this + i * 4);
            i++;
            field<s32>(v3, 0x1C) = line;
        } while (channelNum != 0);
    }
    mCurrentFrame = 0;
    __aeabi_memclr((void*)mWorkBuffer, mWorkBufferSize);
    u8 channelNum2 = mChannelNum;
    if (channelNum2 != 0) {
        s32** p = &mLines[3];
        if ((channelNum2 & 1) != 0) {
            p[1] = NULL;
            p = &p[1];
        }
        u8 channelNum3 = mChannelNum;
        s32 pairNum = channelNum3 >> 1;
        if (pairNum != 0) {
            do {
                p[1] = NULL;
                pairNum--;
                p[2] = NULL;
                p = &p[2];
            } while (pairNum != 0);
        }
    }
    mIsInitialized = true;
    return true;
}

void nn::snd::SoftwareDelay::process(nn::snd::AuxBusData* samples)
{
    s32* b34[4];
    if (!mIsInitialized) return;
    s32 i = 0;
    b34[0] = samples->mFrontLeft;
    b34[1] = samples->mFrontRight;
    b34[2] = samples->mRearLeft;
    b34[3] = samples->mRearRight;
    s32 currentFrame = mCurrentFrame;
    if (mChannelNum != 0) {
        do {
            s32 v = (s32)((u8*)this + i * 4);
            s32 v2 = (s32)b34[i];
            s32 line = field<s32>(v, 0x1C);
            s32 linePosition = currentFrame * 0xA0;
            s32 j = 0;
            do {
                s32 delayed = field<s32>(line, linePosition * 4);
                s32 mixed = mInputCoef * (field<s32>(v2, j * 4) - (delayed >= 0 ? mFeedbackCoef * delayed >> 7 : -(mFeedbackCoef * -delayed >> 7))) + mDampingCoef * field<s32>(v, 0x2C) >> 7;
                field<s32>(v, 0x2C) = mixed;
                field<s32>(line, linePosition * 4) = mixed;
                field<s32>(v2, j * 4) = delayed;
                j++;
                linePosition++;
            } while ((u32)j < 0xA0);
            i++;
        } while (mChannelNum > (u32)i);
    }
    s32 nextFrame = mCurrentFrame + 1;
    mCurrentFrame = nextFrame;
    if ((u32)nextFrame >= (u32)mDelayFrames) mCurrentFrame = 0;
}

s32 nn::snd::finalize()
{
    s32 result = 0;
    if (sIsSndInitialized) {
        s32 v2 = result;
        sIsSndInitialized = result;
        nn::dsp::unregisterSleepCallbacks((s32)&nn::snd::sleep);
        nn::snd::FxManager::getInstance();
        nn::snd::finalizeFxConfigs();
        sMasterSettings.finalize();
        sVoiceManager.finalize();
        if (!sIsSndWaitingForFinalize) sDspInterface.finalize(false);
        result = v2;
    }
    return result;
}

// How many frames of the sound processor (4.888 ms, 160 samples) a time takes. The game takes at least 4.888 ms,
// but the console rounds toward zero, and so that comes out as no frame at all.
static s32 framesOf(u32 milliSeconds)
{
    return milliSeconds > 4.888f ? (u32)(milliSeconds * 0.20458265f) : 0;
}

void nn::snd::SoftwareReverb::initialize()
{
    mMaxEarlyReflectionTime = mParam.mEarlyReflectionTime;
    mMaxPreDelayTime = mParam.mPreDelayTime;
    mMaxFilterSize = mFilterSize;

    const s32 earlyLength = framesOf(mParam.mEarlyReflectionTime) * 160;
    const s32 preDelayLength = framesOf(mParam.mPreDelayTime) * 160;
    s32* line = (s32*)(mWorkBuffer + 31 & ~31);
    for (s32 channel = 0; channel < 2; channel++) {
        mEarlyLines[channel] = line;
        line += earlyLength;
        mPreDelayLines[channel] = line;
        line += preDelayLength;
        mCombLines[channel][0] = line;
        line += mFilterSize.mCombLengths[0];
        mCombLines[channel][1] = line;
        line += mFilterSize.mCombLengths[1];
        mAllPassLines[channel] = line;
        line += mFilterSize.mAllPassLength;
    }
    updateCoefs();
    mIsInitialized = true;
}

void nn::snd::SoftwareReverb::process(nn::snd::AuxBusData* samples)
{
    s32 channels[5];
    s32 earlyPosition;
    s32 combPositions;
    s32 combPositions2;
    s32 allPassPosition;
    s32 preDelayPosition;
    if (!mIsInitialized) return;
    channels[0] = (s32)samples->mFrontLeft;
    channels[1] = (s32)samples->mFrontRight;
    channels[2] = (s32)samples->mRearLeft;
    channels[3] = (s32)samples->mRearRight;
    for (s32 i = 0; i < 2; i++) {
        earlyPosition = mEarlyPosition;
        combPositions = mCombPositions[0];
        combPositions2 = mCombPositions[1];
        s32 v = (s32)((u8*)this + i * 4);
        allPassPosition = mAllPassPosition;
        preDelayPosition = mPreDelayPosition;
        s32 preDelayLine = field<s32>(v, 0x48);
        s32 earlyLine = field<s32>(v, 0x38);
        channels[4] = (s32)((u8*)this + i * 8);
        for (s32 j = 0; j < 0xA0; j++) {
            s32 earlyGain = mEarlyGain;
            s32 earlySample = field<s32>(earlyLine, earlyPosition * 4);
            s32 inputSample = field<s32>(channels[i], j * 4);
            field<s32>(earlyLine, earlyPosition * 4) = inputSample;
            s32 preDelaySample = field<s32>(preDelayLine, preDelayPosition * 4);
            field<s32>(preDelayLine, preDelayPosition * 4) = inputSample;
            s32 combLine0 = field<s32>(channels[4], 0x58);
            s32 combSample0 = field<s32>(combLine0, combPositions * 4);
            field<s32>(combLine0, combPositions * 4) = (combSample0 >= 0 ? mCombGains[0] * combSample0 >> 7 : -(mCombGains[0] * -combSample0 >> 7)) + preDelaySample;
            s32 combLine1 = field<s32>(channels[4], 0x5C);
            s32 combSample1 = field<s32>(combLine1, combPositions2 * 4);
            field<s32>(combLine1, combPositions2 * 4) = preDelaySample + (combSample1 >= 0 ? mCombGains[1] * combSample1 >> 7 : -(mCombGains[1] * -combSample1 >> 7));
            s32 allPassLine = field<s32>(v, 0x78);
            s32 allPassGain = mAllPassGain;
            s32 allPassSample = field<s32>(allPassLine, allPassPosition * 4);
            s32 v13 = allPassSample >= 0 ? allPassSample * allPassGain >> 7 : -(-allPassSample * allPassGain >> 7);
            s32 v14 = combSample0 - combSample1 + v13;
            field<s32>(allPassLine, allPassPosition * 4) = v14;
            s32 v15 = allPassSample - (combSample0 - combSample1 + v13 >= 0 ? v14 * allPassGain >> 7 : -(-v14 * allPassGain >> 7));
            earlyPosition++;
            preDelayPosition++;
            combPositions++;
            combPositions2++;
            allPassPosition++;
            s32 v16 = v15 - (mDampingCoef * (field<s32>(v, 0xCC) + v15) >> 7);
            field<s32>(v, 0xCC) = v16;
            field<s32>(channels[i], j * 4) = v16 * mFusedGain + earlySample * earlyGain >> 7;
        }
    }
    if ((u32)mEarlyLength > (u32)earlyPosition) {
        mEarlyPosition = earlyPosition;
    } else {
        mEarlyPosition = 0;
    }
    if ((u32)mPreDelayLength > (u32)preDelayPosition) {
        mPreDelayPosition = preDelayPosition;
    } else {
        mPreDelayPosition = 0;
    }
    if ((u32)mCombLengths[0] > (u32)combPositions) {
        mCombPositions[0] = combPositions;
    } else {
        mCombPositions[0] = 0;
    }
    if ((u32)mCombLengths[1] > (u32)combPositions2) {
        mCombPositions[1] = combPositions2;
    } else {
        mCombPositions[1] = 0;
    }
    if ((u32)mAllPassLength > (u32)allPassPosition) {
        mAllPassPosition = allPassPosition;
    } else {
        mAllPassPosition = 0;
    }
}

void nn::snd::SoftwareReverb::updateCoefs()
{
    mEarlyLength = framesOf(mParam.mEarlyReflectionTime) * 160;
    mEarlyPosition = 0;
    mPreDelayLength = framesOf(mParam.mPreDelayTime) * 160;
    mPreDelayPosition = 0;

    // A comb filter's echo is 60 dB lower after the fused time, whatever its length.
    const f32 fusedSamples = (u32)mParam.mFusedTime * 0.001f * 32728.0f;
    mCombLengths[0] = mFilterSize.mCombLengths[0];
    mCombLengths[1] = mFilterSize.mCombLengths[1];
    for (s32 i = 0; i < 2; i++) {
        mCombPositions[i] = 0;
        mCombGains[i] = (s32)(powF(10.0f, mCombLengths[i] * -3.0f / fusedSamples) * 128.0f);
    }

    mAllPassLength = mFilterSize.mAllPassLength;
    mAllPassPosition = 0;
    mAllPassGain = (s32)(mParam.mColoration * 128.0f);
    mEarlyGain = (s32)(mParam.mEarlyGain * 128.0f);
    mFusedGain = (s32)(mParam.mFusedGain * 128.0f);

    const f32 damping = mParam.mDamping > 0.95f ? 0.95f : mParam.mDamping;
    mInputCoef = (s32)((1.0f - damping) * 128.0f);
    mDampingCoef = (s32)(damping * 128.0f);
    __aeabi_memclr((void*)mWorkBuffer, mWorkBufferSize);
}

void nn::snd::VoiceImpl::initialize()
{
    s32 initialMix[12];
    mState = cSndVoiceState_Pause;
    mIsPlaying = false;
    mPlayPosition = 0;
    mUsesAdpcmContext = false;
    mIsBufferCanceled = false;
    mFormat = (u16)((u16)((u16)(mFormat & ~3 | 1) & ~0xC | 4) & ~16) & ~32;
    mVolume = 1.0f;
    mDirtyFlags |= 1;
    field<f32>(initialMix, 0x20) = 0.0f;
    field<f32>(initialMix, 0x10) = 0.0f;
    field<f32>(initialMix, 0x24) = 0.0f;
    field<f32>(initialMix, 0x14) = 0.0f;
    field<f32>(initialMix, 0x28) = 0.0f;
    field<f32>(initialMix, 0x18) = 0.0f;
    field<f32>(initialMix, 0x8) = 0.0f;
    field<f32>(initialMix, 0x2C) = 0.0f;
    field<f32>(initialMix, 0x1C) = 0.0f;
    field<f32>(initialMix, 0xC) = 0.0f;
    field<f32>(initialMix, 0x0) = 1.0f;
    field<f32>(initialMix, 0x4) = 1.0f;
    copy<5>(&mMix, initialMix);
    copy<5>(&mMix.mAuxBusA[1], (void*)((s32)initialMix + 0x14));
    copy<2>(&mMix.mAuxBusB[2], (void*)((s32)initialMix + 0x28));
    mDirtyFlags |= 1;
    mSampleRate = 0x7FD8;
    u16 dirtyFlags = mDirtyFlags;
    mPitch = 1.0f;
    mInterpolationType = 0;
    mFilterFlags = 0;
    mDirtyFlags = (u16)((u16)((u16)(dirtyFlags | 2) | 2) | 32) | 4;
    field<s32>(this, 0x10) = 0;
    cfl::clearCreateID((cfl::CreateID*)&mBiquadCoefs);
    mDspCycles = 0;
    mFirstBuffer = NULL;
    mQueuedNum = 0;
    mQueueIndex = 0;
    mNextBufferId = 0;
}

void nn::snd::VoiceImpl::sendSyncCount()
{
    if ((mDirtyFlags & 0x8000) != 0) {
        sDspInterface.setVoiceSyncCount((u8)mId, mSyncCount);
        mDirtyFlags &= ~0x8000;
    }
}

void nn::snd::VoiceImpl::resendParameter()
{
    mDirtyFlags = -1;
    sendParameter();
}

static bool isBusUsed(const f32* volumes)
{
    for (s32 channel = 0; channel < 4; channel++) {
        if (bits(volumes[channel]) != 0) return true;
    }
    return false;
}

// Hands on what has changed, and says how much of the sound processor's time the voice takes now.
void nn::snd::VoiceImpl::sendParameter()
{
    enum {
        cDirtyFlag_Mix = 0x1,
        cDirtyFlag_Rate = 0x2,
        cDirtyFlag_FilterFlags = 0x4,
        cDirtyFlag_LowPass = 0x8,
        cDirtyFlag_Biquad = 0x10,
        cDirtyFlag_Interpolation = 0x20,
        cDirtyFlag_SyncCount = 0x8000,
    };
    enum { cInterpolationType_Polyphase = 0, cInterpolationType_Linear = 1, cInterpolationType_None = 2 };
    const f32 cDspSampleRate = 32728.0f;

    bool isCostChanged = false;
    if (mDirtyFlags & cDirtyFlag_Mix) {
        sendMix();
        isCostChanged = true;
    }
    if (mDirtyFlags & cDirtyFlag_Rate) {
        sDspInterface.setVoiceRate((u8)mId, mPitch * (mSampleRate * (1.0f / cDspSampleRate)));
        if (mInterpolationType == cInterpolationType_Polyphase) mDirtyFlags |= cDirtyFlag_Interpolation;
        isCostChanged = true;
    }
    if (mDirtyFlags & cDirtyFlag_FilterFlags) {
        sDspInterface.setVoiceFilterFlags((u8)mId, mFilterFlags);
        isCostChanged = true;
    }
    if (mDirtyFlags & cDirtyFlag_LowPass) sDspInterface.setVoiceLowPass((u8)mId, mLowPassCoefs.mB0, mLowPassCoefs.mA1);
    if (mDirtyFlags & cDirtyFlag_Biquad) {
        sDspInterface.setVoiceBiquad((u8)mId, mBiquadCoefs.mB0, mBiquadCoefs.mB1, mBiquadCoefs.mB2, mBiquadCoefs.mA1, mBiquadCoefs.mA2);
    }
    if (mDirtyFlags & cDirtyFlag_Interpolation) {
        s32 type = cInterpolationType_None;
        s32 polyphaseFilter = 1;
        if (mInterpolationType == cInterpolationType_Polyphase) {
            type = cInterpolationType_Polyphase;
            const f32 rate = mPitch * (mSampleRate * (1.0f / cDspSampleRate));
            if (rate * 3.0f > 4.0f) {
                polyphaseFilter = 0;
            } else if (rate <= 1.0f) {
                polyphaseFilter = 2;
            }
        } else if (mInterpolationType == cInterpolationType_Linear) {
            type = cInterpolationType_Linear;
        }
        sDspInterface.setVoiceInterpolation((u8)mId, type, polyphaseFilter);
        isCostChanged = true;
    }

    if (isCostChanged) {
        const s32 channel = (mFormat & 3) - 1;                              // the last one of the sound: 0 or 1
        const s32 encoding = mFormat >> 2 & 3;
        mDspCycles = 1400;
        mDspCycles = (u32)(mDspCycles + sSndCyclesPerRate[encoding][channel] * (mPitch * (mSampleRate * (1.0f / cDspSampleRate))));
        mDspCycles += sSndInterpolationCycles[mInterpolationType][channel];
        mDspCycles += sSndFilterCycles[mFilterFlags][channel];

        s32 busNum = 1;
        if (isBusUsed(mMix.mAuxBusA)) busNum++;
        if (isBusUsed(mMix.mAuxBusB)) busNum++;
        mDspCycles += busNum * 2200;
    }
    mDirtyFlags &= cDirtyFlag_SyncCount;
}

void nn::snd::VoiceImpl::sendWaveBuffersIfPlaying()
{
    if (mState != cSndVoiceState_Play) return;
    sendWaveBuffers();
}

void nn::snd::VoiceImpl::setLowPassFilterCoefs(nn::snd::LowPassFilterCoefs* coefs)
{
    mLowPassCoefs.mB0 = (u16)coefs->mB0;
    mLowPassCoefs.mA1 = (u16)coefs->mA1;
    mDirtyFlags |= 8;
}

void nn::snd::Voice::setBiquadFilterCoefs(nn::snd::BiquadFilterCoefs* coefs)
{
    memcpy(&mBiquadCoefs, coefs, 0xA);
    nn::snd::VoiceImpl* impl = mImpl;
    memcpy(&impl->mBiquadCoefs, &mBiquadCoefs, 0xA);
    impl->mDirtyFlags |= 16;
}

void nn::snd::VoiceImpl::start()
{
    sDspInterface.startVoice((u8)mId);
    mIsPlaying = true;
}

void nn::snd::VoiceImpl::setPitch(f32 pitch)
{
    if (!(pitch >= 0.0f)) pitch = 0.0f;
    mPitch = pitch;
    mDirtyFlags |= 2;
}

void nn::snd::Voice::setState(SndVoiceState state)
{
    mState = state;
    if (state == cSndVoiceState_Stop) mImpl->clearWaveBuffers();
    mImpl->setState(state);
}

void nn::snd::VoiceImpl::setState(SndVoiceState state)
{
    mState = state;
    if (state != cSndVoiceState_Play) {
        if (state == cSndVoiceState_Stop) {
            sDspInterface.stopVoice((u8)mId);
            mIsPlaying = false;
            sDspInterface.resetVoice((u8)mId);
            return;
        }
        if (state == cSndVoiceState_Pause) sDspInterface.stopVoice((u8)mId);
    }
}

void nw::snd::internal::driver::MultiVoice::free()
{
    if (mIsActive) {
        s32 i = 0;
        s32 v = i;
        if (mVoiceNum > 0) {
            do {
                nn::snd::Voice* voices = mVoices[i];
                if (voices) {
                    nn::snd::freeVoice(voices);
                    mVoices[i] = (nn::snd::Voice*)v;
                }
                i++;
            } while (mVoiceNum > i);
        }
        mVoiceNum = v;
        nw::snd::internal::driver::MultiVoiceManager::getInstance()->free(this);
        mIsActive = v;
    }
}

void nw::snd::internal::driver::MultiVoice::stop()
{
    if (mIsStarted) {
        for (s32 i = 0; mVoiceNum > i; i++) {
            nn::snd::Voice* voices = mVoices[i];
            if (voices) voices->setState(cSndVoiceState_Stop);
        }
        mIsStarted = false;
    }
    mIsPausing = false;
    mIsPaused = false;
    mIsStarting = false;
}

nw::snd::internal::driver::SoundThread* nw::snd::internal::driver::SoundThread::construct()
{
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    mProfiledFrameCount = 0;
    mTotalDspCycles = 0;
    mTotalLoad = 0.0f;
    mMaxLoad = 0.0f;
    mInvalidLoadCount = 0;
    mLoadSampleCount = 0;
    __aeabi_memclr((void*)mLoadHistogram, 0x194);
    mIsLoadMeasured = false;
    mLock.mLock = 0;
    mLock.mLockCount = -1;
    mLock.mOwner = 0;
    mSoundFrameCallbacks.mCount = 0;
    mSoundFrameCallbacks.mNode.mNext = &mSoundFrameCallbacks.mNode;
    mSoundFrameCallbacks.mNode.mPrev = &mSoundFrameCallbacks.mNode;
    mPlayerCallbacks.mCount = 0;
    mPlayerCallbacks.mNode.mNext = &mPlayerCallbacks.mNode;
    mPlayerCallbacks.mNode.mPrev = &mPlayerCallbacks.mNode;
    mCore = 0;
    mIsCreated = false;
    field<u8>(this, 0x1F5) = 0;
    mIsProfiling = false;
    mIsFinishing = false;
    mLoadRecords = NULL;
    mLoadRecordMark = 0;
    mLoadRecordCapacity = 0;
    mLoadRecordCount = 0;
    return this;
}

void nw::snd::internal::DriverCommandManager::finalize()
{
    mSendQueue.finalizeQueue();
    mReplyQueue.finalizeQueue();
}

void nn::os::BlockingQueue::finalizeQueue()
{
    mLock.mLockCount = -1;
}

void nw::snd::internal::TaskManager::finalize()
{
    mLock.mLockCount = -1;
    mQueue.finalize();
}

s32 nw::snd::internal::driver::ChannelManager::getRequiredMemorySize(s32 channelNum)
{
    return (channelNum + 1) * 0x144;
}

nw::snd::internal::driver::ChannelManager* nw::snd::internal::driver::ChannelManager::getInstance()
{
    if ((sChannelManagerGuard & 1) == 0 && __cxa_guard_acquire(&sChannelManagerGuard)) {
        sChannelManager.mFreePool.mNext = NULL;
        sChannelManager.mChannels.mCount = 0;
        sChannelManager.mChannels.mNode.mNext = &sChannelManager.mChannels.mNode;
        sChannelManager.mChannels.mNode.mPrev = &sChannelManager.mChannels.mNode;
        sChannelManager.mIsInitialized = false;
        sChannelManager.mChannelNum = 0;
    }
    return &sChannelManager;
}

s32 nw::snd::internal::driver::MultiVoiceManager::getRequiredMemorySize(s32 voiceNum)
{
    return voiceNum * 0x60;
}

nw::snd::internal::driver::MultiVoiceManager* nw::snd::internal::driver::MultiVoiceManager::getInstance()
{
    if ((sMultiVoiceManagerGuard & 1) == 0 && __cxa_guard_acquire(&sMultiVoiceManagerGuard)) {
        sMultiVoiceManager.mIsInitialized = false;
        sMultiVoiceManager.mPriorityList.mCount = 0;
        sMultiVoiceManager.mPriorityList.mNode.mNext = &sMultiVoiceManager.mPriorityList.mNode;
        sMultiVoiceManager.mPriorityList.mNode.mPrev = &sMultiVoiceManager.mPriorityList.mNode;
        sMultiVoiceManager.mFreeList.mCount = 0;
        sMultiVoiceManager.mFreeList.mNode.mNext = &sMultiVoiceManager.mFreeList.mNode;
        sMultiVoiceManager.mFreeList.mNode.mPrev = &sMultiVoiceManager.mFreeList.mNode;
    }
    return &sMultiVoiceManager;
}

nw::snd::internal::TaskManager* nw::snd::internal::TaskManager::getInstance()
{
    if ((sTaskManagerGuard & 1) == 0 && __cxa_guard_acquire(&sTaskManagerGuard)) {
        constructArray((void*)&sTaskManager, (void*)&nw::snd::internal::constructTaskList, 0xC, 3);
        sTaskManager.mCurrentTask = NULL;
        sTaskManager.mIsWaitCanceled = false;
        sTaskManager.mLock.mLock = 0;
        sTaskManager.mLock.mOwner = 0;
        sTaskManager.mLock.mLockCount = -1;
        sTaskManager.mQueue.mNotEmptySemaphore.mCount = 0;
        sTaskManager.mQueue.mNotEmptySemaphore.mWaitingNum = 0;
        sTaskManager.mQueue.mNotFullSemaphore.mCount = 0;
        sTaskManager.mQueue.mNotFullSemaphore.mWaitingNum = 0;
        sTaskManager.mQueue.mLock.mLock = 0;
        sTaskManager.mQueue.mLock.mOwner = 0;
        sTaskManager.mQueue.mLock.mLockCount = -1;
        sTaskManager.mQueue.mWaitingDequeueNum = 0;
        sTaskManager.mQueue.mWaitingEnqueueNum = 0;
    }
    return &sTaskManager;
}

nw::snd::internal::DriverCommandManager* nw::snd::internal::DriverCommandManager::getInstanceForTaskThread()
{
    if ((sTaskDriverCommandManagerGuard & 1) == 0 && __cxa_guard_acquire(&sTaskDriverCommandManagerGuard)) sTaskDriverCommandManager.construct();
    return &sTaskDriverCommandManager;
}

bool nn::snd::DspInterface::setClippingMode(u16 mode)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mClippingMode = mode;
        configs->mDirtyFlags |= 0x8000000;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::setSurroundDepth(s32 depth)
{
    s32 v = depth;
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        if ((u32)v >= 0x8000) v = 0x7FFF;
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mSurroundDepth = v;
        configs->mDirtyFlags |= 0x20000000;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::setAuxFrontBypass(s32 bus, bool isBypassed)
{
    s32 newDirtyFlags;
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mIsAuxFrontBypass[bus] = isBypassed;
        if (bus == 0) {
            newDirtyFlags = configs->mDirtyFlags | 64;
        } else {
            if (bus != 1) goto L18;
            newDirtyFlags = configs->mDirtyFlags | 128;
        }
        configs->mDirtyFlags = newDirtyFlags;
    L18:;
        isAvailable = true;
    }
    return isAvailable;
}

void nn::snd::DspInterface::setAuxReturnVolume(s32 bus, f32 volume)
{
    if (!nn::dsp::isComponentLoaded()) return;
    s32 dirtyFlag = 0;
    data_0042AEBE = dirtyFlag;
    if (bus == 0) {
        dirtyFlag = 0x100;
    } else if (bus == 1) {
        dirtyFlag = 0x200;
    }
    sDspMasterParam.mAuxReturnVolumes[bus] = volume;
    setMasterParam(dirtyFlag, &sDspMasterParam);
}

void nn::snd::DspInterface::setMasterVolume(f32 volume)
{
    if (!nn::dsp::isComponentLoaded()) return;
    data_0042AEBE = 0;
    sDspMasterParam.mMasterVolume = volume;
    setMasterParam(1, &sDspMasterParam);
}

void nn::snd::DspMasterSettings::setAuxCallback(s32 bus, s32 callback, s32 arg)
{
    s32 v3;
    s32 v12;
    s32 v13;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 v2 = ldrex((s32)&mLock);
            if (v2 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v3 = strex(-v2, (s32)&mLock);
        } while (v3 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImpl();
        }
    }
    mLock.mLockCount++;
    s32 v6 = (s32)((u8*)this + bus * 4);
    field<s32>(v6, 0x10) = callback;
    field<s32>(v6, 0x18) = arg;
    if (callback == 0) {
        sDspInterface.setAuxEnabled(bus, mIsAuxEnabled[bus]);
    } else {
        sDspInterface.setAuxEnabled(bus, true);
    }
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            v12 = ldrex((s32)&mLock);
            v13 = strex(-v12, (s32)&mLock);
        } while (v13 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-v12 > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
    }
}

void nn::snd::DspMasterSettings::setAuxEnabled(s32 bus, bool isEnabled)
{
    s32 v3;
    s32 v11;
    s32 v12;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 v2 = ldrex((s32)&mLock);
            if (v2 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v3 = strex(-v2, (s32)&mLock);
        } while (v3 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImpl();
        }
    }
    mLock.mLockCount++;
    mIsAuxEnabled[bus] = isEnabled;
    if (!isEnabled) {
        s32 auxCallbacks = mAuxCallbacks[bus];
        sDspInterface.setAuxEnabled(bus, auxCallbacks == 0 ? auxCallbacks : 1);
    } else {
        sDspInterface.setAuxEnabled(bus, true);
    }
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            v11 = ldrex((s32)&mLock);
            v12 = strex(-v11, (s32)&mLock);
        } while (v12 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-v11 > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
    }
}

void nn::snd::VoiceManager::free(nn::snd::Voice* voice)
{
    s32 v5;
    s32 v7;
    s32 isLocked;
    s32 v11;
    s32 v12;
    if ((mUsedMask & lsl(1, voice->mId)) != 0) {
        if (voice->mState != cSndVoiceState_Stop) voice->setState(cSndVoiceState_Stop);
        s32 currentThread = tls();
        s32 v4 = mLock.mOwner;
        if (currentThread != v4) {
            for (;;) {
                v5 = ldrex((s32)&mLock);
                if (v5 <= 0) break;
                v7 = strex(-v5, (s32)&mLock);
                if (v7 != 0) continue;
                isLocked = 1;
            L1C:;
                set_cp15<7, 10, 0, 4>(0);
                currentThread = isLocked;
                v4 = 0;
                if (currentThread != v4) {
                    mLock.mOwner = tls();
                    goto L23;
                }
                mLock.enterImpl();
                goto L23;
            }
            clrex();
            isLocked = 0;
            goto L1C;
        }
    L23:;
        mLock.mLockCount++;
        nn::snd::Voice* prev = voice->mPrev;
        nn::snd::Voice* next = voice->mNext;
        if (((s32)prev | (s32)next) == 0) {
            mFirst = NULL;
            mLast = NULL;
        } else {
            if (next) {
                next->mPrev = prev;
                if (!prev) mFirst = next;
            }
            if (prev) {
                nn::snd::Voice* next2 = voice->mNext;
                prev->mNext = next2;
                if (!next2) mLast = prev;
            }
        }
        mUsedMask &= ~lsl(1, voice->mId);
        mUsedCount--;
        s32 lockCount = mLock.mLockCount - 1;
        mLock.mLockCount = lockCount;
        if (lockCount == 0) {
            mLock.mOwner = 0;
            do {
                v11 = ldrex((s32)&mLock);
                v12 = strex(-v11, (s32)&mLock);
            } while (v12 != 0);
            set_cp15<7, 10, 0, 4>(0);
            if (-v11 > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
        }
    }
}

nn::snd::FxConfigs* nn::snd::getFxConfigs()
{
    return &sFxConfigs;
}

void nn::snd::MasterSettings::clearAuxEffects(s32 bus)
{
    s32 v3;
    s32 v12;
    s32 v13;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 v2 = ldrex((s32)&mLock);
            if (v2 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v3 = strex(-v2, (s32)&mLock);
        } while (v3 != 0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImplWithoutBarrier();
        }
    }
    mLock.mLockCount++;
    s32 v6 = (s32)((u8*)this + bus * 8);
    nn::snd::SoftwareDelay* softwareDelay = (nn::snd::SoftwareDelay*)field<s32>(v6, 0x30);
    if (softwareDelay) softwareDelay->finalize();
    nn::snd::SoftwareReverb* softwareReverb = (nn::snd::SoftwareReverb*)field<s32>(v6, 0x34);
    if (softwareReverb) softwareReverb->finalize();
    field<s32>(v6, 0x30) = 0;
    field<s32>(v6, 0x34) = 0;
    sDspMasterSettings.setAuxEnabled(bus, false);
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            v12 = ldrex((s32)&mLock);
            v13 = strex(-v12, (s32)&mLock);
        } while (v13 != 0);
        if (-v12 > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
    }
}

nn::snd::FxManager* nn::snd::FxManager::getInstance()
{
    return &sFxManager;
}

void nn::snd::MasterSettings::setHeadphoneConnected(bool isConnected)
{
    mIsHeadphoneConnected = isConnected;
    sDspMasterSettings.setHeadphoneConnected(isConnected);
}

s32 nn::dsp::getHeadphoneStatus(bool* isConnected)
{
    void* sDspComponent2 = sDspComponent;
    if (sDspComponent2) return nn::dsp::ipcGetHeadphoneStatus((s32*)sDspComponent2, isConnected);
    return (s32)(s32)0xC8A0A7F8;
}

s32 nn::snd::countOneBits(u32 bits)
{
    s32 pairSums = bits - (0x55555555 & bits >> 1);
    s32 nibbleSums = (0x33333333 & (u32)pairSums >> 2) + (pairSums & 0x33333333);
    s32 byteSums = nibbleSums + ((u32)nibbleSums >> 4) & 0xF0F0F0F;
    s32 halfSums = byteSums + ((u32)byteSums >> 8);
    return halfSums + ((u32)halfSums >> 16) & 0x3F;
}

void nn::applet::unregisterSleepHandler(nn::applet::SleepHandler* handler)
{
    s32 lockedSection[1];
    s32 v3;
    s32 v11;
    s32 v12;
    field<s32>(lockedSection, 0x0) = (s32)&sSleepHandlerLock;
    if (tls() != sSleepHandlerLock.mOwner) {
        s32 isLocked = 1;
        do {
            s32 v2 = ldrex((s32)&sSleepHandlerLock);
            if (v2 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v3 = strex(-v2, (s32)&sSleepHandlerLock);
        } while (v3 != 0);
        if (isLocked != 0) {
            sSleepHandlerLock.mOwner = tls();
        } else {
            sSleepHandlerLock.enterImplWithoutBarrier();
        }
    }
    data_003F9428 = (S_003F9428*)((u8*)data_003F9428 + 0x1);
    if (handler->mPrev || handler->mNext) {
        nn::applet::SleepHandler* sFirstSleepHandler2 = sFirstSleepHandler;
        if (sFirstSleepHandler2) {
            while (sFirstSleepHandler2 != handler) {
                sFirstSleepHandler2 = sFirstSleepHandler2->mNext;
                if (!sFirstSleepHandler2) goto L4A;
            }
            nn::applet::SleepHandler* prev = sFirstSleepHandler2->mPrev;
            nn::applet::SleepHandler* next = sFirstSleepHandler2->mNext;
            if (prev) {
                prev->mNext = next;
            } else {
                sFirstSleepHandler = next;
            }
            if (next) {
                next->mPrev = prev;
            } else {
                sLastSleepHandler = prev;
            }
            sFirstSleepHandler2->mPrev = NULL;
            sFirstSleepHandler2->mNext = NULL;
            s32 v8 = field<s32>(lockedSection, 0x0);
            s32 v9 = field<s32>(v8, 0x8) - 1;
            field<s32>(v8, 0x8) = v9;
            if (v9 == 0) {
                field<s32>(v8, 0x4) = 0;
                do {
                    s32 v10 = ldrex(v8);
                    v9 = -v10;
                    v11 = strex(v9, v8);
                } while (v11 != 0);
                if (v9 > 1) v9 = ::svc<0x22, 0x3f>(v12, sAddressArbiter, v8, 0, 1, (s32)handler, 0);
            }
            return;
        }
    }
L4A:;
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lockedSection))->~ScopedLock();
}

void nn::applet::registerSleepHandler(nn::applet::SleepHandler* handler)
{
    s32 lockedSection[1];
    s32 v3;
    s32 v9;
    s32 v8;
    s32 v13;
    s32 v15;
    s32 v12;
    s32 v17;
    field<s32>(lockedSection, 0x0) = (s32)&sSleepHandlerLock;
    if (tls() != sSleepHandlerLock.mOwner) {
        s32 isLocked = 1;
        do {
            s32 v2 = ldrex((s32)&sSleepHandlerLock);
            if (v2 <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            v3 = strex(-v2, (s32)&sSleepHandlerLock);
        } while (v3 != 0);
        if (isLocked != 0) {
            sSleepHandlerLock.mOwner = tls();
        } else {
            sSleepHandlerLock.enterImplWithoutBarrier();
        }
    }
    data_003F9428 = (S_003F9428*)((u8*)data_003F9428 + 0x1);
    if (!handler->mPrev && !handler->mNext) {
        nn::applet::SleepHandler* sFirstSleepHandler2 = sFirstSleepHandler;
        if (!sFirstSleepHandler2) {
            sFirstSleepHandler = handler;
            sLastSleepHandler = handler;
            handler->mPrev = NULL;
            (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lockedSection))->~ScopedLock();
            return;
        }
        for (;;) {
            if (sFirstSleepHandler2 != handler) {
                if (handler->mPriority < sFirstSleepHandler2->mPriority) break;
                sFirstSleepHandler2 = sFirstSleepHandler2->mNext;
                if (sFirstSleepHandler2) continue;
                nn::applet::SleepHandler* sLastSleepHandler2 = sLastSleepHandler;
                sLastSleepHandler2->mNext = handler;
                handler->mPrev = sLastSleepHandler2;
                handler->mNext = NULL;
                sLastSleepHandler = handler;
                (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lockedSection))->~ScopedLock();
                return;
            }
            v8 = field<s32>(lockedSection, 0x0);
            v9 = field<s32>(v8, 0x8) - 1;
            field<s32>(v8, 0x8) = v9;
            if (v9 != 0) return;
            v13 = v8;
            field<s32>(v8, 0x4) = 0;
            do {
                s32 v14 = ldrex(v13);
                v9 = -v14;
                v15 = strex(v9, v13);
            } while (v15 != 0);
            if (v9 <= 1) return;
        L5C:;
            s32 v16 = ::svc<0x22, 0x3f>(v17, sAddressArbiter, v8, 0, 1, (s32)handler, 0);
            return;
        }
        nn::applet::SleepHandler* prev = sFirstSleepHandler2->mPrev;
        handler->mNext = sFirstSleepHandler2;
        handler->mPrev = prev;
        nn::applet::SleepHandler* prev2 = sFirstSleepHandler2->mPrev;
        if (prev2) {
            prev2->mNext = handler;
        } else {
            sFirstSleepHandler = handler;
        }
        sFirstSleepHandler2->mPrev = handler;
        v8 = field<s32>(lockedSection, 0x0);
        v9 = field<s32>(v8, 0x8) - 1;
        field<s32>(v8, 0x8) = v9;
        if (v9 == 0) {
            s32 v10 = v8;
            field<s32>(v8, 0x4) = 0;
            do {
                s32 v11 = ldrex(v10);
                v9 = -v11;
                v12 = strex(v9, v10);
            } while (v12 != 0);
            if (v9 > 1) goto L5C;
        }
    } else {
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lockedSection))->~ScopedLock();
        v9 = (s32)lockedSection;
    }
}

void nw::snd::initializeSoundSystem(nw::snd::SoundSystemParam* param, s32 work)
{
    s32 freeMemory = work;
    if (!sIsSoundSystemInitialized) {
        if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
        sHardwareManager.initialize();
        if (!sIsDriverCommandInitialized) {
            s32 soundThreadCommandSize = param->mSoundThreadCommandSize;
            s32 commandSize = soundThreadCommandSize + param->mTaskThreadCommandSize;
            nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
            instance->initialize(freeMemory, param->mSoundThreadCommandSize);
            nw::snd::internal::DriverCommandManager* instanceForTaskThread = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
            instanceForTaskThread->initialize(soundThreadCommandSize + freeMemory, param->mTaskThreadCommandSize);
            freeMemory += commandSize;
            sIsDriverCommandInitialized = true;
        }
        s32 soundThreadStack = 0;
        s32 auxThreadStack = soundThreadStack;
        if (param->mCreatesSoundThread) {
            s32 soundThreadStackSize = param->mSoundThreadStackSize;
            soundThreadStack = freeMemory;
            freeMemory += soundThreadStackSize;
            if (param->mSoundThreadCore == 1) {
                auxThreadStack = freeMemory;
                freeMemory += soundThreadStackSize;
            }
        }
        nw::snd::internal::driver::SoundThread::getInstance()->initialize();
        nw::snd::internal::driver::MultiVoice* multiVoice = (nw::snd::internal::driver::MultiVoice*)(param->mTaskThreadStackSize + freeMemory);
        nw::snd::internal::TaskManager::getInstance()->initialize();
        s32 taskThreadStackSize = param->mTaskThreadStackSize;
        sTaskThreadStack.mAddress = freeMemory;
        sTaskThreadStack.mSize = taskThreadStackSize;
        s32 channelMemory = (s32)((u8*)multiVoice + nw::snd::internal::driver::MultiVoiceManager::getInstance()->getRequiredMemorySize(sSoundVoiceNum));
        s32 multiVoiceSize = nw::snd::internal::driver::MultiVoiceManager::getInstance()->getRequiredMemorySize(sSoundVoiceNum);
        nw::snd::internal::driver::MultiVoiceManager::getInstance()->initialize(multiVoice, multiVoiceSize);
        s32 profileBuffer = nw::snd::internal::driver::ChannelManager::getInstance()->getRequiredMemorySize(sSoundVoiceNum) + channelMemory;
        s32 channelSize = nw::snd::internal::driver::ChannelManager::getInstance()->getRequiredMemorySize(sSoundVoiceNum);
        nw::snd::internal::driver::ChannelManager::getInstance()->initialize(channelMemory, channelSize);
        nw::snd::internal::driver::initializeSequenceVariables();
        nw::snd::internal::TaskThread* instance16 = nw::snd::internal::TaskThread::getInstance();
        instance16->create(param->mTaskThreadPriority, &sTaskThreadStack);
        if (param->mCreatesSoundThread) {
            nw::snd::internal::driver::SoundThread* instance18 = nw::snd::internal::driver::SoundThread::getInstance();
            s32 soundThreadPriority = param->mSoundThreadPriority;
            s32 soundThreadStackSize2 = param->mSoundThreadStackSize;
            instance18->create(soundThreadStack, soundThreadStackSize2, soundThreadPriority, auxThreadStack, soundThreadStackSize2, soundThreadPriority, param->mSoundThreadCore, param->mIsProfiling);
        }
        if (param->mIsProfiling && param->mProfileNum > 0) {
            nw::snd::internal::driver::SoundThread* instance21 = nw::snd::internal::driver::SoundThread::getInstance();
            instance21->setProfileBuffer(profileBuffer, param->mProfileNum);
        }
        sIsSoundThreadCreated = param->mCreatesSoundThread;
        sIsSoundSystemInitialized = true;
    }
}

s32 nw::snd::getSoundSystemMemorySize(nw::snd::SoundSystemParam* param)
{
    s32 threadMemorySize = param->mSoundThreadCommandSize + param->mTaskThreadCommandSize + param->mTaskThreadStackSize;
    s32 multiVoiceSize = nw::snd::internal::driver::MultiVoiceManager::getInstance()->getRequiredMemorySize(sSoundVoiceNum);
    s32 totalSize = nw::snd::internal::driver::ChannelManager::getInstance()->getRequiredMemorySize(sSoundVoiceNum) + multiVoiceSize + threadMemorySize;
    if (param->mCreatesSoundThread == 1) totalSize += param->mSoundThreadStackSize;
    if (param->mSoundThreadCore == 1) totalSize += param->mSoundThreadStackSize;
    if (param->mIsProfiling) {
        s32 profileNum = param->mProfileNum;
        if (profileNum > 0) totalSize = totalSize + (profileNum << 3);
    }
    return totalSize;
}

void nw::snd::finalizeSoundSystem()
{
    if (sIsSoundSystemInitialized) {
        nw::snd::internal::TaskManager::getInstance();
        nw::snd::internal::TaskThread::getInstance()->destroy();
        nw::snd::internal::TaskManager::getInstance()->finalize();
        nw::snd::internal::driver::SoundThread::getInstance()->destroy();
        nw::snd::internal::driver::SoundThread::getInstance()->clearProfileBuffer();
        nw::snd::internal::driver::ChannelManager::getInstance()->finalize();
        nw::snd::internal::driver::MultiVoiceManager::getInstance()->finalize();
        if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
        sHardwareManager.finalize();
        sTaskThreadStack.clear();
        nw::snd::internal::driver::SoundThread::getInstance()->finalize();
        nw::snd::internal::DriverCommandManager::getInstance()->finalize();
        nw::snd::internal::DriverCommandManager::getInstanceForTaskThread()->finalize();
        sIsDriverCommandInitialized = false;
        sIsSoundSystemInitialized = false;
    }
}

bool nw::snd::internal::TaskThread::create(s32 priority, nw::snd::internal::ThreadStack* stack)
{
    s32 b30[5];
    s32 v10;
    s32 v12;
    if (mIsCreated) {
        mIsFinishing = true;
        nw::snd::internal::TaskManager::getInstance()->cancelWait();
        field<s32>(b30, 0x10) = mThread.mHandle;
        s32 waitResult = nn::svc::WaitSynchronizationN((s32*)((s32)b30 + 0xC), (nn::Handle*)((s32)b30 + 16), 1, false, -1, -1);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
        mThread.mCanFinalize = true;
        ((nn::os::Thread*)this)->join();
        s32 handle = mThread.mHandle;
        if (handle != 0) {
            s32 v9 = svc<0x23, 0x1>(v10, handle);
            mThread.mHandle = 0;
        }
        mLock.mLockCount = -1;
        mIsCreated = false;
    }
    mIsFinishing = false;
    do {
        s32 v11 = ldrex((s32)&mLock);
        v12 = strex(1, (s32)&mLock);
    } while (v12 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
    field<s32>(b30, 0x0) = 4;
    field<s32>(b30, 0x10) = (s32)this;
    field<s32>(b30, 0x4) = (s32)&nn::os::copyThreadParameter;
    field<s32>(b30, 0x8) = (s32)&nn::os::destroyThreadParameter;
    field<s32>(b30, 0xC) = (s32)&nn::os::invokeThreadFunction;
    s32 startResult = nn::os::startThread(&mThread, (nn::os::ThreadArgumentInfo*)b30, (void*)&method<nw::snd::internal::TaskThread, &nw::snd::internal::TaskThread::run>, (void*)((s32)b30 + 16), stack->mAddress + stack->mSize, priority, -2, false);
    if ((startResult & 0x7E00000) != 0x600000 && (s32)((u32)startResult >> 0x1F) != 0) nn::err::handleFailedResult(startResult);
    s32 v17 = (startResult >> 0x1F) + 1;
    s32 v18 = v17 - 1;
    if (v18 + 1 != 0) mIsCreated = true;
    if (v18 + 1 != 0) v17 = 1;
    return v17;
}

void nw::snd::internal::TaskThread::destroy()
{
    s32 signaledIndex;
    nn::Handle handle;
    s32 v9;
    s32 isCreated = mIsCreated;
    if (isCreated != 0) {
        mIsFinishing = true;
        nw::snd::internal::TaskManager::getInstance()->cancelWait();
        handle.mValue = mThread.mHandle;
        s32 waitResult = nn::svc::WaitSynchronizationN(&signaledIndex, &handle, 1, false, -1, -1);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
        mThread.mCanFinalize = true;
        ((nn::os::Thread*)this)->join();
        isCreated = mThread.mHandle;
        if (isCreated != 0) {
            isCreated = svc<0x23, 0x1>(v9, isCreated);
            mThread.mHandle = 0;
        }
        mLock.mLockCount = -1;
        mIsCreated = false;
    }
}

void nw::snd::internal::driver::SoundThread::initialize()
{
    s32 v2;
    do {
        s32 v = ldrex((s32)&mLock);
        v2 = strex(1, (s32)&mLock);
    } while (v2 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
}

void nw::snd::internal::driver::SoundThread::setProfileBuffer(s32 buffer, s32 num)
{
    s32 b18[1];
    new (b18) nn::os::BarrierScopedLock(&mLock);
    if (!mIsProfiling || buffer == 0) {
        (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)b18))->~BarrierScopedLock();
        return;
    }
    mProfileBuffer = buffer;
    mProfileCapacity = num;
    mProfileCount = 0;
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)b18))->~BarrierScopedLock();
}

bool nw::snd::internal::driver::SoundThread::create(s32 stack, s32 stackSize, s32 priority, s32 auxStack, s32 auxStackSize, s32 auxPriority, s32 core, bool isProfiling)
{
    s32 b30[3];
    nn::snd::ThreadParameter threadParameter;
    nw::snd::internal::driver::SoundThread* soundThread;
    bool v4;
    if (!mIsCreated) {
        mIsCreated = true;
        mIsFinishing = false;
        mIsProfiling = isProfiling;
    }
    mCore = core;
    threadParameter.mStack = stack;
    threadParameter.mStackSize = stackSize;
    field<s32>(b30, 0x4) = auxStackSize;
    field<s32>(b30, 0x8) = auxPriority;
    if (core == 1) priority = 0;
    threadParameter.mPriority = priority;
    field<s32>(b30, 0x0) = auxStack;
    if ((sSoundThreadGuard & 1) != 0) {
        soundThread = &sSoundThread;
        if ((sSoundThreadGuard & 1) != 0) goto L37;
    } else {
        bool v = __cxa_guard_acquire(&sSoundThreadGuard);
        if (!v) {
            soundThread = &sSoundThread;
            if ((sSoundThreadGuard & 1) != 0) goto L37;
        } else {
            sSoundThread.construct();
            soundThread = &sSoundThread;
            if ((sSoundThreadGuard & 1) != 0) goto L37;
        }
    }
    v4 = __cxa_guard_acquire(&sSoundThreadGuard);
    if (v4) soundThread->construct();
L37:;
    s32 result = nn::snd::startSoundThread(&threadParameter, (s32)&nw::snd::internal::driver::SoundThread::frameCallback, &sSoundThread, core == 1 ? (nn::snd::ThreadParameter*)b30 : NULL, (s32)&nw::snd::internal::driver::SoundThread::userCallback, (s32)soundThread, core);
    nn::snd::enableSoundThreadTickCounter(isProfiling);
    return (result >> 0x1F) + 1;
}

void nw::snd::internal::driver::SoundThread::clearProfileBuffer()
{
    s32 b10[1];
    new (b10) nn::os::BarrierScopedLock(&mLock);
    mProfileBuffer = 0;
    mProfileCapacity = 0;
    mProfileCount = 0;
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)b10))->~BarrierScopedLock();
}

void nw::snd::internal::driver::SoundThread::userCallback(nw::snd::internal::driver::SoundThread* thread)
{
    if (thread->mUserCallback == 0) return;
    ((void (*)(s32))thread->mUserCallback)(thread->mUserCallbackArg);
}

void nw::snd::internal::driver::SoundThread::destroy()
{
    if (mIsCreated) {
        mIsFinishing = true;
        nn::snd::finalizeSoundThread();
        mIsCreated = false;
    }
}

void nw::snd::internal::driver::SoundThread::finalize()
{
    s32 v6;
    if (mIsCreated) {
        mIsFinishing = true;
        nn::snd::finalizeSoundThread();
        mIsCreated = false;
    }
    nw::ut::internal::LinkListNode* next = mPlayerCallbacks.mNode.mNext;
    s32 v3 = next != &mPlayerCallbacks.mNode ? 0 : 1;
    if ((v3 ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode = next;
            next = next->mNext;
            vcall<void>(((u8*)linkListNode + -0x4), 0x10);
            v6 = next != &mPlayerCallbacks.mNode ? 0 : 1;
        } while ((v6 ^ 1) != 0);
    }
    mLock.mLockCount = -1;
}

nw::snd::internal::driver::SoundThread* nw::snd::internal::driver::SoundThread::destruct()
{
    mPlayerCallbacks.eraseRange(mPlayerCallbacks.mNode.mNext, &mPlayerCallbacks.mNode);
    mSoundFrameCallbacks.eraseRange(mSoundFrameCallbacks.mNode.mNext, &mSoundFrameCallbacks.mNode);
    return this;
}

nw::snd::internal::driver::MultiVoice* nw::snd::internal::driver::MultiVoiceManager::alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg)
{
    if ((s32)mFreeList.mCount == 0) {
        if ((s32)mPriorityList.mCount == 0) return NULL;
        nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
        if (field<s32>(next, -0x18) > priority) return NULL;
        s32 droppedCallback = field<s32>(next, -0x4C);
        s32 droppedCallbackArg = field<s32>(next, -0x48);
        s32 v3 = field<s32>(next, -0x50);
        ((nw::snd::internal::driver::MultiVoice*)((u8*)next + -0x58))->stop();
        ((nw::snd::internal::driver::MultiVoice*)((u8*)next + -0x58))->free();
        if (droppedCallback != 0) ((void (*)(s32, s32, s32))droppedCallback)((s32)((u8*)next + -0x58), 2, droppedCallbackArg);
        if (v3 == 0) return NULL;
    }
    nw::snd::internal::driver::MultiVoice* multiVoice = (nw::snd::internal::driver::MultiVoice*)((u8*)mFreeList.mNode.mNext + -0x58);
    if (multiVoice->alloc(voiceNum, priority, callback, callbackArg)) {
        multiVoice->mPriority = (u8)priority;
        insertByPriority(multiVoice);
        return multiVoice;
    }
    return NULL;
}

void nw::snd::internal::driver::MultiVoiceManager::initialize(nw::snd::internal::driver::MultiVoice* voices, s32 size)
{
    if (!mIsInitialized) {
        nw::snd::internal::driver::MultiVoice* multiVoice = voices;
        s32 i = 0;
        s32 voiceNum = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)size)) >> 32) >> 6;
        s32 v2 = voiceNum;
        s32 v3 = 0;
        if (v2 > v3) {
            do {
                nw::snd::internal::driver::MultiVoice* multiVoice2 = multiVoice;
                if (multiVoice2) multiVoice2->construct();
                mFreeList.insert(&mFreeList.mNode, &multiVoice2->mLink);
                i++;
                v2 = i;
                v3 = voiceNum;
                multiVoice = (nw::snd::internal::driver::MultiVoice*)((u8*)multiVoice + 0x60);
            } while (v2 < v3);
        }
        mIsInitialized = true;
    }
}

void nw::snd::internal::driver::MultiVoiceManager::insertByPriority(nw::snd::internal::driver::MultiVoice* voice)
{
    s32 v3;
    mFreeList.erase(&voice->mLink);
    nw::ut::internal::LinkListNode* linkListNode = &mPriorityList.mNode;
    nw::ut::internal::LinkListNode* linkListNode2 = linkListNode;
    s32 v2 = linkListNode2 != mPriorityList.mNode.mNext ? 0 : 1;
    if ((v2 ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* prev = linkListNode2->mPrev;
            if (field<s32>(prev, -0x18) <= voice->mPriority) break;
            linkListNode = prev;
            linkListNode2 = linkListNode;
            v3 = linkListNode2 != mPriorityList.mNode.mNext ? 0 : 1;
        } while ((v3 ^ 1) != 0);
    }
    mPriorityList.insert(linkListNode, &voice->mLink);
}

void nw::snd::internal::driver::MultiVoiceManager::updateAll()
{
    s32 v4;
    s32 v8;
    s32 v12;
    nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
    s32 v = next != &mPriorityList.mNode ? 0 : 1;
    if ((v ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode = next;
            next = next->mNext;
            ((nw::snd::internal::driver::MultiVoice*)((u8*)linkListNode + -0x58))->updateStatus();
            v4 = next != &mPriorityList.mNode ? 0 : 1;
        } while ((v4 ^ 1) != 0);
    }
    nw::ut::internal::LinkListNode* next2 = mPriorityList.mNode.mNext;
    s32 v5 = next2 != &mPriorityList.mNode ? 0 : 1;
    if ((v5 ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode2 = next2;
            next2 = next2->mNext;
            ((nw::snd::internal::driver::MultiVoice*)((u8*)linkListNode2 + -0x58))->calc();
            v8 = next2 != &mPriorityList.mNode ? 0 : 1;
        } while ((v8 ^ 1) != 0);
    }
    nw::ut::internal::LinkListNode* next3 = mPriorityList.mNode.mNext;
    s32 v9 = next3 != &mPriorityList.mNode ? 0 : 1;
    if ((v9 ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode3 = next3;
            next3 = next3->mNext;
            ((nw::snd::internal::driver::MultiVoice*)((u8*)linkListNode3 + -0x58))->update();
            v12 = next3 != &mPriorityList.mNode ? 0 : 1;
        } while ((v12 ^ 1) != 0);
    }
}

void nw::snd::internal::driver::MultiVoiceManager::changePriority(nw::snd::internal::driver::MultiVoice* voice)
{
    s32 v10;
    nw::ut::internal::LinkListNode* next = &voice->mLink;
    mPriorityList.erase(next);
    mFreeList.insert(&mFreeList.mNode, next);
    insertByPriority(voice);
    s32 v6 = next != &mPriorityList.mNode ? 0 : 1;
    if ((v6 ^ 1) != 0) {
        do {
            s32 otherPriority = field<s32>(next, -0x18);
            if (otherPriority <= 1) break;
            if (otherPriority != 0x7FFF) ((nw::snd::internal::driver::MultiVoice*)((u8*)next + -0x58))->updateVoicePriority();
            next = next->mNext;
            v10 = next != &mPriorityList.mNode ? 0 : 1;
        } while ((v10 ^ 1) != 0);
    }
}

s32 nw::snd::internal::driver::MultiVoiceManager::dropLowestPriorityVoice(s32 priority)
{
    if ((s32)mPriorityList.mCount != 0) {
        nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
        if (field<s32>(next, -0x18) <= priority) {
            s32 v = field<s32>(next, -0x4C);
            s32 v2 = field<s32>(next, -0x48);
            s32 v3 = field<s32>(next, -0x50);
            ((nw::snd::internal::driver::MultiVoice*)((u8*)next + -0x58))->stop();
            ((nw::snd::internal::driver::MultiVoice*)((u8*)next + -0x58))->free();
            if (v != 0) ((void (*)(s32, s32, s32))v)((s32)((u8*)next + -0x58), 2, v2);
            return v3;
        }
    }
    return 0;
}

void nw::snd::internal::driver::MultiVoiceManager::finalize()
{
    u32 count;
    if (mIsInitialized) {
        while ((s32)mPriorityList.mCount != 0) {
            nw::snd::internal::driver::MultiVoice* multiVoice2 = (nw::snd::internal::driver::MultiVoice*)((u8*)mPriorityList.mNode.mNext + -0x58);
            multiVoice2->stop();
            s32 callback = multiVoice2->mCallback;
            if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)multiVoice2, 1, multiVoice2->mCallbackArg);
            multiVoice2->free();
        }
        for (;;) {
            count = mFreeList.mCount;
            if ((s32)count == 0) break;
            nw::ut::internal::LinkListNode* next = mFreeList.mNode.mNext;
            mFreeList.eraseNode(next);
            ((nw::snd::internal::driver::MultiVoice*)((u8*)next + -0x58))->destruct();
        }
        mIsInitialized = count;
    }
}

void nw::snd::internal::driver::ChannelManager::initialize(s32 buffer, s32 size)
{
    if (!mIsInitialized) {
        mChannelNum = ((nw::snd::internal::PoolImpl*)this)->create(buffer, size, 0x144);
        mBuffer = buffer;
        mBufferSize = size;
        mIsInitialized = true;
    }
}

void nw::snd::internal::driver::ChannelManager::updateAll()
{
    s32 v4;
    nw::ut::internal::LinkListNode* next = mChannels.mNode.mNext;
    s32 v = next != &mChannels.mNode ? 0 : 1;
    if ((v ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode = next;
            next = next->mNext;
            ((nw::snd::internal::driver::Channel*)((u8*)linkListNode + -0x13C))->update(true);
            v4 = next != &mChannels.mNode ? 0 : 1;
        } while ((v4 ^ 1) != 0);
    }
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::ChannelManager::alloc()
{
    void* channel_ = ((nw::snd::internal::PoolImpl*)this)->alloc();
    if (channel_) ((nw::snd::internal::driver::Channel*)channel_)->construct();
    mChannels.insert(&mChannels.mNode, (nw::ut::internal::LinkListNode*)((u8*)channel_ + 0x13C));
    return (nw::snd::internal::driver::Channel*)channel_;
}

void nw::snd::internal::driver::ChannelManager::finalize()
{
    s32 v4;
    if (mIsInitialized) {
        nw::ut::internal::LinkListNode* next = mChannels.mNode.mNext;
        s32 v = next != &mChannels.mNode ? 0 : 1;
        if ((v ^ 1) != 0) {
            do {
                nw::ut::internal::LinkListNode* linkListNode = next;
                next = next->mNext;
                ((nw::snd::internal::driver::Channel*)((u8*)linkListNode + -0x13C))->stop();
                v4 = next != &mChannels.mNode ? 0 : 1;
            } while ((v4 ^ 1) != 0);
        }
        ((nw::snd::internal::PoolImpl*)this)->destroy(mBuffer, mBufferSize);
        mIsInitialized = false;
    }
}

nw::snd::internal::driver::ChannelManager* nw::snd::internal::driver::ChannelManager::destruct()
{
    mChannels.eraseRange(mChannels.mNode.mNext, &mChannels.mNode);
    return this;
}

void nw::snd::internal::driver::HardwareManager::initialize()
{
    if (!mIsInitialized) {
        for (s32 i = 0; i < 2; i++) {
            s32 v = (s32)((u8*)this + i * 4);
            nn::snd::getAuxCallback((s8)i, (s32*)(v + 0x7C), (s32*)(v + 0x284));
            nn::snd::registerAuxCallback((s8)i, 0, 0);
        }
        s32 filterIndex = 0;
        s32 filterCount = filterIndex;
        s32 zero_ = filterIndex;
        do {
            mBiquadFilterTable[filterIndex] = zero_;
            s32 v9 = (s32)((u8*)this + filterIndex * 4 + 0x4);
            filterCount += 2;
            filterIndex += 2;
            field<s32>(v9, 0x84) = zero_;
        } while (filterCount < 128);
        mBiquadFilterTable[1] = (s32)&sBiquadFilterLpf;
        mBiquadFilterTable[2] = (s32)&sBiquadFilterHpf;
        mBiquadFilterTable[3] = (s32)&sBiquadFilterBpf512;
        mBiquadFilterTable[4] = (s32)&sBiquadFilterBpf1024;
        mBiquadFilterTable[5] = (s32)&sBiquadFilterBpf2048;
        nn::snd::setMasterVolume(1.0f);
        SndOutputMode v12 = nn::snd::getOutputMode();
        if (v12 == cSndOutputMode_Mono) {
            mOutputMode = (SndOutputMode)zero_;
        } else if (v12 == cSndOutputMode_Stereo) {
            mOutputMode = cSndOutputMode_Stereo;
        } else if (v12 == cSndOutputMode_Surround) {
            mOutputMode = cSndOutputMode_Surround;
        }
        mIsInitialized = true;
    }
}

void nw::snd::internal::driver::HardwareManager::finalize()
{
    if (mIsInitialized) {
        s32 i = 0;
        s32 v = i;
        do {
            finalizeEffects((u8)i);
            s32 v4 = (s32)((u8*)this + i * 4);
            nn::snd::registerAuxCallback((s8)i, field<s32>(v4, 0x7C), field<s32>(v4, 0x284));
            i++;
            field<s32>(v4, 0x7C) = v;
            field<s32>(v4, 0x284) = v;
        } while (i < 2);
        mIsInitialized = v;
    }
}

void nw::snd::internal::driver::initializeSequenceVariables()
{
    s32 variables = (s32)data_00425C26;
    s32 i = 8;
    do {
        i--;
        field<u16>(variables, 0x2) = -1;
        field<u16>(variables, 0x4) = -1;
        variables += 4;
    } while (i != 0);
}

void nw::snd::internal::driver::MultiVoice::updateStatus()
{
    if (mIsActive && mIsStarted && mVoices[0]) {
        nn::snd::WaveBuffer* lastWaveBuffer = mLastWaveBuffer;
        if (lastWaveBuffer && lastWaveBuffer->mStatus == cSndWaveBufferStatus_Done) {
            s32 callback = mCallback;
            if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)this, 0, mCallbackArg);
            mIsStarted = false;
            mIsStarting = false;
        }
    }
}

void nw::snd::internal::driver::MultiVoice::updateVoicePriority()
{
    if (mPriority != 1) {
        for (s32 i = 0; mVoiceNum > i; i++) {
            nn::snd::Voice* voices = mVoices[i];
            if (voices) voices->setPriority(mPriority);
        }
    }
}

void nw::snd::internal::driver::MultiVoice::calc()
{
    nn::snd::BiquadFilterCoefs biquadFilterCoefs;
    s32* p;
    f32 volume;
    f32 outputVolume_;
    if (mIsStarting) {
        if ((mSyncFlags & 4) == 0) {
            p = &sHardwareManagerGuard;
            if ((mSyncFlags & 64) == 0) {
                if ((mSyncFlags & 8) == 0) goto L49;
                goto L44;
            }
        } else {
            f32 pitch = mPitch;
            for (s32 i = 0; mVoiceNum > i; i++) {
                nn::snd::Voice* voices = mVoices[i];
                if (voices) voices->setPitch(pitch);
            }
            mSyncFlags &= ~4;
            p = &sHardwareManagerGuard;
            if ((mSyncFlags & 64) == 0) {
                if ((mSyncFlags & 8) == 0) goto L49;
                goto L44;
            }
        }
        volume = mVolume;
        if ((*p & 1) == 0 && __cxa_guard_acquire(p)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
        outputVolume_ = sHardwareManager.getOutputVolume() * volume;
        for (s32 j = 0; mVoiceNum > j; j++) {
            nn::snd::Voice* voices2 = mVoices[j];
            if (voices2) voices2->setVolume(outputVolume_);
        }
        mSyncFlags &= ~64;
        if ((mSyncFlags & 8) == 0) goto L49;
    L44:;
        updateMix();
        mSyncFlags &= ~8;
    L49:;
        if ((mSyncFlags & 16) == 0) {
            if ((mSyncFlags & 32) == 0) return;
        } else {
            s32 cutoff = nw::snd::internal::Util::calcLowPassFreq(mLowPassFreq);
            for (s32 k = 0; mVoiceNum > k; k++) {
                nn::snd::Voice* voices3 = mVoices[k];
                if (voices3) {
                    if ((u32)cutoff < 0x3E80) {
                        voices3->enableLowPassFilter(true);
                        voices3->setLowPassFreq(cutoff);
                    } else {
                        voices3->enableLowPassFilter(false);
                    }
                }
            }
            mSyncFlags &= ~16;
            if ((mSyncFlags & 32) == 0) return;
        }
        for (s32 m = 0; mVoiceNum > m; m++) {
            nn::snd::Voice* voices4 = mVoices[m];
            if (voices4) {
                if ((*p & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
                s32 filterCallback = ((s32*)&data_00430E34)[mBiquadFilterType];
                if (filterCallback != 0 && !(mBiquadFilterValue <= 0.0f)) {
                    voices4->enableBiquadFilter(true);
                    vcall<void>(filterCallback, 0x8, mBiquadFilterType, (s32)&biquadFilterCoefs, mBiquadFilterValue);
                    voices4->setBiquadFilterCoefs(&biquadFilterCoefs);
                } else {
                    voices4->enableBiquadFilter(false);
                }
            }
        }
        mSyncFlags &= ~32;
    }
}

bool nw::snd::internal::driver::MultiVoice::alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg)
{
    if (voiceNum > 2) {
        voiceNum = 2;
    } else if (voiceNum < 1) {
        voiceNum = 1;
    }
    mVoiceNum = 0;
    mIsInitializing = true;
    s32 clampedVoiceNum = voiceNum;
    mIsAllocFailed = false;
    if (voiceNum != 1) {
        s32 i = 0;
        if (clampedVoiceNum > 0) {
            for (;;) {
                nn::snd::Voice* voice = nn::snd::allocVoice(usat<15>(priority), (s32)&nw::snd::internal::driver::MultiVoice::voiceCallback, this);
                if (!voice) {
                    if (nw::snd::internal::driver::MultiVoiceManager::getInstance()->dropLowestPriorityVoice(usat<15>(priority)) != 0) continue;
                    mIsAllocFailed = true;
                }
                mVoices[i] = voice;
                i++;
                mVoiceNum++;
                if (i >= clampedVoiceNum) break;
            }
        }
        if (mIsAllocFailed) {
            s32 j = 0;
            if (mVoiceNum <= 0) return false;
            for (;;) {
                nn::snd::Voice* voices = mVoices[j];
                if (voices) nn::snd::freeVoice(voices);
                j++;
                if (mVoiceNum <= j) return false;
            }
        }
    } else {
        nn::snd::Voice* voice2 = nn::snd::allocVoice(usat<15>(priority), (s32)&nw::snd::internal::driver::MultiVoice::singleVoiceCallback, this);
        if (!voice2) return false;
        mVoices[0] = voice2;
        mVoiceNum = 1;
    }
    mIsInitializing = false;
    mCallbackArg = callbackArg;
    mCallback = callback;
    mSyncFlags = 0;
    mIsPaused = false;
    mIsPausing = false;
    mIsStarted = false;
    mLastWaveBuffer = NULL;
    mVolume = 1.0f;
    mLowPassFreq = 1.0f;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    mPan = 0.0f;
    mSurroundPan = 0.0f;
    mMainSend = 1.0f;
    mFxSends[0] = 0.0f;
    mFxSends[1] = 0.0f;
    mPitch = 1.0f;
    mPanMode = 0;
    mPanCurve = 0;
    mIsActive = true;
    return true;
}

void nw::snd::internal::driver::MultiVoice::update()
{
    bool isStarted;
    u16 syncFlags;
    if (mIsActive) {
        s32 command = 0;
        s32 isStartRequested = mSyncFlags & 1;
        if (isStartRequested != 0) {
            isStarted = mIsStarted;
            if (mIsStarting) goto LE;
        } else {
            isStarted = mIsStarted;
            if (isStartRequested != 0) goto LE;
        }
        if (!isStarted) goto L5A;
        goto L4C;
    LE:;
        if (!isStarted) {
            f32 pitch = mPitch;
            for (s32 i = 0; mVoiceNum > i; i++) {
                nn::snd::Voice* voices = mVoices[i];
                if (voices) voices->setPitch(pitch);
            }
            updateMix();
            f32 volume = mVolume;
            if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
            f32 outputVolume_ = sHardwareManager.getOutputVolume() * volume;
            for (s32 j = 0; mVoiceNum > j; j++) {
                nn::snd::Voice* voices2 = mVoices[j];
                if (voices2) voices2->setVolume(outputVolume_);
            }
            mIsStarted = true;
            command = 1;
            mSyncFlags = (u16)((u16)(mSyncFlags & ~1) & ~4) & ~8;
        }
    L4C:;
        syncFlags = mSyncFlags;
        if ((syncFlags & 2) != 0 && mIsStarting) {
            if (!mIsPaused) {
                mIsPausing = false;
                command = 1;
            } else {
                mIsPausing = true;
                command = 3;
            }
            mSyncFlags = syncFlags & ~2;
        }
    L5A:;
        if (command == 1) {
            for (s32 k = 0; mVoiceNum > k; k++) {
                nn::snd::Voice* voices3 = mVoices[k];
                if (voices3) voices3->setState(cSndVoiceState_Play);
            }
        } else if (command == 2) {
            for (s32 m = 0; mVoiceNum > m; m++) {
                nn::snd::Voice* voices4 = mVoices[m];
                if (voices4) voices4->setState(cSndVoiceState_Stop);
            }
        } else if (command == 3) {
            for (s32 n = 0; mVoiceNum > n; n++) {
                nn::snd::Voice* voices5 = mVoices[n];
                if (voices5) voices5->setState(cSndVoiceState_Pause);
            }
        }
    }
}

void nw::snd::internal::driver::MultiVoice::construct()
{
    mCallback = 0;
    mIsActive = false;
    mIsStarting = false;
    mIsStarted = false;
    mIsPaused = false;
    mSyncFlags = 0;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mVoices[0] = NULL;
    mVoices[1] = NULL;
}

nw::snd::internal::driver::MultiVoice* nw::snd::internal::driver::MultiVoice::destruct()
{
    for (s32 i = 0; i < 2; i++) {
        nn::snd::Voice* voices = mVoices[i];
        if (voices) nn::snd::freeVoice(voices);
    }
    return this;
}

void nw::snd::internal::driver::Channel::update(bool isPeriodic)
{
    f32 centPitch;
    s32 silenceVolumeTo;
    s32 isPeriodicUpdate = isPeriodic;
    nw::snd::internal::driver::MultiVoice* isActive = (nw::snd::internal::driver::MultiVoice*)mIsActive;
    if (isActive) {
        if (mIsPaused) isPeriodicUpdate = 0;
        u16 silenceCounter = mSilenceCounter;
        if (silenceCounter < mSilenceFrames) mSilenceCounter = silenceCounter + 1;
        u16 silenceCounter2 = mSilenceCounter;
        s32 silenceFrames = mSilenceFrames;
        if (silenceCounter2 >= (u32)silenceFrames) {
            silenceVolumeTo = mSilenceVolumeTo;
        } else {
            u8 silenceVolumeFrom = mSilenceVolumeFrom;
            s32 v2 = (mSilenceVolumeTo - silenceVolumeFrom) * silenceCounter2;
            s32 v3 = v2 / silenceFrames;
            silenceFrames = v2 % silenceFrames;
            silenceVolumeTo = (u8)(v3 + silenceVolumeFrom);
        }
        s32 status = mEnvelope.mStatus;
        f32 volume = (f32)(u32)silenceVolumeTo * 0.003921569f * (mInitVolume * mUserVolume);
        if (status == 4) {
            silenceFrames = (s32)(s32)0xC2B4CCCD;
            status = bits(mEnvelope.getValue());
            if ((u32)status > (u32)silenceFrames) {
                isActive = mVoice;
                if (!isActive) return;
                isActive->stop();
                mVoice->free();
                mVoice = NULL;
                mIsPaused = false;
                mIsActive = false;
                s32 callback = mCallback;
                if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)this, 0, mCallbackArg);
                isActive = (nw::snd::internal::driver::MultiVoice*)mIsAllocated;
                if (!isActive) return;
                mIsAllocated = false;
                nw::snd::internal::driver::ChannelManager::getInstance()->free(this);
                return;
            }
        }
        f32 sweepPitch = mSweepPitch;
        f32 sweep = 0.0f;
        f32 x3 = sweep;
        if (sweepPitch != x3) {
            status = mSweepLength;
            silenceFrames = mSweepCounter;
            if (silenceFrames >= status) goto L58;
        } else if (sweepPitch >= x3) {
            goto L58;
        }
        sweep = (f32)(status - silenceFrames) * sweepPitch / (f32)status;
    L58:;
        f32 semitones = sweep + (f32)(mKey - mOriginalKey) + mUserPitch;
        if (mLfoTarget == cLfoTarget_Pitch) semitones = mLfo.getValue() + semitones;
        if (mCent == semitones) {
            centPitch = mCentPitch;
        } else {
            centPitch = nw::snd::internal::Util::calcPitchRatio(toInt(semitones * 256.0f));
            mCent = semitones;
            mCentPitch = centPitch;
        }
        f32 pitch = mTune * mUserPitchRatio * centPitch;
        f32 pan = mInitPan + mUserPan;
        if (mLfoTarget == cLfoTarget_Pan) pan = mLfo.getValue() + pan;
        f32 surroundPan = mInitSurroundPan + mUserSurroundPan;
        if (isPeriodicUpdate != 0) {
            if (mIsAutoSweep) {
                s32 nextSweepCounter = mSweepCounter + 5;
                mSweepCounter = nextSweepCounter;
                s32 sweepLength = mSweepLength;
                if (nextSweepCounter > sweepLength) nextSweepCounter = sweepLength;
                mSweepCounter = nextSweepCounter;
            }
            mLfo.update(5);
            mEnvelope.update(5);
        }
        f32 lowPassFreq = mUserLowPassFreq + 1.0f;
        f32 outputVolume = nw::snd::internal::Util::calcVolumeRatio(mEnvelope.getValue()) * volume;
        if (mLfoTarget == cLfoTarget_Volume) outputVolume = nw::snd::internal::Util::calcVolumeRatio(mLfo.getValue() * 6.0f) * outputVolume;
        isActive = mVoice;
        if (isActive) {
            isActive->setVolume(outputVolume);
            mVoice->setPitch(pitch);
            mVoice->setPan(pan);
            mVoice->setSurroundPan(surroundPan);
            mVoice->setLowPassFreq(lowPassFreq);
            mVoice->setBiquadFilter(mBiquadFilterType, mBiquadFilterValue);
            mVoice->setMainSend(mUserMainSend);
            for (s32 i = 0; i < 2; i++) {
                isActive = mVoice;
                isActive->setFxSend((u8)i, mUserFxSends[i]);
            }
        }
    }
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::Channel::construct()
{
    constructArray(this, (void*)&::construct<nn::snd::WaveBuffer>, 0x18, 4);
    mDisposer.mDisposeLink.mNext = NULL;
    field<s32>(this, 0x80) = (s32)data_003D907C;
    mDisposer.mDisposeLink.mPrev = NULL;
    mDisposer.mChannel = this;
    mEnvelope.construct();
    mLfo.mParam.initialize();
    mLfo.mDelayCounter = 0;
    mLfo.mCounter = 0.0f;
    mIsPaused = false;
    mIsActive = false;
    mIsAllocated = false;
    mSilenceVolumeFrom = 0;
    mSilenceVolumeTo = 0;
    mSilenceFrames = 0;
    mSilenceCounter = 0;
    mVoice = NULL;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&mDisposer);
    return this;
}

void sead::AudioSystemCtr::initialize()
{
    nw::snd::SoundSystemParam soundSystemParam;
    initializeNnSnd();
    soundSystemParam.mSoundThreadCore = 0;
    soundSystemParam.mSoundThreadPriority = 4;
    soundSystemParam.mSoundThreadStackSize = 0x4000;
    soundSystemParam.mSoundThreadCommandSize = 0x20000;
    soundSystemParam.mTaskThreadPriority = 3;
    soundSystemParam.mTaskThreadStackSize = 0x4000;
    soundSystemParam.mTaskThreadCommandSize = 0x2000;
    soundSystemParam.mCreatesSoundThread = true;
    soundSystemParam.mIsProfiling = false;
    soundSystemParam.mProfileNum = -1;
    soundSystemParam.mSoundThreadPriority = mSoundThreadPriority;
    soundSystemParam.mSoundThreadStackSize = mSoundThreadStackSize;
    soundSystemParam.mTaskThreadPriority = mTaskThreadPriority;
    soundSystemParam.mTaskThreadStackSize = mTaskThreadStackSize;
    soundSystemParam.mSoundThreadCore = mSoundThreadCore;
    s32 memorySize = nw::snd::getSoundSystemMemorySize(&soundSystemParam);
    void* memory = allocFromHeap(memorySize, mHeap, 32);
    mWorkBuffer = memory;
    nw::snd::initializeSoundSystem(&soundSystemParam, (s32)memory);
}

void sead::AudioSystemCtr::finalize()
{
    nw::snd::finalizeSoundSystem();
    finalizeNnSnd();
    deleteArray(mWorkBuffer);
    mWorkBuffer = NULL;
}

sead::AudioSystemCtr::AudioSystemCtr()
{
    mSoundThreadStackSize = 0x4000;
    mTaskThreadPriority = 3;
    mSoundThreadPriority = 4;
    mTaskThreadStackSize = 0x4000;
    mHeap = NULL;
    mWorkBuffer = NULL;
    mSoundThreadCore = 0;
    unk20.mStartEnd.mNext = &unk20.mStartEnd;
    unk20.mCount = 0;
    unk20.mStartEnd.mPrev = &unk20.mStartEnd;
    unk2C = -1;
    unk2C = 4;
}

sead::AudioSystemCtr::~AudioSystemCtr()
{

}

void nw::snd::internal::DriverCommandManager::initialize(s32 memory, u32 size)
{
    mCommandListBegin = 0;
    mCommandListEnd = 0;
    mCommandTag = 0;
    mWriteIndex = 0;
    mReadIndex = 0;
    mIsMemoryFull = false;
    mCommandMemoryWordCount = size >> 2;
    mCommandMemory = (u32*)memory;
    ((nn::os::BlockingQueue*)this)->initialize_00392708(&mSendMessages[0], 32);
    mReplyQueue.initialize_00392708(&mReplyMessages[0], 32);
}

void nn::os::BlockingQueue::initialize_00392708(s32* buffer, s32 capacity)
{
    s32 v4;
    s32 v6;
    s32 v8;
    s32 v10;
    s32 v12;
    s32 v14;
    s32 v2;
    mBuffer = buffer;
    mCapacity = capacity;
    mFirst = 0;
    mUsedNum = 0;
    do {
        s32 v = ldrex((s32)&mWaitingDequeueNum);
        v2 = strex(0, (s32)&mWaitingDequeueNum);
    } while (v2 != 0);
    do {
        s32 v3 = ldrex((s32)&mWaitingEnqueueNum);
        v4 = strex(0, (s32)&mWaitingEnqueueNum);
    } while (v4 != 0);
    do {
        s32 v5 = ldrex((s32)&mNotEmptySemaphore);
        v6 = strex(0, (s32)&mNotEmptySemaphore);
    } while (v6 != 0);
    do {
        s32 v7 = ldrexh((s32)&mNotEmptySemaphore.mWaitingNum);
        v8 = strexh((s16)0, (s32)&mNotEmptySemaphore.mWaitingNum);
    } while (v8 != 0);
    mNotEmptySemaphore.mMaxCount = 0x7FFF;
    do {
        s32 v9 = ldrex((s32)&mNotFullSemaphore);
        v10 = strex(0, (s32)&mNotFullSemaphore);
    } while (v10 != 0);
    do {
        s32 v11 = ldrexh((s32)&mNotFullSemaphore.mWaitingNum);
        v12 = strexh((s16)0, (s32)&mNotFullSemaphore.mWaitingNum);
    } while (v12 != 0);
    mNotFullSemaphore.mMaxCount = 0x7FFF;
    do {
        s32 v13 = ldrex((s32)&mLock);
        v14 = strex(1, (s32)&mLock);
    } while (v14 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
}
