#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/InternalWaveFileReader.hpp"
#include "Library/Nw/SequenceNoteOnCallback.hpp"
#include "Library/Nw/WaveFileBlock.hpp"
#include "Types.hpp"

nw::snd::internal::WaveFileReader::WaveFileReader(nw::ut::BinaryFileHeader* waveFile)
{
    mInfo = NULL;
    if ((s32)waveFile->mSignature == 0x56415743) {
        s32 isVersionSupported = waveFile->mVersion + (s32)(s32)0xFE000000 <= 0x10000 ? 1 : 0;
        if (isVersionSupported != 0) {
            void* infoBlock = nw::snd::internal::getWaveInfoBlock(waveFile);
            void* dataBlock = nw::snd::internal::getWaveDataBlock(waveFile);
            if (infoBlock && dataBlock) {
                mData = (u8*)dataBlock + 0x8;
                mInfo = (nw::snd::internal::WaveFileInfo*)((u8*)infoBlock + 0x8);
            }
        }
    }
}
