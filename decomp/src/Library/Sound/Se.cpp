#include "Library/Sound/SeParts.hpp"

#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SequenceSound.hpp"
#include "Library/Nw/SequenceSoundHandle.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SePauseHold.hpp"
#include "Library/Sound/SeUpdater.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundEmitter.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern s32 cSequenceTrackNum;
extern s16 cInvalidSequenceVariable;
extern s32 data_003A2A78;
extern s32 data_003A2A7C;
extern s32 data_003A2A80;
extern u8 data_003D623C[];

bool al::SoundVolumeControl::updateCombinedParam()
{
    if (!mIsChanged) {
        for (s32 i = 0; mParentNum > i; i++) {
            s32 maxParentNum = mMaxParentNum;
            s32 ringIndex = mFirstParentIndex + i;
            if (maxParentNum <= ringIndex) ringIndex -= maxParentNum;
            al::SoundVolumeControlLink* link = &mParents[ringIndex];
            al::SoundVolumeControl* control = link->mControl;
            if (control->mChangeCount != link->mChangeCount || control->isChanged()) goto L18;
        }
        return false;
    }
L18:;
    mCombinedParam.copy(*getParamConst());
    s32 j = 0;
    if (mParentNum > 0) {
        do {
            s32 maxParentNum2 = mMaxParentNum;
            s32 ringIndex2 = mFirstParentIndex + j;
            al::SoundVolumeControlLink* parents = mParents;
            if (maxParentNum2 <= ringIndex2) ringIndex2 -= maxParentNum2;
            al::SoundVolumeControlLink* link2 = &parents[ringIndex2];
            al::SoundVolumeControl* control2 = link2->mControl;
            control2->updateCombinedParam();
            mCombinedParam.combine(control2->mCombinedParam);
            j++;
            link2->mChangeCount = control2->mChangeCount;
        } while (mParentNum > j);
    }
    s32 changeCount = mChangeCount;
    mIsChanged = false;
    mChangeCount = changeCount + 1;
    if (changeCount + 1 == 0x7FFFFFFF) mChangeCount = 0;
    return true;
}

void al::SoundVolumeControl::clear()
{
    mParentNum = 0;
    mFirstParentIndex = 0;
    resetParam();
    mCombinedParam.reset();
    mIsChanged = false;
    mChangeCount = 0;
}

void al::SoundControlParam::combine(const al::SoundControlParam& param)
{
    mVolume *= param.mVolume;
    mPitch *= param.mPitch;
    f32 lpfFreq = param.mLpfFreq;
    f32 lpfFreq2 = mLpfFreq;
    if (lpfFreq2 < lpfFreq) lpfFreq = lpfFreq2;
    mLpfFreq = lpfFreq;
    f32* fxSends = mFxSends[0];
    f32 fxSends2 = *param.mFxSends[0];
    f32 fxSends3 = *fxSends;
    if (!(fxSends3 > fxSends2)) fxSends3 = fxSends2;
    *fxSends = fxSends3;
    f32* fxSends4 = mFxSends[1];
    f32 fxSends5 = *param.mFxSends[1];
    f32 fxSends42 = *fxSends4;
    if (!(fxSends42 > fxSends5)) fxSends42 = fxSends5;
    *fxSends4 = fxSends42;
    mIsPause = param.mIsPause | mIsPause;
    s32 pauseFadeFrames = mPauseFadeFrames;
    s32 pauseFadeFrames2 = param.mPauseFadeFrames;
    if (pauseFadeFrames >= 0 && (pauseFadeFrames2 < 0 || pauseFadeFrames2 > pauseFadeFrames)) pauseFadeFrames2 = pauseFadeFrames;
    mPauseFadeFrames = pauseFadeFrames2;
    s32 resumeFadeFrames = param.mResumeFadeFrames;
    s32 resumeFadeFrames2 = mResumeFadeFrames;
    if (resumeFadeFrames2 > resumeFadeFrames) resumeFadeFrames = resumeFadeFrames2;
    mResumeFadeFrames = resumeFadeFrames;
}

void al::SoundControlParam::copy(const al::SoundControlParam& param)
{
    f32 volume = param.mVolume;
    if (mVolume != volume) mVolume = volume;
    f32 pitch = param.mPitch;
    if (mPitch != pitch) mPitch = pitch;
    f32 lpfFreq = param.mLpfFreq;
    if (mLpfFreq != lpfFreq) mLpfFreq = lpfFreq;
    f32* fxSends = mFxSends[0];
    f32 fxSends2 = *param.mFxSends[0];
    if (*fxSends != fxSends2) *fxSends = (f32)fxSends2;
    f32* fxSends3 = mFxSends[1];
    f32 fxSends4 = *param.mFxSends[1];
    if (*fxSends3 != fxSends4) *fxSends3 = (f32)fxSends4;
    bool isPause = param.mIsPause;
    if (mIsPause != isPause) mIsPause = isPause;
    s32 pauseFadeFrames = param.mPauseFadeFrames;
    if (mPauseFadeFrames != pauseFadeFrames) mPauseFadeFrames = pauseFadeFrames;
    s32 resumeFadeFrames = param.mResumeFadeFrames;
    if (mResumeFadeFrames != resumeFadeFrames) mResumeFadeFrames = resumeFadeFrames;
}

void al::Se::reset()
{
    sead::ListImpl* list = mList;
    if (list) {
        mList = NULL;
        mListNode.erase();
        list->mCount--;
    }
    sead::SoundHandle* soundHandle = mSoundHandle;
    soundHandle->stop(0);
    sead::SoundHandle* soundHandle2 = mSoundHandle;
    soundHandle2->detach();
    mEmitter = NULL;
    mStartInfo = NULL;
    mSeId = cInvalidSoundId;
    mPlayerId = cInvalidSoundPlayerId;
    mProperty = NULL;
    mIsStarted = false;
    mHoldFrames = -1;
    mIsHold = false;
    mIsPauseByOwner = false;
    mIsOwnerStopped = false;
    mIsStoppedByLimit = false;
    mVolumeControl->clear();
    mUpdater = NULL;
    mVariableTrackNo = -2;
    mVariableNo = -1;
    mVariableValue = (s32&)cInvalidSequenceVariable;
    mTempoRatio = 0.0f;
}

void al::Se::startSound()
{
    al::SoundEmitter* emitter = mEmitter;
    s32 seId = getSeId();
    emitter->startSound(mSoundHandle, seId, mStartInfo);
    mIsStarted = true;
}

void al::Se::updateHandle(bool isForce)
{
    s32 isUpdate;
    if (!isForce && !mVolumeControl->updateCombinedParam()) {
        isUpdate = 0;
    } else {
        isUpdate = 1;
    }
    al::SoundControlParam* param = &mVolumeControl->mCombinedParam;
    if (isUpdate != 0) {
        mSoundHandle->setVolume(0, param->mVolume);
        mSoundHandle->mHandle.setPitch(param->mPitch);
        mSoundHandle->setLpfFreq(param->mLpfFreq);
        for (s32 i = 0; i < 2; i++) {
            mSoundHandle->setFxSend(i, *param->mFxSends[i]);
        }
    }
    al::SeUpdater* updater = mUpdater;
    vcall<void>(updater, 0xC, (s32)this);
    s32 isPause = !mIsPauseByOwner && !mVolumeControl->mCombinedParam.mIsPause ? 0 : 1;
    bool isPaused = mSoundHandle->isPaused();
    if ((isPause & ~isPaused) != 0) {
        s32 pauseFadeFrames = param->mPauseFadeFrames;
        bool isOwnerStopped2 = mIsOwnerStopped;
        if (pauseFadeFrames < 0) pauseFadeFrames = 0;
        sead::SoundHandle* soundHandle2 = mSoundHandle;
        if (isOwnerStopped2) pauseFadeFrames = 0;
        soundHandle2->pause(pauseFadeFrames);
        return;
    }
    bool isPaused2 = mSoundHandle->isPaused();
    if ((isPaused2 & ~isPause) == 0) return;
    s32 resumeFadeFrames = param->mResumeFadeFrames;
    bool isOwnerStopped = mIsOwnerStopped;
    if (resumeFadeFrames < 0) resumeFadeFrames = 0;
    sead::SoundHandle* soundHandle = mSoundHandle;
    if (isOwnerStopped) resumeFadeFrames = 0;
    soundHandle->resume(resumeFadeFrames);
}

void al::Se::update()
{
    al::SeUpdater* updater = mUpdater;
    vcall<void>(updater, 0x8, (s32)this);
}

void al::Se::start(void* emitterSource, s32 seId, al::SoundProperty* property, s32 holdFrames, sead::PtrArrayImpl* volumeControls)
{
    mSeId = seId;
    mEmitter = (al::SoundEmitter*)emitterSource;
    mPlayerId = al::getSoundPlayerId(seId);
    mProperty = property;
    s32 v2 = holdFrames >= 0 ? 1 : 0;
    mIsHold = v2;
    mHoldFrames = holdFrames;
    if ((u8)v2 == 0) {
        mUpdater = (al::SeUpdater*)&sSeUpdaterOneShot;
    } else {
        mUpdater = property && (property->mBitFlag & 8) != 0 ? (al::SeUpdater*)&sSeUpdaterHoldNoPause : (al::SeUpdater*)&sSeUpdaterHold;
    }
    if (volumeControls) {
        for (s32 i = 0; volumeControls->mPtrNum > i; i++) {
            mVolumeControl->addParent((al::SoundVolumeControl*)volumeControls->mPtrs[i]);
        }
    }
}

void al::Se::updateSound()
{
    f32 tempoRatio;
    if (isPlaying()) {
        updateHandle(false);
        s32 variableTrackNo = mVariableTrackNo;
        if (variableTrackNo > -2 && cSequenceTrackNum > variableTrackNo) {
            if (variableTrackNo == -1) {
                mSoundHandle->writeSequenceVariable(mVariableNo, mVariableValue);
            } else {
                mSoundHandle->writeSequenceTrackVariable(variableTrackNo, mVariableNo, mVariableValue);
            }
        }
        tempoRatio = mTempoRatio;
        if (tempoRatio > 0.0f) goto L57;
    } else if (mIsStarted && isHold() && !mIsStoppedByLimit && !mIsPauseByOwner && !mVolumeControl->mCombinedParam.mIsPause) {
        al::SoundEmitter* emitter = mEmitter;
        s32 seId = getSeId();
        emitter->startSound(mSoundHandle, seId, mStartInfo);
        updateHandle(true);
        s32 variableTrackNo2 = mVariableTrackNo;
        if (variableTrackNo2 > -2 && cSequenceTrackNum > variableTrackNo2) {
            if (variableTrackNo2 == -1) {
                mSoundHandle->writeSequenceVariable(mVariableNo, mVariableValue);
            } else {
                mSoundHandle->writeSequenceTrackVariable(variableTrackNo2, mVariableNo, mVariableValue);
            }
        }
        tempoRatio = mTempoRatio;
        if (tempoRatio > 0.0f) goto L57;
    }
    return;
L57:;
    mSoundHandle->setTempoRatio(tempoRatio);
}

al::Se::Se(s32 maxVolumeControlNum)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListData = this;
    mList = NULL;
    unk14 = (s32)data_003D623C;
    unk18 = 0;
    unk1C = 0;
    mSoundHandle = NULL;
    mEmitter = NULL;
    mStartInfo = NULL;
    mSeId = cInvalidSoundId;
    mPlayerId = cInvalidSoundPlayerId;
    mProperty = NULL;
    mIsStarted = false;
    mHoldFrames = -1;
    mIsHold = false;
    mIsPauseByOwner = false;
    mIsOwnerStopped = false;
    mIsStoppedByLimit = false;
    mVolumeControl = NULL;
    mVariableNo = -1;
    mUpdater = NULL;
    mVariableTrackNo = -2;
    s32 v = (s16)(s32&)cInvalidSequenceVariable;
    mVariableValue = v;
    mTempoRatio = 0.0f;
    mSoundHandle = new sead::SoundHandle();
    void* p2 = operator new(0x64);
    if (!p2) {
        mVolumeControl = (al::SoundVolumeControl*)p2;
    } else {
        new (p2) al::SoundVolumeControl(maxVolumeControlNum);
        mVolumeControl = (al::SoundVolumeControl*)p2;
    }
    sead::ListImpl* list = mList;
    if (list) {
        mList = NULL;
        mListNode.erase();
        list->mCount--;
    }
    sead::SoundHandle* soundHandle = mSoundHandle;
    soundHandle->stop(0);
    sead::SoundHandle* soundHandle2 = mSoundHandle;
    soundHandle2->detach();
    mEmitter = NULL;
    mStartInfo = NULL;
    mSeId = cInvalidSoundId;
    mPlayerId = cInvalidSoundPlayerId;
    mProperty = NULL;
    mIsStarted = false;
    mHoldFrames = -1;
    mIsHold = false;
    mIsPauseByOwner = false;
    mIsOwnerStopped = false;
    mIsStoppedByLimit = false;
    mVolumeControl->clear();
    mVariableNo = -1;
    mUpdater = NULL;
    mVariableTrackNo = -2;
    mVariableValue = v;
    mTempoRatio = 0.0f;
}

void al::Se::updateVolume()
{
    al::SoundVolumeControl* volumeControl = getVolumeControl();
    volumeControl->getParam();
}

void al::Se::setChanged()
{
    al::SoundVolumeControl* volumeControl = getVolumeControl();
    volumeControl->setChanged();
}

void sead::SoundHandle::setLpfFreq(f32 lpfFreq)
{
    nw::snd::internal::BasicSound* sound = mHandle.mSound;
    if (!sound) return;
    sound->setLpfFreq(lpfFreq);
}

void sead::SoundHandle::setTempoRatio(f32 ratio)
{
    s32 b10[1];
    new (b10) nw::snd::SequenceSoundHandle(&mHandle);
    nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b10, 0x0);
    if (sequenceSound) sequenceSound->setTempoRatio(ratio);
    ((nw::snd::SequenceSoundHandle*)b10)->detachSound();
}

bool sead::SoundHandle::writeSequenceVariable(s32 varNo, s32 value)
{
    s32 b10[1];
    s32 v2;
    new (b10) nw::snd::SequenceSoundHandle(&mHandle);
    nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b10, 0x0);
    if (!sequenceSound) {
        v2 = 0;
    } else {
        sequenceSound->writeVariable(varNo, value);
        v2 = 1;
    }
    ((nw::snd::SequenceSoundHandle*)b10)->detachSound();
    return v2;
}

bool sead::SoundHandle::writeSequenceTrackVariable(s32 trackNo, s32 varNo, s32 value)
{
    s32 b18[1];
    s32 v2;
    field<s32>(b18, 0x0) = value;
    new (b18) nw::snd::SequenceSoundHandle(&mHandle);
    nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b18, 0x0);
    if (!sequenceSound) {
        v2 = 0;
    } else {
        sequenceSound->writeTrackVariable(trackNo, varNo, value);
        v2 = 1;
    }
    ((nw::snd::SequenceSoundHandle*)b18)->detachSound();
    return v2;
}

bool nw::snd::writeSequenceGlobalVariable(s32 varNo, s32 value)
{
    s32 b10[1];
    nw::snd::internal::lockDriverCommand(b10);
    nw::snd::internal::SequenceSound::writeGlobalVariable(varNo, value);
    nw::snd::internal::unlockDriverCommand(b10);
    return true;
}

void sead::SoundHandle::setFxSend(s32 auxBus, f32 send)
{
    nw::snd::internal::BasicSound* sound = mHandle.mSound;
    if (!sound) return;
    sound->setFxSend((u8)auxBus, send);
}

void sead::SoundHandle::setVolume(s32 fadeFrames, f32 volume)
{
    mHandle.setVolume(fadeFrames, volume);
}

void nw::snd::internal::BasicSound::setPitch(f32 pitch)
{
    mPitch = pitch;
}

void sead::SoundHandle::pause(s32 fadeFrames)
{
    nw::snd::internal::BasicSound* sound = mHandle.mSound;
    if (!sound) return;
    sound->pause(true, fadeFrames);
}

void sead::SoundHandle::resume(s32 fadeFrames)
{
    nw::snd::internal::BasicSound* sound = mHandle.mSound;
    if (!sound) return;
    sound->pause(false, fadeFrames);
}

void nw::snd::SoundHandle::setPitch(f32 pitch)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->setPitch(pitch);
}

bool al::SoundVolumeControl::isChanged()
{
    if (!mIsChanged) {
        for (s32 i = 0; mParentNum > i; i++) {
            s32 maxParentNum = mMaxParentNum;
            s32 ringIndex = mFirstParentIndex + i;
            if (maxParentNum <= ringIndex) ringIndex -= maxParentNum;
            al::SoundVolumeControlLink* link = &mParents[ringIndex];
            al::SoundVolumeControl* control = link->mControl;
            if (control->mChangeCount != link->mChangeCount || control->isChanged()) return true;
        }
        return false;
    }
    return true;
}

s32 al::Se::getSeId()
{
    return mSeId;
}

s32 al::Se::getPriority()
{
    al::SoundEmitter* emitter = mEmitter;
    return emitter->getPriority();
}

bool al::Se::isHold()
{
    return mIsHold;
}

al::SoundVolumeControl* al::Se::getVolumeControl()
{
    return mVolumeControl;
}

al::SoundProperty* al::Se::getProperty()
{
    return mProperty;
}

sead::SoundHandle* al::Se::getSoundHandle()
{
    return mSoundHandle;
}

bool al::Se::isPlaying()
{
    sead::SoundHandle* soundHandle = mSoundHandle;
    return soundHandle->isAttached();
}

bool al::Se::isWaitingForStart()
{
    return mIsStarted || mIsStoppedByLimit ? 0 : 1;
}

s32 al::Se::getPlayerId()
{
    return mPlayerId;
}

bool al::Se::isFree()
{
    return !mEmitter ? 1 : 0;
}

bool al::Se::isFinished()
{
    if (!isFree()) {
        if (!isHold()) {
            if (mIsStarted) {
                sead::SoundHandle* soundHandle = mSoundHandle;
                if (!soundHandle->isAttached()) return true;
            }
        } else if (mHoldFrames <= 0) {
            return true;
        }
        return false;
    }
    return true;
}

bool al::Se::isStarted()
{
    return mIsStarted;
}

al::SoundControlParam* al::Se::getParamConst()
{
    al::SoundVolumeControl* volumeControl = getVolumeControl();
    return volumeControl->getParamConst();
}

s32 al::Se::getPlayedFrame()
{
    u32 updateCounter;
    nw::snd::internal::BasicSound* sound = mSoundHandle->mHandle.mSound;
    if (!sound) {
        updateCounter = -1;
    } else {
        updateCounter = sound->mUpdateCounter;
        s32 v = data_003A2A7C;
        s32 v2 = data_003A2A78;
        if ((s32)((join(0, 0) + join(~v, 0) + join((updateCounter >= (u32)v2), 0)) >> 32) != 0) updateCounter = data_003A2A80;
    }
    return updateCounter;
}

bool sead::SoundHandle::isPaused()
{
    s32 v;
    nw::snd::internal::BasicSound* sound = mHandle.mSound;
    if (sound && sound->isPause()) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}
