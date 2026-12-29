#include "Library/Nerve/TitleSceneNrvFileSelect.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/TitleLogo.hpp"
#include "Layout/TitleMenu.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/ModelKeeperJointMtx.hpp"
#include "Library/Nerve/FileSelectMenuNrvBack.hpp"
#include "Library/Nerve/FileSelectMenuNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvEnd.hpp"
#include "Library/Nerve/TitleSceneNrvFileSelectBack.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sound/SeStopAll.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundPlayerHandle.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/TitleScene.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void rp::setCurrentFileIndex(s32 fileIndex)
{
    getGameDataHolder()->mFileIndex = fileIndex;
}

void al::stopAllSe()
{
    al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
    for (s32 i = 0; i < 0xC; i++) {
        seadAudioPlayer->stopPlayer(sSeVolumePlayerIds[i], 0);
    }
}

void al::SeadAudioPlayer::stopPlayer(s32 playerId, s32 fadeFrames)
{
    sead::AudioPlayer* audioPlayer = mAudioPlayer;
    sead::SoundPlayerHandle soundPlayerHandle;
    audioPlayer->getPlayerHandleById(&soundPlayerHandle, playerId);
    soundPlayerHandle.stopAllSound(fadeFrames);
}

sead::SoundPlayerHandle* sead::AudioPlayer::getPlayerHandleById(sead::SoundPlayerHandle* handle, s32 playerId)
{
    new (handle) sead::SoundPlayerHandle(((nw::snd::SoundArchivePlayer&)*this).getSoundPlayer(playerId), playerId);
    return handle;
}

bool FileSelectMenu::isFileDecided()
{
    s32 v2;
    if (mFileIndex != -1 && al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvEnd)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool FileSelectMenu::isBackTiming()
{
    s32 v3;
    if (al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvBack) && al::isFirstStep(this)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

bool FileSelectMenu::isBack()
{
    s32 v2;
    if (mFileIndex == -1 && al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvEnd)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

void TitleSceneNrvFileSelect::execute(al::NerveKeeper* a1)
{
    TitleScene* host = (TitleScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::stopAllSe();
        host->updateBgmVolume();
        FileSelectMenu* fileSelectMenu = host->mFileSelectMenu;
        fileSelectMenu->appear();
        TitleMenu* titleMenu = host->mTitleMenu;
        titleMenu->kill();
        TitleLogo* titleLogo = host->mTitleLogo;
        if (!titleLogo->mIsAlive) titleLogo->appear();
    }
    if (host->mFileSelectMenu->isBack()) {
        al::setNerve((al::LiveActor*)host, &sTitleSceneNrvFileSelectBack);
        return;
    }
    if (host->mFileSelectMenu->isBackTiming()) {
        host->stopTitleBgm(0x14);
        al::stopAllBgm(0x14);
    }
    if (!host->mFileSelectMenu->isFileDecided()) return;
    host->stopTitleBgm(2);
    stopBgm(0xA);
    al::stopAllBgm(0xA);
    rp::setCurrentFileIndex(host->mFileSelectMenu->mFileIndex);
    al::setNerve((al::LiveActor*)host, &sTitleSceneNrvEnd);
}
