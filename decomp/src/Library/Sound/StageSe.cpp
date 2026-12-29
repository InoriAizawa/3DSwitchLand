#include "Library/Sound/StageSe.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Camera/CameraSwitcherEnd.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundPlayerCtrl.hpp"
#include "Library/Sound/SoundPlayerList.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Sound/StageSeFxSend.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void al::StageSe::initStageSe(al::SoundPlayerList* playerList, const char* stageName)
{
    mPlayerList = playerList;
    al::SoundPlayerCtrl* soundPlayerCtrl = al::findSoundPlayerCtrl(playerList, 0x4000002);
    ((al::Se*)soundPlayerCtrl)->addVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl2 = al::findSoundPlayerCtrl(playerList, 0x4000000);
    ((al::Se*)soundPlayerCtrl2)->addVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl3 = al::findSoundPlayerCtrl(playerList, 0x4000004);
    ((al::Se*)soundPlayerCtrl3)->addVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl4 = al::findSoundPlayerCtrl(playerList, 0x4000003);
    ((al::Se*)soundPlayerCtrl4)->addVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl5 = al::findSoundPlayerCtrl(playerList, 0x4000005);
    ((al::Se*)soundPlayerCtrl5)->addVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl6 = al::findSoundPlayerCtrl(playerList, 0x400000D);
    ((al::Se*)soundPlayerCtrl6)->addVolumeControl(mVolumeControl);
    al::AudioEffect::init(stageName);
}

void al::StageSe::update()
{
    al::AudioEffect::update();
    if (mType == 0) {
        al::AudioEffectAreaChecker* areaChecker = mAreaChecker;
        if (!areaChecker->mCurrentArea) {
            al::setSeFxSend(mVolumeControl, 0, 0.0f);
            al::setStageBgmFromSide(false);
        } else {
            bool v7 = areaChecker->isChanged();
            if (v7) {
                s32 areaArg0 = mAreaChecker->getAreaArg0();
                al::setSeFxSend(mVolumeControl, 0, sStageSeFxSends[0].mAreaArg == areaArg0 ? sStageSeFxSends[0].mFxSend : (sStageSeFxSends[1].mAreaArg == areaArg0 ? sStageSeFxSends[1].mFxSend : (sStageSeFxSends[2].mAreaArg == areaArg0 ? sStageSeFxSends[2].mFxSend : (sStageSeFxSends[3].mAreaArg != areaArg0 ? 0.0f : sStageSeFxSends[3].mFxSend))));
                s32 areaArg1 = mAreaChecker->getAreaArg1();
                if (areaArg1 != 1) areaArg1 = 0;
                al::setStageBgmFromSide(areaArg1);
            }
        }
    } else {
        al::setSeFxSend(mVolumeControl, 0, sStageSeFxSends[0].mAreaArg == 0 ? sStageSeFxSends[0].mFxSend : (sStageSeFxSends[1].mAreaArg == 0 ? sStageSeFxSends[1].mFxSend : (sStageSeFxSends[2].mAreaArg == 0 ? sStageSeFxSends[2].mFxSend : (sStageSeFxSends[3].mAreaArg != 0 ? 0.0f : sStageSeFxSends[3].mFxSend))));
    }
    al::setSeFxSend(mVolumeControl, 1, 0.3f);
}

al::StageSe::StageSe()
{
    mVolumeControl = NULL;
    mPlayerList = NULL;
    mType = 0;
    void* p = operator new(0x64);
    void* p2 = p;
    if (p2) {
        new (p2) al::SoundVolumeControl(2);
        p = p2;
    }
    mVolumeControl = (al::SoundVolumeControl*)p;
}

al::StageSe::~StageSe()
{
    al::setSeFxSend(mVolumeControl, 0, 0.0f);
    al::setSeFxSend(mVolumeControl, 1, 0.0f);
    al::SoundPlayerCtrl* soundPlayerCtrl = al::findSoundPlayerCtrl(mPlayerList, 0x4000002);
    ((al::Se*)soundPlayerCtrl)->removeVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl2 = al::findSoundPlayerCtrl(mPlayerList, 0x4000000);
    ((al::Se*)soundPlayerCtrl2)->removeVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl3 = al::findSoundPlayerCtrl(mPlayerList, 0x4000004);
    ((al::Se*)soundPlayerCtrl3)->removeVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl4 = al::findSoundPlayerCtrl(mPlayerList, 0x4000003);
    ((al::Se*)soundPlayerCtrl4)->removeVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl5 = al::findSoundPlayerCtrl(mPlayerList, 0x4000005);
    ((al::Se*)soundPlayerCtrl5)->removeVolumeControl(mVolumeControl);
    al::SoundPlayerCtrl* soundPlayerCtrl6 = al::findSoundPlayerCtrl(mPlayerList, 0x400000D);
    ((al::Se*)soundPlayerCtrl6)->removeVolumeControl(mVolumeControl);
}

void al::Se::removeVolumeControl(al::SoundVolumeControl* control)
{
    s32 volumeControl = (s32)getVolumeControl();
    s32 v = field<s32>(volumeControl, 0x10);
    s32 i = 0;
    if (v <= 0) return;
    s32 v2 = field<s32>(volumeControl, 0x4);
    s32 v3 = field<s32>(volumeControl, 0x8);
    s32 v4 = field<s32>(volumeControl, 0xC);
    for (;;) {
        s32 v5 = v4 + i;
        if (v3 <= v5) v5 -= v3;
        if ((u32)field<s32>(v2, v5 * 8) == (u32)(s32)control) break;
        i++;
        if (v <= i) return;
    }
    if (i >= 0) {
        volumeControl += 4;
        if (v > 0 && v > i) {
            if (v - 1 > i) {
                do {
                    s32 v6 = field<s32>(volumeControl, 0x8);
                    s32 v7 = field<s32>(volumeControl, 0x4);
                    s32 v8 = i + 1;
                    s32 v9 = v6 + i;
                    if (v7 <= v9) v9 -= v7;
                    s32 v10 = v6 + v8;
                    if (v7 <= v10) v10 -= v7;
                    s32 v11 = field<s32>(volumeControl, 0x0);
                    i++;
                    copy<2>((void*)(v11 + (v9 << 3)), (void*)(v11 + (v10 << 3)));
                } while (field<s32>(volumeControl, 0xC) - 1 > i);
            }
            field<s32>(volumeControl, 0xC)--;
        }
    }
}

void al::setStageBgmFromSide(bool isFromSide)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    al::BgmDirector* bgmDirector = sceneAudio->mBgmDirector;
    al::BgmLineDirector* lineDirector = bgmDirector->mLineDirector;
    if (!isFromSide) {
        lineDirector->setStageLineFxSend(0.0f);
        bgmDirector->mLineDirector->setStageLineLpfFreq(0.0f);
        return;
    }
    lineDirector->setStageLineFxSend(0.435f);
    bgmDirector->mLineDirector->setStageLineLpfFreq(-0.361f);
}

bool al::AudioEffectAreaChecker::isChanged()
{
    return mPreviousArea != mCurrentArea ? 1 : 0;
}

s32 al::AudioEffectAreaChecker::getAreaArg1()
{
    al::AreaObj* currentArea = mCurrentArea;
    if (!currentArea) return -1;
    return al::getAreaObjArg1(currentArea);
}

s32 al::AudioEffectAreaChecker::getAreaArg0()
{
    al::AreaObj* currentArea = mCurrentArea;
    if (!currentArea) return -1;
    return al::getAreaObjArg0(currentArea);
}

void al::BgmLinePlayer::setLpfFreq(f32 lpfFreq)
{
    mLpfFreq = lpfFreq;
    if (mSoundHandle->isAttachedSound()) {
        f32 lpfFreq2 = mLpfFreq;
        nw::snd::internal::BasicSound* sound = mSoundHandle->mSound;
        if (sound) sound->setLpfFreq(lpfFreq2);
    }
}

void al::BgmLinePlayer::setFxSend(f32 send)
{
    mFxSend = send;
    if (mSoundHandle->isAttachedSound()) {
        f32 fxSend = mFxSend;
        nw::snd::internal::BasicSound* sound = mSoundHandle->mSound;
        if (sound) sound->setFxSend(0, fxSend);
    }
}

void al::BgmLineDirector::setStageLineLpfFreq(f32 lpfFreq)
{
    mStageLine->mPlayer->setLpfFreq(lpfFreq);
}

void al::BgmLineDirector::setStageLineFxSend(f32 send)
{
    mStageLine->mPlayer->setFxSend(send);
}

void al::setSeFxSend(al::SoundVolumeControl* sound, s32 index, f32 send)
{
    al::SoundControlParam* param = sound->getParam();
    f32* fxSends = param->mFxSends[index];
    if (*fxSends == send) return;
    *fxSends = send;
    sound->setChanged();
}

al::SoundPlayerCtrl* al::findSoundPlayerCtrl(al::SoundPlayerList* playerList, s32 playerId)
{
    al::SoundPlayerCtrl* p;
    s32 i = 0;
    if (playerList->mPlayerCtrls.mPtrNum > 0) {
        for (;;) {
            p = playerList->mPlayerCtrls.unsafeAt(i);
            if (p->getPlayerId() == playerId) break;
            i++;
            if (playerList->mPlayerCtrls.mPtrNum <= i) return NULL;
        }
        return p;
    }
    return NULL;
}
