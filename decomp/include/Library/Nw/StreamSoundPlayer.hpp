#pragma once

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/InternalPoolImpl.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/StreamChannel.hpp"
#include "Library/Nw/StreamDataLoadTask.hpp"
#include "Library/Nw/StreamHeaderLoadTask.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/StreamSoundPlayerPrepare.hpp"
#include "Library/Nw/StreamSoundPlayer_40.hpp"
#include "Library/Nw/StreamStartOffsetState.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AdpcmContext; } }
namespace nn { namespace snd { class DspAdpcmParam; } }
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamBufferPool; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundPlayer; } } } }

// Plays a stream: loads its blocks one after another into the buffers of its channels and appends them to their voices.
// 0x1fac bytes, as far as is known
class nw::snd::internal::driver::StreamSoundPlayer : public nw::snd::internal::driver::BasicSoundPlayer, public nw::snd::internal::driver::StreamSoundPlayer_40
{
public:
    StreamSoundPlayer(); // 002C5E70
    virtual void initialize(); // 002C4434 v08
    virtual void finalize(); // 002C5D10 v0C
    virtual void start(); // 002C5964 v10
    virtual void stop(); // 002C57E0 v14
    virtual void pause(bool isPaused); // 00228E38 v18
    virtual void onUpdateFrame(); // v1C
    virtual void onUpdateAudioFrame(); // v20
    virtual void onShutdown(); // v24
    void updatePauseStatus(); // 00228E50
    bool calcStartOffset(s32* blockIndex, s32* offsetInBlock, s32* loopCount); // 002C4E58
    s32 setup(nw::snd::internal::driver::StreamBufferPool* bufferPool, s32 channelCount, u32 trackFlags); // 002C5848
    bool onHeaderLoaded(nw::snd::internal::StreamDataInfo* dataInfo, nw::snd::internal::driver::StreamTrackInfo* trackInfos, nn::snd::DspAdpcmParam* adpcmParams, nn::snd::AdpcmContext* loopContexts, s32 dataBlockOffset, s32 trackCount, s32 channelCount, s32 requestIndex); // 002C44D8
    bool setupBlocks(); // 002C48B8
    void setTrackPan(u32 trackFlags, f32 pan); // 002C4880
    void setTrackVolume(u32 trackFlags, f32 volume); // 002C4E20
    void setTrackSurroundPan(u32 trackFlags, f32 pan); // 002C5340
    void updateTrackVoices(nw::snd::internal::driver::StreamTrack* track); // 002C4F28
    bool onBlockLoaded(s32 bufferBlockIndex, s32 blockIndex, s32 sampleNum, bool isLoopStart, bool isLastBlock); // 002C4B98
    static void voiceCallback(nw::snd::internal::driver::MultiVoice* voice, s32 status, nw::snd::internal::driver::StreamChannel* channel); // 002C5148
    void requestLoadBlock(); // 002C55DC
    bool prepare(s32 startOffsetType, s32 startOffset, void* streamBuffer, s32 streamBufferSize, nw::snd::SoundArchive* soundArchive, s32 fileId); // 002C5C5C

    s32 unk44; // 44
    s32 unk48; // 48
    nw::snd::internal::StreamDataInfo mDataInfo; // 4C
    bool mIsSetup; // 84
    bool mIsPrepared; // 85
    bool mIsLoadFailed; // 86
    bool mIsLoadDelayed; // 87
    bool mIsVoicePaused; // 88
    bool mIsLoadWaiting; // 89
    u8 unk8A; // 8A
    u8 unk8B; // 8B
    u8 unk8C; // 8C
    bool mIsPlayingLastBlock; // 8D
    bool mIsLoadFinished; // 8E
    StreamStartOffsetState mStartOffsetState; // 8F
    s32 mLoopCount; // 90
    s32 mPrepareCount; // 94
    u8 unk98[0x4];
    s32 mBufferBlockSize; // 9C
    s32 mBufferBlockCount; // A0
    s32 mLoadAheadBlockCount; // A4
    s32 mLoadBufferBlockCount; // A8
    s32 mLoadBufferBlockIndex; // AC
    s32 mLoadBlockIndex; // B0
    s32 mPlayBufferBlockCount; // B4
    s32 mPlayBufferBlockIndex; // B8
    s32 mPlayBlockIndex; // BC
    s32 mLoopStartBlock; // C0
    s32 mLastBlock; // C4
    s32 mFilePosition; // C8
    s32 mLoadTaskCount; // CC
    u8 mStartOffsetType; // D0
    u8 unkD1[0x3];
    s32 mStartOffset; // D4
    s32 mStartOffsetInBlock; // D8
    nw::snd::internal::driver::StreamHeaderLoadTask mHeaderLoadTask; // DC
    nw::ut::internal::LinkListImpl mLoadTasks; // 108
    nw::snd::internal::PoolImpl mLoadTaskPool; // 114
    nw::snd::internal::driver::StreamDataLoadTask mLoadTaskBuffer[32]; // 118
    nw::snd::internal::driver::StreamBufferPool* mBufferPool; // E18
    S_C_003D8F88_1C* mStream; // E1C
    s32 mTrackCount; // E20
    s32 mChannelCount; // E24
    nw::snd::internal::driver::StreamChannel mChannels[8]; // E28
    nw::snd::internal::driver::StreamTrack mTracks[4]; // 1F28
    u16 mRequestIndex; // 1FA8
    u8 unk1FAA[0x2];
};
