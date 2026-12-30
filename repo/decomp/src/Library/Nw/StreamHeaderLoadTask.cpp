#include "Library/Nw/StreamHeaderLoadTask.hpp"

#include "Library/Cfl/CflManager.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/StreamDataLoadTask.hpp"
#include "Library/Nw/StreamFileTrackInfo.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/StreamSoundPlayerParts.hpp"
#include "Library/Nw/StreamSoundPlayerPrepare.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_0042F23C[];
extern u8 sStreamSeekBuffer[32];

bool nw::snd::internal::driver::StreamSoundFileLoader::loadFileHeader(void* buffer, u32 size)
{
    u8 headerBuffer[64 + 0x1F];
    nw::snd::internal::StreamFileHeader* header = (nw::snd::internal::StreamFileHeader*)(((s32)headerBuffer + 0x1F) & ~0x1F);
    S_C_003D8F88_1C* stream = mStream;
    vcall<void>(stream, 0x40, 0, 0);
    S_C_003D8F88_1C* stream2 = mStream;
    if (vcall<s32>(stream2, 0x24, (s32)header, 64) == 64) {
        nw::snd::internal::StreamSoundFileReader streamSoundFileReader;
        if (streamSoundFileReader.isValidFile(header)) {
            s32 infoBlockOffset_ = header->getInfoBlockOffset();
            s32 headerSize = infoBlockOffset_ + header->getInfoBlockSize();
            if ((u32)headerSize <= size) {
                S_C_003D8F88_1C* stream3 = mStream;
                vcall<void>(stream3, 0x40, 0, 0);
                S_C_003D8F88_1C* stream4 = mStream;
                if (vcall<s32>(stream4, 0x24, (s32)buffer, headerSize) == headerSize) {
                    mReader.initialize((nw::snd::internal::StreamFileHeader*)buffer);
                    return true;
                }
            }
        }
    }
    return false;
}

// Reads the last two samples before a block, which decoding ADPCM from the middle needs.
bool nw::snd::internal::driver::StreamSoundFileLoader::readSeekBlockData(u16* outYn1, u16* outYn2, s32 blockIndex, s32 channelCount)
{
    nw::snd::internal::StreamFileHeader* header = mReader.mHeader;
    if (header) {
        s32 seekBlockOffset = header->getSeekBlockOffset();
        S_C_003D8F88_1C* stream = mStream;
        vcall<void>(stream, 0x40, (channelCount << 2) * blockIndex + seekBlockOffset + 8, 0);
        S_C_003D8F88_1C* stream2 = mStream;
        if (vcall<s32>(stream2, 0x24, (s32)sStreamSeekBuffer, 32) == 32) {
            if (channelCount > 0) {
                s32 src = (s32)data_0042F23C;
                u16* yn1 = &outYn1[-1];
                u16* yn2 = &outYn2[-1];
                if ((channelCount & 1) != 0) {
                    yn1[1] = field<u16>(src, 0x4);
                    yn1 = &yn1[1];
                    yn2[1] = field<u16>(src, 0x6);
                    yn2 = &yn2[1];
                    src += 4;
                }
                s32 pairCount = channelCount >> 1;
                if (pairCount != 0) {
                    do {
                        s32 v6 = src;
                        yn1[1] = field<u16>(src, 0x4);
                        u16 v7 = field<u16>(src, 0x6);
                        pairCount--;
                        src += 8;
                        yn2[1] = v7;
                        yn1[2] = field<u16>(v6, 0x8);
                        yn1 = &yn1[2];
                        yn2[2] = field<u16>(v6, 0xA);
                        yn2 = &yn2[2];
                    } while (pairCount != 0);
                }
            }
            return true;
        }
    }
    return false;
}

void nw::snd::internal::StreamSoundFileReader::initialize(nw::snd::internal::StreamFileHeader* header)
{
    if ((s32)header->mSignature == 0x4D545343) {
        s32 isVersionSupported = (s32)header->mVersion == 0x2000000 ? 1 : 0;
        if (isVersionSupported != 0) {
            mHeader = header;
            mInfo = (nw::snd::internal::StreamFileInfo*)((u8*)header + header->getInfoBlockOffset() + 0x8);
        }
    }
}

nw::snd::internal::StreamSoundFileReader::StreamSoundFileReader()
{
    mHeader = NULL;
    mInfo = NULL;
}

bool nw::snd::internal::driver::StreamHeaderLoadTask::loadHeader()
{
    s32 yn2[4];
    s32 yn1[4];
    nw::snd::internal::driver::StreamSoundFileLoader streamSoundFileLoader;
    streamSoundFileLoader.mStream = mStream;
    new (&streamSoundFileLoader.mReader) nw::snd::internal::StreamSoundFileReader();
    if (streamSoundFileLoader.loadFileHeader((void*)sStreamLoadBuffer, 0x4000)) {
        nw::snd::internal::DriverCommandManager* instanceForTaskThread = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
        void* command = instanceForTaskThread->allocCommand(0x74);
        field<s32>(command, 0xC) = instanceForTaskThread->mWriteIndex;
        field<u8>(command, 0x4) = 0x2A;
        field<s32>(command, 0x10) = (s32)mPlayer;
        field<u16>(command, 0x1CC) = mRequestIndex;
        if (streamSoundFileLoader.readStreamDataInfo((nw::snd::internal::StreamDataInfo*)((u8*)command + 0x14))) {
            nw::snd::internal::StreamFileHeader* header = streamSoundFileLoader.mReader.mHeader;
            if (header) header = (nw::snd::internal::StreamFileHeader*)header->getDataBlockOffset();
            field<s32>(command, 0x1C0) = (s32)header;
            field<s32>(command, 0x1C4) = streamSoundFileLoader.getTrackCount();
            field<s32>(command, 0x1C8) = streamSoundFileLoader.getChannelCount();
            for (s32 i = 0; (u32)field<s32>(command, 0x1C4) > (u32)i; i++) {
                if (!streamSoundFileLoader.readTrackInfo((nw::snd::internal::driver::StreamTrackInfo*)((u8*)command + i * 5 + 0x4C), i)) return false;
            }
            if (nw::snd::internal::driver::getSampleFormat(field<u8>(command, 0x14)) == 3) {
                for (s32 j = 0; (u32)field<s32>(command, 0x1C8) > (u32)j; j++) {
                    if (!streamSoundFileLoader.readAdpcmInfo((u16*)((u8*)command + j * 38 + 0x60), (nn::snd::AdpcmContext*)((u8*)command + j * 6 + 0x190), j)) return false;
                }
                s32 startOffset = mStartOffset;
                if (startOffset != 0) {
                    u8 startOffsetType = mStartOffsetType;
                    s32 startSample = 0;
                    if (startOffsetType == 0) {
                        startSample = startOffset;
                    } else if (startOffsetType == 1) {
                        startSample = (u32)(s32)(((s64)((u64)(u32)0x10624DD3 * (u32)(startOffset * field<s32>(command, 0x18)))) >> 32) >> 6;
                    }
                    if (!streamSoundFileLoader.readSeekBlockData((u16*)yn1, (u16*)yn2, startSample / field<s32>(command, 0x2C), field<s32>(command, 0x1C8))) return false;
                    s32 channelCount_ = field<s32>(command, 0x1C8);
                    if (channelCount_ != 0) {
                        s32 yn1Src = (s32)yn1;
                        s32 yn2Src = (s32)yn2;
                        s32 yn1Dest = (s32)((u8*)command + 0x82);
                        s32 yn2Dest = (s32)((u8*)command + 0x84);
                        do {
                            u16 yn1Value = field<u16>(yn1Src, 0x0);
                            yn1Src += 2;
                            s32 v15 = yn2Dest;
                            field<u16>(yn1Dest, 0x0) = yn1Value;
                            u16 yn2Value = field<u16>(yn2Src, 0x0);
                            channelCount_--;
                            yn2Src += 2;
                            yn1Dest += 0x26;
                            yn2Dest += 0x26;
                            field<u16>(v15, 0x0) = yn2Value;
                        } while (channelCount_ != 0);
                    }
                }
            }
            instanceForTaskThread->pushCommand(command);
            instanceForTaskThread->flushCommand(true);
            return true;
        }
    }
    return false;
}

void nw::snd::internal::driver::StreamHeaderLoadTask::execute()
{
    if (!loadHeader()) mPlayer->mIsLoadFailed = true;
}

s32 nw::snd::internal::StreamFileHeader::getInfoBlockSize()
{
    return (mBlocks[0].mTypeId == 0x4000 ? &mBlocks[0] : mBlocks[1].mTypeId == 0x4000 ? &mBlocks[1] : mBlocks[2].mTypeId == 0x4000 ? &mBlocks[2] : NULL)->mSize;
}

s32 nw::snd::internal::StreamFileHeader::getDataBlockOffset()
{
    return (mBlocks[0].mTypeId == 0x4002 ? &mBlocks[0] : mBlocks[1].mTypeId == 0x4002 ? &mBlocks[1] : mBlocks[2].mTypeId == 0x4002 ? &mBlocks[2] : NULL)->mOffset;
}

s32 nw::snd::internal::StreamFileHeader::getInfoBlockOffset()
{
    return (mBlocks[0].mTypeId == 0x4000 ? &mBlocks[0] : mBlocks[1].mTypeId == 0x4000 ? &mBlocks[1] : mBlocks[2].mTypeId == 0x4000 ? &mBlocks[2] : NULL)->mOffset;
}

s32 nw::snd::internal::StreamFileHeader::getSeekBlockOffset()
{
    return (mBlocks[0].mTypeId == 0x4001 ? &mBlocks[0] : mBlocks[1].mTypeId == 0x4001 ? &mBlocks[1] : mBlocks[2].mTypeId == 0x4001 ? &mBlocks[2] : NULL)->mOffset;
}

void* nw::snd::internal::StreamFileChannelInfo::getAdpcmInfo()
{
    if (mAdpcmInfoTypeId != 0x300) return NULL;
    return (u8*)this + mAdpcmInfoOffset;
}

nw::snd::internal::StreamTrackTable* nw::snd::internal::StreamFileInfo::getTrackTable()
{
    if (mTrackTableTypeId - 0x100 == 1) return (nw::snd::internal::StreamTrackTable*)((u8*)this + mTrackTableOffset);
    return NULL;
}

nw::snd::internal::StreamDataInfo* nw::snd::internal::StreamFileInfo::getStreamInfo()
{
    if (mStreamInfoTypeId == 0x4100) return (nw::snd::internal::StreamDataInfo*)((u8*)this + mStreamInfoOffset);
    return NULL;
}

nw::snd::internal::StreamChannelTable* nw::snd::internal::StreamFileInfo::getChannelTable()
{
    if (mChannelTableTypeId - 0x100 == 1) return (nw::snd::internal::StreamChannelTable*)((u8*)this + mChannelTableOffset);
    return NULL;
}

nw::snd::internal::StreamFileTrackInfo* nw::snd::internal::StreamTrackTable::getTrackInfo(s32 index)
{
    s32 trackInfo;
    if ((u32)mTrackCount > (u32)index) {
        s32 reference = (s32)((u8*)this + index * 8);
        if (field<u16>(reference, 0x4) - 0x4100 == 1) {
            trackInfo = (s32)((u8*)this + field<s32>(reference, 0x8));
            return (nw::snd::internal::StreamFileTrackInfo*)trackInfo;
        }
    }
    trackInfo = 0;
    return (nw::snd::internal::StreamFileTrackInfo*)trackInfo;
}

nw::snd::internal::StreamFileChannelInfo* nw::snd::internal::StreamChannelTable::getChannelInfo(s32 index)
{
    s32 channelInfo;
    if ((u32)mChannelCount > (u32)index) {
        s32 reference = (s32)((u8*)this + index * 8);
        if (field<u16>(reference, 0x4) - 0x4100 == 2) {
            channelInfo = (s32)((u8*)this + field<s32>(reference, 0x8));
            return (nw::snd::internal::StreamFileChannelInfo*)channelInfo;
        }
    }
    channelInfo = 0;
    return (nw::snd::internal::StreamFileChannelInfo*)channelInfo;
}

s32 nw::snd::internal::driver::StreamSoundFileLoader::getTrackCount()
{
    if (!mReader.mHeader) return 0;
    nw::snd::internal::StreamTrackTable* trackTable = mReader.mInfo->getTrackTable();
    return trackTable->mTrackCount;
}

bool nw::snd::internal::driver::StreamSoundFileLoader::readStreamDataInfo(nw::snd::internal::StreamDataInfo* outInfo)
{
    if (!mReader.mHeader) return false;
    mReader.readStreamDataInfo(outInfo);
    return true;
}

s32 nw::snd::internal::driver::StreamSoundFileLoader::getChannelCount()
{
    if (!mReader.mHeader) return 0;
    nw::snd::internal::StreamChannelTable* channelTable = mReader.mInfo->getChannelTable();
    return channelTable->mChannelCount;
}

bool nw::snd::internal::driver::StreamSoundFileLoader::readTrackInfo(nw::snd::internal::driver::StreamTrackInfo* outInfo, s32 index)
{
    if (!mReader.mHeader) return false;
    mReader.readTrackInfo(outInfo, index);
    return true;
}

bool nw::snd::internal::driver::StreamSoundFileLoader::readAdpcmInfo(u16* outCoefficients, nn::snd::AdpcmContext* outLoopContext, s32 channel)
{
    if (!mReader.mHeader) return false;
    mReader.readAdpcmInfo(outCoefficients, outLoopContext, channel);
    return true;
}

bool nw::snd::internal::StreamSoundFileReader::isValidFile(nw::snd::internal::StreamFileHeader* header)
{
    return (s32)header->mSignature == 0x4D545343 && (s32)header->mVersion == 0x2000000 ? 1 : 0;
}

bool nw::snd::internal::StreamSoundFileReader::readStreamDataInfo(nw::snd::internal::StreamDataInfo* outInfo)
{
    nw::snd::internal::StreamDataInfo* streamInfo = mInfo->getStreamInfo();
    copy<5>(outInfo, streamInfo);
    copy<5>(&outInfo->mBlockSize, &streamInfo->mBlockSize);
    copy<4>((u8*)outInfo + 0x28, (u8*)streamInfo + 0x28);
    return true;
}

bool nw::snd::internal::StreamSoundFileReader::readTrackInfo(nw::snd::internal::driver::StreamTrackInfo* outInfo, s32 index)
{
    nw::snd::internal::StreamTrackTable* trackTable = mInfo->getTrackTable();
    if (trackTable->mTrackCount <= index) return false;
    nw::snd::internal::StreamFileTrackInfo* trackInfo = trackTable->getTrackInfo(index);
    outInfo->mVolume = trackInfo->mVolume;
    outInfo->mPan = trackInfo->mPan;
    s32 channelCount = (u8)field<s32>(trackInfo, trackInfo->mChannelIndexTableOffset);
    outInfo->mChannelCount = channelCount;
    if ((u32)channelCount > 2) channelCount = 2;
    s32 i = 0;
    if (channelCount != 0) {
        do {
            s32 v2 = (s32)((u8*)outInfo + i);
            s32 v3 = (s32)((u8*)trackInfo + trackInfo->mChannelIndexTableOffset + i);
            i++;
            field<u8>(v2, 0x3) = field<u8>(v3, 0x4);
        } while ((u32)i < (u32)channelCount);
    }
    return true;
}

bool nw::snd::internal::StreamSoundFileReader::readAdpcmInfo(u16* outCoefficients, nn::snd::AdpcmContext* outLoopContext, s32 channel)
{
    s32 adpcmInfo = (s32)mInfo->getChannelTable()->getChannelInfo(channel)->getAdpcmInfo();
    void* source = (void*)adpcmInfo;
    if (source) {
        memcpy(outCoefficients, source, 0x26);
        outLoopContext->copy(*(nn::snd::AdpcmContext*)((u8*)source + 0x26));
        adpcmInfo = 1;
    }
    return adpcmInfo;
}
