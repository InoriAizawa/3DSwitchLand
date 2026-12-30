#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundFileTable.hpp"
#include "Types.hpp"

void* nw::snd::SoundArchivePlayer::getFileAddress(u32 fileId)
{
    nw::snd::SoundDataManager* soundDataManager = mSoundDataManager;
    if (!soundDataManager) return soundDataManager;
    return soundDataManager->getFileAddressOf(fileId);
}
