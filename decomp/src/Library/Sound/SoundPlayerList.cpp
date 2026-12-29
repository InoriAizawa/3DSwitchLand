#include "Library/Sound/SoundPlayerListParts.hpp"

#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SoundPlayerCtrl.hpp"
#include "Library/Sound/SoundPlayerHandle.hpp"
#include "Library/Sound/SoundPlayerList.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::SoundPlayerList::addVolumeControlToSound(al::Se* se)
{
    al::SoundPlayerCtrl* playerCtrl;
    s32 playerId_ = se->getPlayerId();
    s32 i = 0;
    if (mPlayerCtrls.mPtrNum > 0) {
        for (;;) {
            playerCtrl = mPlayerCtrls.unsafeAt(i);
            if (playerCtrl->getPlayerId() == playerId_) break;
            i++;
            if (mPlayerCtrls.mPtrNum <= i) return;
        }
        se->addVolumeControl(playerCtrl->getVolumeControl());
    }
}

al::SoundPlayerList::SoundPlayerList(sead::AudioPlayer* audioPlayer, s32 maxControlNum)
{
    al::SoundPlayerCtrl* playerCtrl;
    mPlayerCtrls.mPtrNum = 0;
    mPlayerCtrls.mPtrNumMax = 0;
    mPlayerCtrls.ptrs() = NULL;
    s32 playerNum = audioPlayer->nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mPlayerCtrls, playerNum, NULL, 4);
    for (s32 i = 0; i < playerNum; i++) {
        sead::SoundPlayerHandle playerHandle;
        audioPlayer->getPlayerHandle(&playerHandle, i);
        playerCtrl = new al::SoundPlayerCtrl(audioPlayer, &playerHandle, maxControlNum);
        mPlayerCtrls.pushBack(playerCtrl);
    }
}
