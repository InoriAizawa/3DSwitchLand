#include "Library/Nw/SoundArchiveReadSound.hpp"

#include "Library/Nw/Sound3DActorSetup.hpp"
#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Library/Nw/SoundType.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Sound/SoundArchiveAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

const char* nw::snd::internal::SoundArchiveFileReader::getItemLabel(u32 itemId)
{
    if (mStringBlock) {
        s32 itemStringId = mInfoBlock->getItemStringId(itemId);
        if (itemStringId != -1) return nw::snd::internal::getSoundArchiveString(mStringBlock, itemStringId);
    }
    return NULL;
}

SoundType nw::snd::SoundArchive::getSoundType(u32 soundId)
{
    nw::snd::internal::SoundArchiveSoundEntry* soundInfo = mFileReader->mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return (SoundType)(s32)soundInfo;
    return soundInfo->getSoundType();
}

bool nw::snd::SoundArchive::readBankInfo(u32 bankId, s32* outFileId)
{
    s32 bankInfo = (s32)mFileReader->mInfoBlock->getBankInfo(bankId);
    if (bankInfo != 0) {
        *outFileId = field<s32>(bankInfo, 0x0);
        bankInfo = 1;
    }
    return bankInfo;
}
