#include "Library/Nw/WaveArchiveFileReaderWave.hpp"

#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32 nw::snd::internal::WaveArchiveFileReader::getWaveSize(s32 index)
{
    return mInfoBlockBody[index * 3 + 3];
}

bool nw::snd::internal::WaveArchiveFileReader::hasWaveAddressTable()
{
    void* file = mFile;
    s32 v = nw::snd::internal::getWaveArchiveFileBlockOffset(file);
    return field<s32>(file, v) != 0x54415743 ? 0 : 1;
}

s32 nw::snd::internal::WaveArchiveFileReader::getWaveOffset(s32 index)
{
    s32 v = nw::snd::internal::getWaveArchiveFileBlockOffset(mFile);
    return v + mInfoBlockBody[index * 3 + 2] + 8;
}

s32 nw::snd::SoundArchive::getFileNum()
{
    s32* fileTable = mFileReader->mInfoBlock->getFileTable();
    return *fileTable;
}
