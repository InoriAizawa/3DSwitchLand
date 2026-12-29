#pragma once

#include "Library/Nn/DspSavedStatus.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/SndWaveBufferStatus.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AdpcmContext; } }
namespace nn { namespace snd { class DspConfig; } }
namespace nn { namespace snd { class DspDebugInfo; } }
namespace nn { namespace snd { class DspInterface; } }
namespace nn { namespace snd { class DspMasterParam; } }
namespace nn { namespace snd { class DspStatus; } }
namespace nn { namespace snd { class DspVoiceConfig; } }
namespace nn { namespace snd { class DspVoiceStatus; } }
namespace nn { namespace snd { class FxDelayConfig; } }
namespace nn { namespace snd { class FxReverbConfig; } }
namespace nn { namespace snd { class MixParam; } }
namespace nn { namespace snd { class OutputCapture; } }
namespace nn { namespace snd { class WaveBuffer; } }

// The memory shared with the DSP; there are two sets of it that take turns.
// 0x134c bytes, as far as is known
class nn::snd::DspInterface
{
public:
    ~DspInterface(); // 001F98B0
    s32 initialize(bool isWakeUp); // 001F8310
    bool setRearRatio(s32 ratio); // 001F8488
    void sendParameter(); // 001F84D8
    bool setVoiceMix(s32 voice, nn::snd::MixParam* mix); // 001F85EC
    bool setVoiceInterpolation(s32 voice, u8 type, u8 polyphaseFilter); // 001F866C
    void updateStatus(); // 001F86D4
    bool setVoiceRate(s32 voice, f32 rate); // 001F87DC
    bool setDelay(s32 bus, nn::snd::FxDelayConfig* config); // 001F883C
    bool stopVoice(s32 voice); // 001F8918
    bool setReverb(s32 bus, nn::snd::FxReverbConfig* config); // 001F8978
    bool setMasterParam(u32 flags, nn::snd::DspMasterParam* param); // 001F8ABC
    bool setOutputMode(u16 mode); // 001F8B88
    void setUpSharedMemory(bool isWakeUp, s32 a2, nn::os::CriticalSection* a3); // 001F8BD0
    void startVoice(s32 voice); // 001F8E40
    s32 getDroppedFrameNum(); // 001F8EEC
    void setOutputBufferNum(u16 num); // 001F8F9C
    bool clearVoiceQueue(s32 voice); // 001F9010
    bool queueVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer, s32 slot); // 001F9060
    bool setVoiceFilterFlags(s32 voice, u16 flags); // 001F91C4
    bool updateVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer); // 001F921C
    bool setSpeakerPosition(u16 position); // 001F9398
    void finalize(bool isSleep); // 001F9444
    bool waitForSync(s32 unused, s32 timeoutLow, s32 timeoutHigh); // 001F95EC
    void waitForSync(); // 0023B040
    bool setVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer, s32 sampleNum, u16 format, u16 bufferId); // 001F972C
    bool setClippingMode(u16 mode); // 0023ADE4
    bool setSurroundDepth(s32 depth); // 0023AE2C
    bool setAuxFrontBypass(s32 bus, bool isBypassed); // 0023AE80
    void setAuxReturnVolume(s32 bus, f32 volume); // 0023AEEC
    void setMasterVolume(f32 volume); // 0023AF54
    bool setAuxEnabled(s32 bus, bool isEnabled); // 0023AD78
    bool resetVoice(s32 voice); // 001F93F4
    bool setHeadphoneConnected(bool isConnected); // 001F8FC8
    bool setVoiceAdpcmCoefs(s32 voice, s16* coefs, nn::snd::DspInterface* unused); // 001F8F28
    bool setVoiceSyncCount(s32 voice, s16 count); // 001F8E94
    bool setVoiceLowPass(s32 voice, s16 b0, s16 a1); // 001F92C0
    bool setVoiceBiquad(s32 voice, s16 b0, s16 b1, s16 b2, s16 a1, s16 a2); // 001F9320

    s32 mInterruptEvent; // 0
    s32 mSemaphoreEvent; // 4
    nn::os::CriticalSection mLock; // 8
    nn::snd::OutputCapture* mOutputCapture; // 14
    nn::snd::DspSavedStatus mSavedStatus; // 18
    u16* mFrameCounters[2]; // 1098
    nn::snd::DspConfig* mConfigs[2]; // 10A0
    nn::snd::DspStatus* mStatuses[2]; // 10A8
    nn::snd::DspVoiceConfig* mVoiceConfigs[2][24]; // 10B0
    nn::snd::DspVoiceStatus* mVoiceStatuses[2][24]; // 1170
    s16* mAdpcmCoefs[2][24]; // 1230
    s32* mMixBuffers[4]; // 12F0
    s32 mFinalSamples[2]; // 1300
    s32 mCompressorTables[2]; // 1308
    nn::snd::DspDebugInfo* mDebugInfos[2]; // 1310
    bool mIsInitialized; // 1318
    u8 unk1319[0x1];
    u16 mFrameId; // 131A
    u16 mReadSide; // 131C
    u16 mWriteSide; // 131E
    u8 unk1320[0x28];
    bool mCallsAuxCallbacks; // 1348
    u8 unk1349[0x3];
};

// 0x18 bytes, as far as is known
class nn::snd::WaveBuffer
{
public:
    WaveBuffer(); // 001F6074

    s32 mData; // 0
    s32 mSampleNum; // 4
    nn::snd::AdpcmContext* mAdpcmContext; // 8
    s32 mUserParam; // C
    bool mIsLoop; // 10
    SndWaveBufferStatus mStatus; // 11
    u16 mId; // 12
    nn::snd::WaveBuffer* mNext; // 14
};

namespace nn { namespace snd { void wakeUp(); } } // 001F98F0
