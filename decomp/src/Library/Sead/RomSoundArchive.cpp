#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nw/RomSoundArchive.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Sead/RomSoundArchive.hpp"
#include "Library/Sead/RomSoundArchiveImpl.hpp"
#include "Types.hpp"

void nw::snd::RomSoundArchive::close()
{
    bool isOpened = mIsOpened;
    if (isOpened) {
        s32 fileHandle = mFile.mFile.mFile;
        if ((fileHandle & ~1) != 0) {
            nn::fs::closeFile((void*)(fileHandle & ~1));
            mFile.mFile.mFile = 0;
        }
        mArchiveReader.finalize();
        mIsOpened = false;
    }
    finalize();
}

sead::RomSoundArchiveImpl::~RomSoundArchiveImpl()
{
    if (isAvailable()) close();
    if (mInfoBlockBuffer) {
        deleteArray(mInfoBlockBuffer);
        mInfoBlockBuffer = NULL;
    }
    if (mStringBlockBuffer) {
        deleteArray(mStringBlockBuffer);
        mStringBlockBuffer = NULL;
    }
}

sead::RomSoundArchive::~RomSoundArchive()
{
    if (((nw::snd::SoundArchive*)&((nw::snd::RomSoundArchive&)*this))->isAvailable()) ((nw::snd::RomSoundArchive&)*this).close();
    void* infoBlockBuffer = mInfoBlockBuffer;
    if (infoBlockBuffer) {
        deleteArray(infoBlockBuffer);
        mInfoBlockBuffer = NULL;
    }
    void* stringBlockBuffer = mStringBlockBuffer;
    if (stringBlockBuffer) {
        deleteArray(stringBlockBuffer);
        mStringBlockBuffer = NULL;
    }
}
