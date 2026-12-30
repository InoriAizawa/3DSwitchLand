#include "Layout/WindowSave.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvSaveCompleted.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WindowSaveNrvAppear.hpp"
#include "Library/Nerve/WindowSaveNrvEnd.hpp"
#include "Library/Nerve/WindowSaveNrvWait.hpp"
#include "Library/Nw/MaterialTextureCoordinator.hpp"
#include "Library/Resource/ResourceFind.hpp"
#include "Library/Resource/ResourceSystem.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Library/Sound/SoundHeapLevelUtil.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "Library/System/SystemKit.hpp"
#include "MapObj/RestartObj.hpp"
#include "Player/PlayerCharacter.hpp"
#include "Player/PlayerCharacterGet.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateTitleNrvDestroy.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "Sound/PlayerVoiceMario.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern u8 data_003A8F38[];
extern u8 data_003A8F44[];

void WindowSave::kill()
{
    al::LayoutActor::kill();
    al::SimpleLayoutAppearWaitEnd* guideAButton = mGuideAButton;
    guideAButton->kill();
}

void WindowSave::appear()
{
    al::LayoutActor::appear();
    al::SimpleLayoutAppearWaitEnd* guideAButton = mGuideAButton;
    guideAButton->appear();
    al::setNerve((al::LiveActor*)this, &sWindowSaveNrvAppear);
}

WindowSave::WindowSave(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\132\201\133\203\165\203\105\203\102\203\223\203\150\203\105" /* セーブウィンドウ */)
{
    mGuideAButton = NULL;
    al::initLayoutActor(this, info, "WindowSave", NULL);
    mGuideAButton = new al::SimpleLayoutAppearWaitEnd("A\203\173\203\136\203\223\203\113\203\103\203\150" /* Aボタンガイド */, "GuideAButton", info, NULL);
    initNerve(&sWindowSaveNrvAppear, 0);
}

void ProductSequence::loadPlayerCharacter()
{
    s32 isChanged = rp::isPlayerCharacterChanged();
    if (isChanged == 0) {
        rp::removePlayerResource();
    } else {
        rp::removePlayerResourceAndSound();
    }
    al::createCategoryResourceAll((const char*)data_003EF534);
    al::createCategoryShader((const char*)data_003EF534);
    if (isChanged == 0) {
        rp::createPlayerResource(rp::isPlayerLuigi());
        return;
    }
    rp::switchPlayerCharacter();
}

void rp::switchPlayerCharacter()
{
    PlayerCharacter* playerCharacter = getPlayerCharacter();
    s32 isLuigi = !playerCharacter->mIsLuigi ? 1 : 0;
    sead::SafeString* safeString = isLuigi != 0 ? (sead::SafeString*)data_003A8F38 : (sead::SafeString*)data_003A8F44;
    playerCharacter->mIsLuigi = isLuigi;
    al::clearFileLoaderEntries();
    al::createPlayerResourceCategory(*safeString);
    al::createPlayerShaderVariation(*safeString);
    rp::setPlayerSound(isLuigi);
}

bool rp::isPlayerCharacterChanged()
{
    PlayerCharacter* playerCharacter = getPlayerCharacter();
    bool isLuigi = playerCharacter->mIsLuigi;
    return rp::isPlayerLuigi() ^ isLuigi;
}

void rp::createPlayerResource(bool isLuigi)
{
    getPlayerCharacter()->mIsLuigi = isLuigi;
    sead::SafeString* safeString = isLuigi ? (sead::SafeString*)data_003A8F38 : (sead::SafeString*)data_003A8F44;
    al::clearFileLoaderEntries();
    al::createPlayerResourceCategory(*safeString);
    al::createPlayerShaderVariation(*safeString);
}

void rp::removePlayerResource()
{
    PlayerCharacter* playerCharacter = getPlayerCharacter();
    al::removePlayerResourceCategory(*(playerCharacter->mIsLuigi ? (sead::SafeString*)data_003A8F38 : (sead::SafeString*)data_003A8F44));
}

void al::removePlayerResourceCategory(const sead::SafeString& category)
{
    al::removeResourceCategory((const char*)&category);
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mMemorySystem->freePlayerHeap();
}

void rp::setPlayerSound(bool isLuigi)
{
    SoundSystem* soundSystem = getSoundSystem();
    al::SoundResourceLoader* resourceLoader = soundSystem->mResourceLoader;
    if (!isLuigi) {
        soundSystem->mAudioPlayer->mLoadSoundFunc = (void*)&rp::loadSoundMario;
        soundSystem->mSoundDirector->mPlayerSoundReplacer = &sPlayerSoundReplacer;
        field<s32>(soundSystem->mResourceLoader, 0x18) = (s32)&sPlayerSoundReplacer;
        resourceLoader->loadItem(0x3000000, -1);
        return;
    }
    soundSystem->mAudioPlayer->mLoadSoundFunc = (void*)&rp::loadSoundLuigi;
    soundSystem->mSoundDirector->mPlayerSoundReplacer = (PlayerSoundReplacer*)&sLuigiSoundReplacer;
    field<s32>(soundSystem->mResourceLoader, 0x18) = (s32)&sLuigiSoundReplacer;
    resourceLoader->loadItem(0x3000001, -1);
}

void rp::removePlayerResourceAndSound()
{
    PlayerCharacter* playerCharacter = getPlayerCharacter();
    al::removePlayerResourceCategory(*(playerCharacter->mIsLuigi ? (sead::SafeString*)data_003A8F38 : (sead::SafeString*)data_003A8F44));
    al::popSoundHeapLevel("\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */);
    al::pushSoundHeapLevel("\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */);
}

void WindowSaveNrvEnd::execute(al::NerveKeeper* a1)
{
    WindowSave* host = (WindowSave*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startLayoutAnim(host, "End");
        host->mGuideAButton->end();
    }
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}

void WindowSaveNrvWait::execute(al::NerveKeeper* a1)
{
    WindowSave* host = (WindowSave*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
    if (!rp::isPadTriggerDecide(0)) return;
    al::setNerve((al::LiveActor*)host, &sWindowSaveNrvEnd);
}

void WindowSaveNrvAppear::execute(al::NerveKeeper* a1)
{
    WindowSave* host = (WindowSave*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sWindowSaveNrvWait);
}
