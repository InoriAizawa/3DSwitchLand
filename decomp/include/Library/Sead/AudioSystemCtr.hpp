#pragma once

#include "Library/Nn/AuxEffects.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/DspDebugInfo.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/SndOutputMode.hpp"
#include "Library/Nn/SndSoundThreadTick.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_001F2E3C;
struct S_001F6108_27C;
struct S_001F6938_;
struct S_001F6938_48;
struct S_001F6DDC_3C;
struct S_001F7A28_38;
struct S_001F7A6C;
struct S_001F7BA0;
struct S_001F9A1C_40;
struct S_001FA990_2C;
struct S_002298B8_0;
struct S_002298B8_28;
struct S_0023B534_48;
struct S_00296608;
struct S_00296748;
struct S_002C8278_F8;
struct S_003927E0;
struct S_003F9420;
struct S_003F9428;
struct S_C_003D9A54_0;
namespace nn { class Handle; }
namespace nn { namespace applet { class SleepHandler; } }
namespace nn { namespace snd { class AuxBusData; } }
namespace nn { namespace snd { class DspInterface; } }
namespace nn { namespace snd { class DspMasterSettings; } }
namespace nn { namespace snd { class FxConfigs; } }
namespace nn { namespace snd { class FxDelayConfig; } }
namespace nn { namespace snd { class FxManager; } }
namespace nn { namespace snd { class FxReverbConfig; } }
namespace nn { namespace snd { class MasterSettings; } }
namespace nn { namespace snd { class OutputCapture; } }
namespace nn { namespace snd { class SoftwareDelay; } }
namespace nn { namespace snd { class SoftwareReverb; } }
namespace nn { namespace snd { class SoundThread; } }
namespace nn { namespace snd { class ThreadParameter; } }
namespace nn { namespace snd { class VoiceManager; } }
namespace nw { namespace snd { class SoundSystemParam; } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf1024; } } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf2048; } } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf512; } } }
namespace nw { namespace snd { namespace internal { class BiquadFilterHpf; } } }
namespace nw { namespace snd { namespace internal { class BiquadFilterLpf; } } }
namespace nw { namespace snd { namespace internal { class DriverCommandManager; } } }
namespace nw { namespace snd { namespace internal { class ThreadStack; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class HardwareManager; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class PlayerCallback; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThread; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThreadLoadRecord; } } } }
namespace sead { class AudioSystemCtr; }

// 0x4 bytes, as far as is known
struct S_001F6938_48
{
    u8 unk0[0x4];
};

// The 160 samples of a frame for each of an auxiliary bus's four channels.
// 0x10 bytes, as far as is known
class nn::snd::AuxBusData
{
public:
    s32* mFrontLeft; // 0
    s32* mFrontRight; // 4
    s32* mRearLeft; // 8
    s32* mRearRight; // C
};

// 0x780 bytes, as far as is known
struct S_001F6938_
{
    u8 unk0[0x780];
};

// The thread that is woken by the DSP for every sound frame of about 5 ms. The auxiliary buses' callbacks can have a thread of their own on the other core.
// 0x48 bytes, as far as is known
class nn::snd::SoundThread
{
public:
    s32 create(s32 userCallback, s32 userCallbackArg, s32 stack, s32 stackSize, s32 priority, s32 core); // 001F6DDC
    s32 start(nn::snd::ThreadParameter* parameter, s32 frameCallback, s32 frameCallbackArg, nn::snd::ThreadParameter* auxParameter, s32 userCallback, s32 userCallbackArg, s32 core); // 001F6F20
    void finalize(); // 001F6FE8
    static void threadFunction(nn::snd::SoundThread* thread); // 001F7104
    void run(); // 001F711C
    s32 createAuxThread(s32 stack, s32 stackSize, s32 priority); // 001F73DC
    nn::snd::SoundThread* destruct(); // 001F7510
    static void auxThreadFunction(); // 001F7F98
    static nn::snd::SoundThread* getInstance(); // 0023AFA4

    nn::os::Tick mTick; // 0
    bool mIsTickEnabled; // 8
    u8 unk9[0x3];
    bool mIsCreated; // C
    bool mIsRunning; // D
    bool mIsAuxCreated; // E
    bool mIsAuxRunning; // F
    nn::os::Thread mThread; // 10
    nn::os::Thread mAuxThread; // 18
    s32 mFrameCallback; // 20
    s32 mFrameCallbackArg; // 24
    s32 mUserCallback; // 28
    s32 mUserCallbackArg; // 2C
    u8 mCore; // 30
    u8 unk31; // 31
    u8 unk32[0x2];
    nn::os::CriticalSection mLock; // 34
    nn::os::LightEvent mAuxStartEvent; // 40
    nn::os::LightEvent mAuxDoneEvent; // 44
};

// 0x780 bytes, as far as is known
struct S_001F7A6C
{
    u8 unk0[0x780];
};

// 0x14 bytes, as far as is known
struct S_001F7BA0
{
    s32 unk0; // 0
    u8 unk4[0xc];
    u16 unk10; // 10
    u8 unk12[0x2];
};

// The game's thread writes commands into a ring of memory; the sound thread carries them out and sends them back.
// 0x18c bytes, as far as is known
class nw::snd::internal::DriverCommandManager
{
public:
    ~DriverCommandManager(); // 00392A00
    void initialize(s32 memory, u32 size); // 003926B4
    static nw::snd::internal::DriverCommandManager* getInstance(); // 0022B584
    static nw::snd::internal::DriverCommandManager* getInstanceForTaskThread(); // 0022B528
    void construct(); // 002C12BC
    void processCommand(); // 002C1168
    void recvCommandReply(); // 002C1250
    void waitCommandReply(u32 tag); // 0022AF7C
    u32 flushCommand(bool isForce); // 0022B0C4
    void* allocCommand(s32 wordNum); // 0022B1FC
    void pushCommand(void* command); // 0022B1D8
    void finalize(); // 002298B8
    u32* tryAllocMemory(u32 wordCount); // 002C11B4

    nn::os::BlockingQueue mSendQueue; // 0
    s32 mSendMessages[32]; // 34
    nn::os::BlockingQueue mReplyQueue; // B4
    s32 mReplyMessages[32]; // E8
    s32 mCommandListBegin; // 168
    s32 mCommandListEnd; // 16C
    s32 mCommandTag; // 170
    s32 mFinishedTag; // 174
    u32* mCommandMemory; // 178
    u32 mCommandMemoryWordCount; // 17C
    u32 mWriteIndex; // 180
    u32 mReadIndex; // 184
    bool mIsMemoryFull; // 188
    u8 unk189[0x3];
};

// 0x4 bytes, as far as is known
struct S_00296608
{
    S_003F9420* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00296748
{
    S_003F9420* unk0; // 0
};

// What the sound driver does in every sound frame of the DSP: players, commands, channels and voices. It can also measure how long that takes.
// 0x208 bytes, as far as is known
class nw::snd::internal::driver::SoundThread
{
public:
    void registerPlayerCallback(nw::snd::internal::driver::PlayerCallback* callback); // 00228FE0
    void unregisterPlayerCallback(nw::snd::internal::driver::PlayerCallback* callback); // 0023237C
    nw::snd::internal::driver::SoundThread* construct(); // 00229814
    static nw::snd::internal::driver::SoundThread* getInstance(); // 0024B564
    void initialize(); // 002C1C78
    static void frameCallback(nw::snd::internal::driver::SoundThread* thread, s32 a1, s32 a2, s32 a3); // 002C1CA4
    void recordProfile(nn::os::Tick* ticks); // 002C1F20
    void setProfileBuffer(s32 buffer, s32 num); // 002C20D8
    bool create(s32 stack, s32 stackSize, s32 priority, s32 auxStack, s32 auxStackSize, s32 auxPriority, s32 core, bool isProfiling); // 002C212C
    void clearProfileBuffer(); // 002C2268
    static void userCallback(nw::snd::internal::driver::SoundThread* thread); // 002C2298
    void destroy(); // 002C22B8
    void finalize(); // 002C22E4
    nw::snd::internal::driver::SoundThread* destruct(); // 002C2360

    s64 mTotalTicks; // 0
    s32 mProfiledFrameCount; // 8
    s32 mTotalDspCycles; // C
    f32 mMaxLoad; // 10
    f32 mTotalLoad; // 14
    s32 mLoadHistogram[101]; // 18
    s32 mLoadSampleCount; // 1AC
    s32 mInvalidLoadCount; // 1B0
    bool mIsLoadMeasured; // 1B4
    u8 unk1B5[0x3];
    s32 mProfileBuffer; // 1B8
    s32 mProfileCapacity; // 1BC
    s32 mProfileCount; // 1C0
    nn::os::CriticalSection mLock; // 1C4
    nw::ut::internal::LinkListImpl mSoundFrameCallbacks; // 1D0
    nw::ut::internal::LinkListImpl mPlayerCallbacks; // 1DC
    s32 mUserCallback; // 1E8
    s32 mUserCallbackArg; // 1EC
    s32 mCore; // 1F0
    bool mIsCreated; // 1F4
    u8 unk1F5[0x1];
    bool mIsProfiling; // 1F6
    bool mIsFinishing; // 1F7
    nw::snd::internal::driver::SoundThreadLoadRecord* mLoadRecords; // 1F8
    s32 mLoadRecordMark; // 1FC
    s32 mLoadRecordCapacity; // 200
    s32 mLoadRecordCount; // 204
};

// 0x3c bytes, as far as is known
struct S_C_003D9A54_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
    s32 unk38; // 38
};

// 0x24 bytes, as far as is known
class nw::snd::SoundSystemParam
{
public:
    s32 mSoundThreadPriority; // 0
    s32 mSoundThreadCore; // 4
    s32 mSoundThreadStackSize; // 8
    s32 mSoundThreadCommandSize; // C
    s32 mTaskThreadPriority; // 10
    s32 mTaskThreadStackSize; // 14
    s32 mTaskThreadCommandSize; // 18
    bool mCreatesSoundThread; // 1C
    bool mIsProfiling; // 1D
    u8 unk1E[0x2];
    s32 mProfileNum; // 20
};

// 0x4 bytes, as far as is known
struct S_002298B8_0
{
    S_003927E0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002298B8_28
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
class nn::applet::SleepHandler
{
public:
    nn::applet::SleepHandler* mPrev; // 0
    nn::applet::SleepHandler* mNext; // 4
    s32 mCallback; // 8
    s32 mCallbackArg; // C
    s32 mPriority; // 10
};

// 0x4 bytes, as far as is known
struct S_001F6108_27C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001F6DDC_3C
{
    u8 unk0[0x4];
};

// Records what comes out of the speakers into a ring buffer.
// 0x14 bytes, as far as is known
class nn::snd::OutputCapture
{
public:
    void append(void* samples, s32 sampleNum); // 001F6D9C

    s32 mBuffer; // 0
    s32 mCapacity; // 4
    u8 unk8[0x4];
    s32 mPosition; // C
    bool mIsCapturing; // 10
    u8 unk11[0x3];
};

// 0x4 bytes, as far as is known
struct S_001F9A1C_40
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_001FA990_2C
{
    u8 unk0[0x11];
    u8 unk11; // 11
    u8 unk12[0x2];
    S_001FA990_2C* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001F7A28_38
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0023B534_48
{
    u8 unk0[0x4];
};

// Which of the DSP's own effects are in use, and what they cost of its time.
// 0xc bytes, as far as is known
class nn::snd::FxManager
{
public:
    s32 getRequiredDspCycles(); // 001F6088
    void initialize(); // 001F787C
    static nn::snd::FxManager* getInstance(); // 0023B63C

    bool mIsDelayUsed[2]; // 0
    bool mIsReverbUsed[2]; // 2
    bool mIsDelayEnabled[2]; // 4
    bool mIsReverbEnabled[2]; // 6
    s8 mDelayChannelNum[2]; // 8
    s8 mReverbChannelNum[2]; // A
};

// 0x8 bytes, as far as is known
struct S_002C8278_F8
{
    u8 unk0[0x8];
};

// The 24 voices of the DSP and which of them are in use.
// 0x18a0 bytes, as far as is known
class nn::snd::VoiceManager
{
public:
    ~VoiceManager(); // 001F67B4
    void initialize(); // 001F638C
    void sendParameter(); // 001F6564
    void resendParameter(); // 001F6594
    void distributeCycles(s32 usedCycles); // 001F65C4
    void sendWaveBuffers(); // 001F6778
    void finalize(); // 001F67A8
    void updateStatus(s32 index, nn::snd::DspVoiceStatus* status); // 001FACA8
    void free(nn::snd::Voice* voice); // 0023B3C8
    void setDspDebugInfo(nn::snd::DspDebugInfo* info); // 0028F08C
    nn::snd::Voice* alloc(s32 priority, s32 callback, s32 callbackArg); // 001F6108
    void changePriority(nn::snd::Voice* voice, s32 priority); // 001F63D0
    s32 getDspCycles(); // 001F655C

    s32 mCycleLimit; // 0
    s32 mUsedMask; // 4
    nn::snd::Voice* mFirst; // 8
    nn::snd::Voice* mLast; // C
    nn::snd::DspDebugInfo mDspDebugInfo; // 10
    s32 mUsedCount; // 270
    nn::os::CriticalSection mLock; // 274
    nn::snd::Voice mVoiceObjects[24]; // 280
    nn::snd::VoiceImpl mVoiceImpls[24]; // CA0
    nn::snd::Voice* mVoices[24]; // 1840
};

// 0x4 bytes, as far as is known
struct S_001F2E3C
{
    s32 unk0; // 0
};

// What holds for the whole sound output: volume, output mode, the effects' callbacks.
// 0x4c bytes, as far as is known
class nn::snd::MasterSettings
{
public:
    ~MasterSettings(); // 001F6D98
    void initialize(); // 001F67B8
    s32 getRequiredDspCycles(); // 001F68BC
    void processAuxEffect(s32 bus, s32* samples); // 001F6938
    void setAuxReturnVolume(s32 bus, f32 volume); // 001F6AD8
    void registerAuxCallback(s32 bus, s32 callback, s32 arg); // 001F6AFC
    void finalize(); // 001F6B4C
    void getAuxCallback(s32 bus, s32* outCallback, s32* outArg); // 0023B168
    void clearAuxEffects(s32 bus); // 0023B534
    void setHeadphoneConnected(bool isConnected); // 0023B648
    void callAuxCallback(s32 bus, s32* samples); // 0023AD5C
    void setClippingMode(s32 mode); // 001F6A60
    void setMasterVolume(f32 volume); // 001F6A70
    void clearAuxCallback(s32 bus); // 001F6A90
    void setSurroundDepth(f32 depth); // 001F6AB0
    SndOutputMode getOutputMode(); // 001F6AD0
    void setSpeakerPosition(s32 position); // 001F6B14
    void updateDroppedFrameCount(); // 001F6B24
    bool setAuxDelay(s32 bus, nn::snd::SoftwareDelay* delay); // 001F6B80
    bool setAuxReverb(s32 bus, nn::snd::SoftwareReverb* reverb); // 001F6C8C

    bool mIsInitialized; // 0
    u8 unk1[0x1];
    u8 mClippingMode; // 2
    SndOutputMode mOutputMode; // 3
    f32 mMasterVolume; // 4
    f32 mAuxReturnVolumes[2]; // 8
    s32 mAuxCallbacks[2]; // 10
    s32 mAuxCallbackArgs[2]; // 18
    bool mIsAuxFrontBypass[2]; // 20
    bool mIsHeadphoneConnected; // 22
    u8 mSpeakerPosition; // 23
    f32 mSurroundDepth; // 24
    f32 mRearRatio; // 28
    s32 mDroppedFrameCount; // 2C
    nn::snd::AuxEffects mAuxEffects[2]; // 30
    nn::os::CriticalSection mLock; // 40
};

// The settings as the sound thread sends them to the DSP.
// 0x3c bytes, as far as is known
class nn::snd::DspMasterSettings
{
public:
    ~DspMasterSettings(); // 001F7EF4
    void initialize(); // 001F7A28
    void callAuxCallback(s32 bus, s32* samples); // 001F7A6C
    void reset(); // 001F7BA0
    void resendParameter(); // 001F7D78
    void setOutputMode(SndOutputMode mode); // 001F7E70
    void setHeadphoneConnected(bool isConnected); // 001F7EA4
    void finalize(); // 001F7ED4
    void setAuxCallback(s32 bus, s32 callback, s32 arg); // 0023B180
    void setAuxEnabled(s32 bus, bool isEnabled); // 0023B2A4
    void setClippingMode(s32 mode); // 001F7CD8
    void setMasterVolume(f32 volume); // 001F7D0C
    void setSurroundDepth(f32 depth); // 001F7D2C
    void setAuxReturnVolume(s32 bus, f32 volume); // 001F7E4C
    bool setSpeakerPosition(s32 position); // 001F7EB0

    bool mIsInitialized; // 0
    u8 mClippingMode; // 1
    SndOutputMode mOutputMode; // 2
    u8 unk3[0x1];
    f32 mMasterVolume; // 4
    f32 mAuxReturnVolumes[2]; // 8
    s32 mAuxCallbacks[2]; // 10
    s32 mAuxCallbackArgs[2]; // 18
    bool mIsAuxFrontBypass[2]; // 20
    u8 unk22[0x1];
    u8 mSpeakerPosition; // 23
    u16 mSurroundDepth; // 24
    u16 mRearRatio; // 26
    s32 unk28; // 28
    bool mIsAuxEnabled[2]; // 2C
    u16 mOutputBufferNum; // 2E
    nn::os::CriticalSection mLock; // 30
};

// 0xc bytes, as far as is known
class nn::snd::ThreadParameter
{
public:
    s32 mStack; // 0
    s32 mStackSize; // 4
    s32 mPriority; // 8
};

// Starts the DSP and the sound library.
// 0x4c bytes
class sead::AudioSystemCtr
{
public:
    AudioSystemCtr(); // 002DCAC0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual ~AudioSystemCtr(); // 002DCB28 v04
    virtual void initialize(); // 002DC9D4 v0C
    virtual void finalize(); // 002DCA90 v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 initializeNnSnd(); // 001F5F74 v34
    virtual void finalizeNnSnd(); // 001F3284 v38

    s32 mSoundThreadPriority; // 4
    s32 mTaskThreadPriority; // 8
    s32 mSoundThreadStackSize; // C
    s32 mTaskThreadStackSize; // 10
    sead::Heap* mHeap; // 14
    void* mWorkBuffer; // 18
    u8 mSoundThreadCore; // 1C
    u8 unk1D[0x3];
    sead::ListImpl unk20; // 20
    s32 unk2C; // 2C
    sead::CriticalSection mCriticalSection; // 30
};

// 0x14 bytes, as far as is known
class nn::snd::FxDelayConfig
{
public:
    u16 mDirtyFlags; // 0
    u16 mIsEnabled; // 2
    u8 unk4[0x2];
    u16 mChannelNum; // 6
    s32 mBufferAddress; // 8
    u16 mDelayFrames; // C
    u16 mFeedbackGain; // E
    u16 mLowPassCoefs[2]; // 10
};

// 0x34 bytes, as far as is known
class nn::snd::FxReverbConfig
{
public:
    u16 mDirtyFlags; // 0
    u16 mIsEnabled; // 2
    u8 unk4[0x2];
    u16 mChannelNum; // 6
    s32 mBufferAddresses[5]; // 8
    u16 mEarlyReflectionFrames; // 1C
    u16 mPreDelayFrames; // 1E
    u16 mCombFilterFrames[2]; // 20
    u16 mAllPassFilterFrames; // 24
    u16 mEarlyGain; // 26
    u16 mFusedGain; // 28
    u16 mColoration; // 2A
    u16 mCombFilterGains[2]; // 2C
    u16 mDampingCoefs[2]; // 30
};

// 0x90 bytes, as far as is known
class nn::snd::FxConfigs
{
public:
    nn::snd::FxDelayConfig mDelays[2]; // 0
    nn::snd::FxReverbConfig mReverbs[2]; // 28
};

// 0x8 bytes, as far as is known
class nw::snd::internal::ThreadStack
{
public:
    ~ThreadStack(); // 002BEC98
    void clear(); // 002BEC88

    s32 mAddress; // 0
    s32 mSize; // 4
};

namespace nn { namespace cfg { void finalize(); } } // 001F2AB0
namespace nn { namespace dsp { s32 initialize(); } } // 001F2BD0
namespace nn { namespace dsp { s32 flushDataCache(void* address, s32 size); } } // 001F2CA8
namespace nn { namespace dsp { s32 isRecvDataReady(s32 index, bool* isReady); } } // 001F2CE8
namespace nn { namespace dsp { s32 unloadComponent(); } } // 001F2D1C
namespace nn { namespace dsp { s32 loadDefaultComponent(); } } // 001F2D8C
namespace nn { namespace dsp { s32 setSemaphoreMask(s32 mask); } } // 001F2E10
namespace nn { namespace dsp { s32 getSemaphoreEvent(s32* event); } } // 001F2E3C
namespace nn { namespace dsp { bool unregisterSleepCallbacks(s32 sleep); } } // 001F2E68
namespace nn { namespace dsp { bool registerSleepCallbacks(s32 sleep, s32 wakeUp, s32 orderToWaitForFinalize); } } // 001F2EB8
namespace nn { namespace dsp { void enterSleep(); } } // 001F2F10
namespace nn { namespace dsp { s32 ipcSetSemaphore(s32* session, u16 mask); } } // 001F2F7C
namespace nn { namespace dsp { s32 ipcFlushDataCache(s32* session, s32 process, void* address, s32 size); } } // 001F2FB4
namespace nn { namespace dsp { s32 ipcIsRecvDataReady(s32* session, u16 index, bool* isReady); } } // 001F2FEC
namespace nn { namespace dsp { s32 ipcSetSemaphoreMask(s32* session, u16 mask); } } // 001F3034
namespace nn { namespace dsp { s32 ipcWriteProcessPipe(s32* session, s32 pipe, s32 data, s32 size); } } // 001F306C
namespace nn { namespace dsp { s32 ipcGetHeadphoneStatus(s32* session, bool* isConnected); } } // 001F30B0
namespace nn { namespace dsp { s32 ipcReadPipeIfPossible(s32* session, s32 pipe, s32 peer, s32 buffer, u16 size, u16* readSize); } } // 001F30E8
namespace nn { namespace dsp { s32 ipcInvalidateDataCache(s32* session, s32 process, void* address, s32 size); } } // 001F3158
namespace nn { namespace dsp { s32 ipcGetSemaphoreEvent(s32* session, s32* event); } } // 001F3190
namespace nn { namespace dsp { s32 ipcRegisterInterruptEvents(s32* session, s32 event, s32 interrupt, s32 pipe); } } // 001F31C4
namespace nn { namespace dsp { s32 ipcConvertProcessAddressFromDspDram(s32* session, s32 dspAddress, s32* address); } } // 001F31FC
namespace nn { namespace dsp { s32 ipcRecvData(s32* session, u16 index, u16* data); } } // 001F323C
namespace nn { namespace snd { void clearAuxEffects(s32 bus); } } // 001F6078
namespace nn { namespace snd { s32 getDspCycles(); } } // 001F60FC
namespace nn { namespace snd { void finalizeSoundThread(); } } // 001F6FD8
namespace nn { namespace snd { void enableSoundThreadTickCounter(bool isEnabled); } } // 001F74F0
namespace nn { namespace snd { void getAuxCallback(s32 bus, s32* outCallback, s32* outArg); } } // 001F7564
namespace nn { namespace snd { void setMasterVolume(f32 volume); } } // 001F7860
namespace nn { namespace snd { void clearAuxCallback(s32 bus); } } // 001F786C
namespace nn { namespace snd { void initializeFxConfigs(nn::snd::FxConfigs* configs); } } // 001F78C4
namespace nn { namespace snd { void sendFxConfigs(nn::snd::FxConfigs* configs); } } // 001F796C
namespace nn { namespace snd { nn::snd::FxConfigs* finalizeFxConfigs(); } } // 001F79C0
namespace nn { namespace snd { s32 startSoundThread(nn::snd::ThreadParameter* parameter, s32 frameCallback, nw::snd::internal::driver::SoundThread* frameCallbackArg, nn::snd::ThreadParameter* auxParameter, s32 userCallback, s32 userCallbackArg, s32 core); } } // 001F79E0
namespace nn { namespace snd { bool getHeadphoneStatus(); } } // 001F7EF8
bool isHeadphoneConnected(); // 001F7EFC
namespace nn { namespace snd { SndOutputMode getOutputMode(); } } // 001F7F0C
namespace nn { namespace snd { s32 finalize(); } } // 001F9D98
namespace nn { namespace snd { nn::snd::FxConfigs* getFxConfigs(); } } // 0023B528
namespace nn { namespace dsp { s32 getHeadphoneStatus(bool* isConnected); } } // 0023B658
namespace nn { namespace snd { s32 countOneBits(u32 bits); } } // 00295690
namespace nn { namespace applet { void unregisterSleepHandler(nn::applet::SleepHandler* handler); } } // 00296608
namespace nn { namespace applet { void registerSleepHandler(nn::applet::SleepHandler* handler); } } // 00296748
namespace nw { namespace snd { void initializeSoundSystem(nw::snd::SoundSystemParam* param, s32 work); } } // 002BA2F8
namespace nw { namespace snd { s32 getSoundSystemMemorySize(nw::snd::SoundSystemParam* param); } } // 002BA5F8
namespace nw { namespace snd { void finalizeSoundSystem(); } } // 002BA6E4
namespace nw { namespace snd { namespace internal { namespace driver { void initializeSequenceVariables(); } } } } // 002C6648

extern s32 data_003A2768;
extern nn::applet::SleepHandler* sFirstSleepHandler;
extern s32 sAddressArbiter;
extern bool sIsDspComponentLoaded;
extern bool sIsDspSleeping;
extern u16 sDspProgramMask;
extern u16 sDspDataMask;
extern void* sDspComponent;
extern nn::Handle sDspSession;
extern s32 sDspComponentData;
extern s32 sDspComponentSize;
extern bool sIsSoundSystemInitialized;
extern nw::snd::internal::ThreadStack sTaskThreadStack;
extern bool sIsSndInitialized;
extern bool sIsSndWaitingForFinalize;
extern bool sIsSndHeadphoneConnected;
extern nw::snd::internal::BiquadFilterLpf sBiquadFilterLpf;
extern nw::snd::internal::BiquadFilterHpf sBiquadFilterHpf;
extern nw::snd::internal::BiquadFilterBpf512 sBiquadFilterBpf512;
extern nw::snd::internal::BiquadFilterBpf1024 sBiquadFilterBpf1024;
extern nw::snd::internal::BiquadFilterBpf2048 sBiquadFilterBpf2048;
extern s32 sHardwareManagerGuard;
extern nn::os::CriticalSection sSleepHandlerLock;
extern S_003F9428* data_003F9428;
extern s32 sDspSleepCallbacks[8];
extern s32 sDspWakeUpCallbacks[8];
extern s32 sDspOrderToWaitForFinalizeCallbacks[8];
extern nn::applet::SleepHandler sDspSleepHandler;
extern nn::snd::MasterSettings sMasterSettings;
extern nn::snd::DspInterface sDspInterface;
extern nn::snd::VoiceManager sVoiceManager;
extern nn::snd::DspMasterSettings sDspMasterSettings;
extern nw::snd::internal::driver::HardwareManager sHardwareManager;
