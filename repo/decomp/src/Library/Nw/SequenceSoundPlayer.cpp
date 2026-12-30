#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceSoundPlayer::setPlayerHeapDataManager(nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager)
{
    mPlayerHeapDataManager = playerHeapDataManager;
    mIsPrepared = true;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setUserProcCallback(void* callback, s32 callbackArg)
{
    mUserProcCallback = callback;
    mUserProcArg = callbackArg;
}
