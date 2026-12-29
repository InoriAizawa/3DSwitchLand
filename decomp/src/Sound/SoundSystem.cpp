#include "Sound/HeadphoneFilter.hpp"

#include "Input/MicLevelInput.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/KeyPose/KeyPoseCurrent.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Resource/SoundHeapLevel.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SoundListenerList.hpp"
#include "Library/Sead/Audio3DMgr.hpp"
#include "Library/Sead/AudioInitializerBase.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioSystemArg.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sound/AudioSystem.hpp"
#include "Library/Sound/AudioSystemBase.hpp"
#include "Library/Sound/MicInput.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundActionInfo.hpp"
#include "Library/Sound/SoundActionInfoFind.hpp"
#include "Library/Sound/SoundDataBase.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Library/Sound/SoundLimiter.hpp"
#include "Library/Sound/SoundLimiterFrame.hpp"
#include "Library/Sound/SoundLimiterPlayingNum.hpp"
#include "Library/Sound/SoundListenerPoser.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Sound/SoundListenerPoserCameraOffset.hpp"
#include "Library/Sound/SoundListenerPoserCameraOffsetFovy.hpp"
#include "Library/Sound/SoundListenerPoserFrontFovy.hpp"
#include "Library/Sound/SoundModifier.hpp"
#include "Library/Sound/SoundPlayerHandle.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "Library/Sound/SoundUserInfo.hpp"
#include "Library/Sound/StageSe.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/AudioModule.hpp"
#include "Sound/GameSoundDataBase.hpp"
#include "Sound/GameSoundResourceLoader.hpp"
#include "Sound/LuigiSoundReplacer.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "Sound/SeVolumeDirector.hpp"
#include "Sound/SoundLimiterList.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern s32 cSpeakerFilterType;
extern f32 cSpeakerFilterValue;
extern s32 cHeadphoneFilterType;
extern f32 cHeadphoneFilterValue;

s32 nn::svc::CloseHandle(nn::Handle a1)
{
    s32 v2;
    s32 v = ::svc<0x23, 0x1>(v2, a1.mValue);
    return v;
}

void SoundSystem::createDataBase()
{
    AudioModule module;
    mDataBaseHolder = new al::SoundDataBaseHolder();
    GameSoundDataBase* dataBase = new GameSoundDataBase();
    mDataBase = (al::SoundDataBase*)dataBase;
    mDataBaseHolder->mDataBase = (al::SoundDataBase*)dataBase;
    module = cAudioModule_DataBaseHolder;
    setModule(&module, mDataBaseHolder);
}

void SoundSystem::createSeDirector()
{
    SeVolumeDirector* p = new SeVolumeDirector();
    mSeDirector = (al::SeDirector*)p;
    vcall<void>(p, 0x0, (s32)mAudioPlayer->mAudioPlayer, 0x4000008);
}

void SoundSystem::createResourceLoader()
{
    AudioModule module;
    al::SeadAudioPlayer* audioPlayer = mAudioPlayer;
    GameSoundResourceLoader* loader = new GameSoundResourceLoader(audioPlayer, (s32)(audioPlayer ? &audioPlayer->unk4 : NULL));
    mResourceLoader = (al::SoundResourceLoader*)loader;
    module = cAudioModule_ResourceLoader;
    setModule(&module, loader);
    mResourceLoader->pushLevel("\217\355\222\223" /* 常駐 */);
}

SoundSystem::SoundSystem()
{
    mIsInitialized = false;
    mMicInput = NULL;
    mHeadphoneFilter = NULL;
    mMasterVolume = NULL;
    mMasterVolume = new MasterVolume(1.0f);
    mAudioPlayer->createSystem(0);
}

void HeadphoneFilter::apply(bool isHeadphone)
{
    s32 playerNum = mPlayerNum;
    if (!isHeadphone) {
        s32 i = 0;
        s32 type = cSpeakerFilterType;
        f32 value = cSpeakerFilterValue;
        if (playerNum > 0) {
            do {
                sead::SoundPlayerHandle soundPlayerHandle;
                mAudioPlayer->getPlayerHandle(&soundPlayerHandle, i);
                if (!mIsFiltered[i]) {
                    soundPlayerHandle.setBiquadFilter(0, 0.0f);
                } else {
                    soundPlayerHandle.setBiquadFilter(type, value);
                }
                i++;
            } while (mPlayerNum > i);
        }
    } else {
        s32 j = 0;
        s32 headphoneType = cHeadphoneFilterType;
        f32 headphoneValue = cHeadphoneFilterValue;
        if (playerNum > 0) {
            do {
                sead::SoundPlayerHandle soundPlayerHandle2;
                mAudioPlayer->getPlayerHandle(&soundPlayerHandle2, j);
                if (!mIsFiltered[j]) {
                    soundPlayerHandle2.setBiquadFilter(0, 0.0f);
                } else {
                    soundPlayerHandle2.setBiquadFilter(headphoneType, headphoneValue);
                }
                j++;
            } while (mPlayerNum > j);
        }
    }
    mIsHeadphone = isHeadphone;
}

void HeadphoneFilter::update()
{
    s32 isHeadphone = nn::snd::getHeadphoneStatus();
    if (mIsHeadphone == isHeadphone) return;
    apply(isHeadphone);
}

void MasterVolume::update()
{
    s32 i = 0;
    f32 baseVolume = mBaseVolume;
    if (mFaders.mPtrNum > 0) {
        do {
            VolumeFader* fader = mFaders.unsafeAt(i);
            s32 step = fader->mStep;
            if (step >= 0) {
                if (step != 0) {
                    f32 targetVolume = fader->mTargetVolume;
                    f32 volume = fader->mVolume;
                    fader->mStep = step - 1;
                    fader->mVolume = (targetVolume - volume) / (f32)step + volume;
                } else {
                    fader->mVolume = fader->mTargetVolume;
                    fader->mStep = -1;
                }
            }
            s32 holdFrame = fader->mHoldFrame;
            if (holdFrame > 0) {
                fader->mHoldFrame = holdFrame - 1;
            } else if (holdFrame == 0) {
                s32 restoreStep = fader->mRestoreStep;
                if (restoreStep >= 0) {
                    fader->mStep = restoreStep;
                    fader->mTargetVolume = fader->mRestoreVolume;
                }
                fader->mHoldFrame = -1;
            }
            i++;
            baseVolume = fader->mVolume * baseVolume;
        } while (mFaders.mPtrNum > i);
    }
    if (mVolume != baseVolume) {
        if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
        sHardwareManager.setMasterVolume(0, baseVolume);
        mVolume = baseVolume;
    }
}

MasterVolume::MasterVolume(f32 volume)
{
    mFaders.mPtrNum = 0;
    mFaders.mPtrNumMax = 0;
    mFaders.ptrs() = NULL;
    mBaseVolume = volume;
    mVolume = volume;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)this, 2, NULL, 4);
    for (s32 i = 0; i < 2; i++) {
        void* fader = operator new(0x18);
        if (fader) {
            field<f32>(fader, 0x0) = 1.0f;
            field<f32>(fader, 0x4) = 1.0f;
            field<s32>(fader, 0x8) = -1;
            field<f32>(fader, 0xC) = 0.0f;
            field<s32>(fader, 0x10) = -1;
            field<s32>(fader, 0x14) = -1;
        }
        mFaders.pushBack((VolumeFader*)fader);
    }
}

void SoundSystem::stopAll(s32 fadeFrames)
{
    al::BgmPlayer* bgmPlayer = mBgmPlayer;
    if (bgmPlayer) bgmPlayer->stop(0);
    al::AudioSystemBase::stopAll(fadeFrames);
}

void SoundSystem::finalize()
{
    if (al::getSceneObjHolder() && al::isExistSceneAudio()) {
        al::SceneAudio* sceneAudio = al::getSceneAudio();
        al::StageSe* stageSe = sceneAudio->mStageSe;
        if (stageSe) stageSe->finalize();
    }
    MicLevelInput* micInput = mMicInput;
    if (micInput) {
        micInput->stop();
        mMicInput->finalize();
    }
    al::AudioSystemBase::finalize();
}

void al::AudioSystemBase::update()
{

}

al::SoundListener::SoundListener(s32 maxPoserNum)
{
    mPosers.mPtrNum = 0;
    mPosers.mPtrNumMax = 0;
    mPosers.ptrs() = NULL;
    mPoserIndex = 0;
    mLimiterList = NULL;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)this, maxPoserNum, NULL, 4);
}

void al::MicInput::stop()
{
    mIsStartFailed = false;
    s32 stopResult = func_001F5BE0();
    if ((stopResult & (s32)0x80000000) >= 0) {
        mIsSampling = false;
    } else {
        if (stopResult != (s32)(s32)0xC9408C01 && (s32)((u32)stopResult >> 0x1F) != 0) {
            nn::dbg::callResultPanicHandler(stopResult, (const char*)data_003A2A94, 0, (const char*)data_003A2A94);
            nn::dbg::Break(0);
        }
        mIsStopFailed = true;
    }
}

void al::MicInput::finalize()
{
    s32 ampResult = nn::mic::SetAmp(false);
    if ((s32)((u32)ampResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(ampResult, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 gainResult = nn::mic::SetAmpGain(mPrevAmpGain);
    if ((s32)((u32)gainResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(gainResult, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 resetResult = nn::mic::ResetBuffer();
    if ((s32)((u32)resetResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(resetResult, "", 0, "");
        nn::dbg::Break(0);
    }
    nn::mic::Finalize();
}

void SoundSystem::createSoundDirector()
{
    AudioModule module;
    al::SoundDirector* director = new al::SoundDirector(2);
    mSoundDirector = director;
    field<s32>(director, 0xC) = (s32)mListenerList;
    mSoundDirector->addModifier((al::SoundModifier*)mSeDirector->mPlayerList);
    module = cAudioModule_SoundDirector;
    setModule(&module, mSoundDirector);
}

void SoundSystem::createListeners()
{
    mListenerList = al::createSoundListeners();
}

void SoundSystem::createDefaultResourceLoader()
{
    AudioModule module;
    al::SeadAudioPlayer* audioPlayer = mAudioPlayer;
    al::SoundResourceLoader* loader = new al::SoundResourceLoader(5, 0x200, audioPlayer, (s32)(audioPlayer ? &audioPlayer->unk4 : NULL));
    mResourceLoader = loader;
    module = cAudioModule_ResourceLoader;
    setModule(&module, loader);
    mResourceLoader->pushLevel("\217\355\222\223" /* 常駐 */);
}

void SoundSystem::update()
{
    al::BgmPlayer* bgmPlayer = mBgmPlayer;
    bgmPlayer->update();
    MicLevelInput* micInput = mMicInput;
    micInput->update();
    mHeadphoneFilter->update();
    mMasterVolume->update();
    al::AudioSystem::update();
}

void al::AudioSystem::update()
{
    al::SeDirector* seDirector = mSeDirector;
    if (seDirector) seDirector->update();
    al::SoundDirector* soundDirector = mSoundDirector;
    if (soundDirector) soundDirector->update();
    al::AudioSystemBase::update();
}

void al::SoundListener::limitSounds(al::SoundDirector* director)
{
    al::SoundLimiterList* soundLimiterList = mLimiterList;
    insertionSortList((sead::ListImpl*)director, -8, (void*)&al::compareSoundPriority);
    for (s32 i = 0; soundLimiterList->mLimiters.mPtrNum > i; i++) {
        al::SoundLimiter* limiter = soundLimiterList->mLimiters.unsafeAt(i);
        limiter->limit(director);
    }
}

void al::SoundLimiterList::add(al::SoundLimiter* limiter)
{
    mLimiters.pushBack(limiter);
}

s32 al::compareSoundPriority(S_001D2410* a, S_001D2410* b)
{
    s32 order;
    al::Se* se = a->unk0;
    s32 priorityA = se->getSeId();
    al::Se* se2 = b->unk0;
    if ((u32)priorityA < (u32)se2->getSeId()) {
        order = -1;
    } else {
        al::Se* se3 = a->unk0;
        s32 priorityA2 = se3->getSeId();
        al::Se* se4 = b->unk0;
        if ((u32)se4->getSeId() < (u32)priorityA2) {
            order = 1;
        } else {
            s32 v4 = b->unk0->getPriority();
            order = v4 - a->unk0->getPriority();
        }
    }
    return order;
}

al::SoundLimiterList::SoundLimiterList(s32 maxNum)
{
    mLimiters.mPtrNum = 0;
    mLimiters.mPtrNumMax = 0;
    mLimiters.ptrs() = NULL;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)this, maxNum, NULL, 4);
}

void al::SoundDirector::addModifier(al::SoundModifier* modifier)
{
    mModifiers.pushBack(modifier);
}

void al::SoundDirector::update()
{
    al::SoundListener* soundListener = mListenerList->getListener(0);
    sead::ListNode* next = mList.mNext;
    sead::ListNode* next2 = next->mNext;
    mPlayingBitFlag = 0;
    while ((s32)next != (s32)this) {
        s32 sound = field<s32>(next, 0x8);
        s32 isFinished = vcall<s32>(sound, 0x24);
        if (isFinished != 0) {
            sead::ListNode* listNode = sound != 0 ? (sead::ListNode*)(sound + 4) : NULL;
            if (field<s32>(listNode, 0xC) != 0) {
                field<s32>(listNode, 0xC) = 0;
                listNode->erase();
                mSoundNum--;
            }
            vcall<void>(sound, 0x1C);
        }
        next = next2;
        next2 = next2->mNext;
    }
    soundListener->limitSounds(this);
    sead::ListNode* next3 = mList.mNext;
    mPlayingBitFlag = 0;
    while ((s32)next3 != (s32)this) {
        s32 playedSound = field<s32>(next3, 0x8);
        s32 isStarting = vcall<s32>(playedSound, 0x40);
        if (isStarting != 0) {
            for (s32 i = 0; mModifiers.mPtrNum > i; i++) {
                al::SoundModifier* soundModifier = mModifiers.at(i);
                vcall<void>(soundModifier, 0x8, playedSound);
            }
            PlayerSoundReplacer* playerSoundReplacer = mPlayerSoundReplacer;
            playerSoundReplacer->replace(playedSound != 0 ? (al::SoundReplaceTarget*)(playedSound + 0x14) : NULL);
            vcall<void>(playedSound, 0x2C);
        }
        vcall<void>(playedSound, 0x30);
        field<u8>(playedSound, 0x43) = 0;
        s32 isPlaying = vcall<s32>(playedSound, 0x28);
        if (isPlaying != 0) {
            s32 property = vcall<s32>(playedSound, 0x44);
            if (property != 0) mPlayingBitFlag = field<s32>(property, 0x4) | mPlayingBitFlag;
        }
        next3 = next3->mNext;
    }
}

al::SoundDirector::SoundDirector(s32 maxModifierNum)
{
    mSoundNum = 0;
    mList.mNext = &mList;
    mListenerList = NULL;
    mPlayingBitFlag = 0;
    mPlayerSoundReplacer = (PlayerSoundReplacer*)&sDefaultSoundReplacer;
    mModifiers.mPtrNum = 0;
    mModifiers.mPtrNumMax = 0;
    mList.mPrev = &mList;
    mModifiers.ptrs() = NULL;
    if (maxModifierNum > 0) sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mModifiers, maxModifierNum, NULL, 4);
}

void al::SoundListenerList::add(al::SoundListener* listener)
{
    mListeners.pushBack(listener);
}

al::SoundListenerList::SoundListenerList(s32 maxNum)
{
    mListeners.mPtrNum = 0;
    mListeners.mPtrNumMax = 0;
    mListeners.ptrs() = NULL;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)this, maxNum, NULL, 4);
}

al::SoundListenerList* al::createSoundListeners()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::SoundLimiterList* limiterList;
    al::SoundListener* listener;
    al::SoundListenerList* listenerList;
    listenerList = new al::SoundListenerList(1);
    listener = new al::SoundListener(5);
    (listenerList)->add(listener);
    al::SoundListenerPoserCamera* cameraPoser = new al::SoundListenerPoserCamera("\203\112\203\201\203\211\210\312\222\165" /* カメラ位置 */);
    (listener)->addPoser((al::SoundListenerPoser*)cameraPoser);
    void* middlePoser = operator new(0x14);
    void* p9 = middlePoser;
    if (p9) {
        middlePoser = p9;
        new (middlePoser) al::SoundListenerPoserFrontFovy("\211\302\225\317\222\206\212\324\210\312\222\165" /* 可変中間位置 */);
    }
    (listener)->addPoser((al::SoundListenerPoser*)middlePoser);
    void* courseSelectPoser = operator new(0x18);
    if (courseSelectPoser) {
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = -400.0f;
        new (courseSelectPoser) al::SoundListenerPoserCameraOffset("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\220\352\227\160\203\212\203\130\203\151\201\133\210\312\222\165" /* コースセレクト専用リスナー位置 */, vector);
    }
    (listener)->addPoser((al::SoundListenerPoser*)courseSelectPoser);
    void* cameraOffsetPoser = operator new(0x18);
    if (cameraOffsetPoser) {
        vector2.x = 0.0f;
        vector2.y = 0.0f;
        vector2.z = 0.0f;
        new (cameraOffsetPoser) al::SoundListenerPoserCameraOffset("\203\112\203\201\203\211\210\312\222\165\203\111\203\164\203\132\203\142\203\147" /* カメラ位置オフセット */, vector2);
    }
    (listener)->addPoser((al::SoundListenerPoser*)cameraOffsetPoser);
    al::SoundListenerPoserCameraOffsetFovy* fovyOffsetPoser = new al::SoundListenerPoserCameraOffsetFovy("\203\112\203\201\203\211\210\312\222\165\203\111\203\164\203\132\203\142\203\147Fovy" /* カメラ位置オフセットFovy */);
    (listener)->addPoser((al::SoundListenerPoser*)fovyOffsetPoser);
    limiterList = new al::SoundLimiterList(2);
    al::SoundLimiterPlayingNum* playingNumLimiter = new al::SoundLimiterPlayingNum();
    (limiterList)->add((al::SoundLimiter*)playingNumLimiter);
    al::SoundLimiterFrame* frameLimiter = new al::SoundLimiterFrame();
    (limiterList)->add((al::SoundLimiter*)frameLimiter);
    field<s32>(listener, 0x4C) = (s32)limiterList;
    return listenerList;
}

s32 nn::mic::ResetBuffer()
{
    bool isSampling;
    s32 samplingResult;
    if (sIsMicBufferSet) {
        samplingResult = nn::mic::ipcIsSampling(&isSampling);
        if ((samplingResult & (s32)0x80000000) >= 0) {
            if (isSampling) return (s32)(s32)0xC8208FF0;
            s32 unmapResult = nn::mic::ipcUnmapSharedMemory();
            sMicSharedMemory.finalize();
            sIsMicBufferSet = false;
            return unmapResult;
        }
    } else {
        samplingResult = (s32)(s32)0xD8208FF8;
    }
    return samplingResult;
}

s32 nn::mic::ipcUnmapSharedMemory()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20000;
    s32 v = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::mic::ipcIsSampling(bool* isSampling)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x60000;
    s32 v = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((v & (s32)0x80000000) >= 0) {
        *(u8*)isSampling = field<u8>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::mic::SetAmp(bool isOn)
{
    return nn::mic::ipcSetPower(isOn);
}

s32 nn::mic::ipcSetPower(bool isOn)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xA0040;
    field<u8>(tls(), 0x84) = isOn;
    s32 v = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 func_001F5BE0()
{
    return nn::mic::ipcStopSampling();
}

s32 nn::mic::ipcStopSampling()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x50000;
    s32 v = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::mic::SetAmpGain(u8 gain)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80040;
    field<u8>(tls(), 0x84) = gain;
    s32 v = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::mic::Finalize()
{
    bool isSampling;
    if (!sIsMicInitialized) return (s32)(s32)0xD8208FF8;
    nn::mic::ipcStopSampling();
    if (sIsMicBufferSet) {
        s32 v4 = nn::mic::ipcIsSampling(&isSampling) & (s32)0x80000000;
        s32 v5 = 0;
        if (v4 >= v5) {
            v4 = isSampling;
            v5 = 0;
        }
        if (v4 == v5) {
            nn::mic::ipcUnmapSharedMemory();
            sMicSharedMemory.finalize();
            sIsMicBufferSet = false;
        }
    }
    sIsMicInitialized = false;
    return nn::svc::CloseHandle(*(nn::Handle*)sMicSession);
}

void al::SoundListener::addPoser(al::SoundListenerPoser* poser)
{
    mPosers.pushBack(poser);
}

s32 al::SoundResourceLoader::pushLevel(const sead::SafeString& name)
{
    mLevel++;
    s32 soundHeapCtrl = mSoundHeapCtrl;
    s32 heapLevel = vcall<s32>(soundHeapCtrl, 0x10);
    if (mLevel > heapLevel) {
        s32 soundHeapCtrl2 = mSoundHeapCtrl;
        heapLevel = vcall<s32>(soundHeapCtrl2, 0x8);
    }
    if (heapLevel < 0) return heapLevel;
    al::SoundHeapLevel* level = mLevels.unsafeAt(mLevel);
    level->reset(name);
    return (s32)level;
}

void al::SoundUserInfo::loadSounds(al::SoundResourceLoader* loader, const char* actionGroupName)
{
    for (s32 i = 0; mActionInfos.mPtrNum > i; i++) {
        al::SoundActionInfo* actionInfo = mActionInfos.unsafeAt(i);
        if (actionInfo->isInGroup(actionGroupName)) {
            for (s32 j = 0; actionInfo->mPlayInfos.mPtrNum > j; j++) {
                al::SoundPlayInfo* playInfo = actionInfo->getPlayInfo(j);
                loader->loadItem(playInfo->mSoundId, -1);
            }
        }
    }
}

void al::AudioSystem::setModule(AudioModule* kind, void* module)
{
    AudioModule kind2 = *kind;
    mModules[safeIndex(kind2, 3)] = module;
}

al::SoundDataBaseHolder::SoundDataBaseHolder()
{
    mDataBase = NULL;
}

void stopBgm(s32 fadeFrames)
{
    SoundSystem* soundSystem = getSoundSystem();
    soundSystem->mBgmPlayer->stop(fadeFrames);
}

void al::BgmPlayer::stop(s32 fadeFrames)
{
    mLinePlayer->stop(fadeFrames);
}

void sead::SoundPlayerHandle::setBiquadFilter(s32 type, f32 value)
{
    nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
    soundPlayer->mBiquadFilterType = type;
    soundPlayer->mBiquadFilterValue = value;
}

void al::SeadAudioPlayer::finalize()
{
    nw::snd::internal::driver::SoundThread* instance = nw::snd::internal::driver::SoundThread::getInstance();
    instance->mUserCallback = 0;
    set_cp15<7, 10, 0, 5>(0);
    instance->mUserCallbackArg = 0;
    sead::AudioPlayer* audioPlayer = mAudioPlayer;
    if (audioPlayer) audioPlayer->finalize();
    sead::Audio3DMgr* audio3DMgr = mAudio3DMgr;
    if (audio3DMgr) audio3DMgr->finalize();
    sead::AudioInitializer* audioInitializer = mAudioInitializer;
    if (audioInitializer) audioInitializer->vf14();
    nw::snd::finalizeSoundSystem();
}

void al::SeadAudioPlayer::stopAll(s32 fadeFrames)
{
    mAudioPlayer->stopAll(fadeFrames);
}

void al::SeadAudioPlayer::createSystem(s32 a1)
{
    sead::AudioSystemCtr* system;
    system = new sead::AudioSystemCtr();
    field<u8>(system, 0x1C) = a1;
    mAudioSystemArg->mAudioSystem = system;
}
