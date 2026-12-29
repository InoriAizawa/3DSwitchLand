#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/RomFileStreamPart.hpp"
#include "Library/Nw/StreamDataLoadTask.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Resource/RomFileDevice.hpp"
#include "Types.hpp"

extern u16 data_003F152E;

// Opens the stream and has its header loaded in the background.
bool nw::snd::internal::driver::StreamSoundPlayer::prepare(s32 startOffsetType, s32 startOffset, void* streamBuffer, s32 streamBufferSize, nw::snd::SoundArchive* soundArchive, s32 fileId)
{
    if (mIsSetup) {
        nw::snd::internal::RomFileStream* romFileStream = soundArchive->openFileStream(fileId, streamBuffer, streamBufferSize);
        if (romFileStream) {
            mStream = (S_C_003D8F88_1C*)romFileStream;
            mStartOffsetType = startOffsetType;
            mStartOffset = startOffset;
            mIsLoadFailed = false;
            mIsLoadDelayed = false;
            mIsActive = true;
            u16 requestIndex = data_003F152E;
            mRequestIndex = requestIndex;
            data_003F152E = requestIndex + 1;
            mHeaderLoadTask.mPlayer = this;
            mHeaderLoadTask.mStream = (S_C_003D8F88_1C*)romFileStream;
            mHeaderLoadTask.mStartOffsetType = mStartOffsetType;
            mHeaderLoadTask.mStartOffset = startOffset;
            mHeaderLoadTask.mRequestIndex = mRequestIndex;
            mHeaderLoadTask.mId = (s32)this;
            nw::snd::internal::TaskManager::getInstance()->appendTask(&mHeaderLoadTask, 1);
            return true;
        }
    }
    return false;
}
