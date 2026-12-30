#include "Library/Effect/EffectEmitEmitter.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Audio/BgmBeatCounterUpdate.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Effect/EffectEmitterMtx.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundPauseState.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Library/Rail/BezierRailPartCalc.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Util/StructInits.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void al::Effect::emitEmitter(al::EffectEmitter* emitter, sead::Vector3f* position)
{
    sead::Vector3f offsetPos;
    sead::Matrix34f offsetMtx;
    sead::Matrix34f* followMtx = mFollowMtx;
    al::EffectInfo* info = mInfo;
    s32 drawGroup = info->mDrawGroup;
    if (!followMtx) {
        if (!position) goto L19;
    } else if (!position) {
        if (info->mIsEmitIgnoreRotate || info->mIsSetFollowPosPtr) goto L19;
        emitter->emit(followMtx, NULL, drawGroup);
        if (!emitter->isAlive()) goto L50;
        al::EffectInfo* info2 = mInfo;
        sead::Matrix34f* followMtx2 = mFollowMtx;
        if (!info2->mIsExistPosOffset) {
            al::setEmitterMtx(emitter, info2, followMtx2);
            goto L50;
        }
        transformVector(&offsetPos, followMtx2, &info2->mPosOffset);
        nn::math::MTX34Copy(&offsetMtx, followMtx2);
        offsetMtx.m[0][3] = offsetPos.x;
        offsetMtx.m[1][3] = offsetPos.y;
        offsetMtx.m[2][3] = offsetPos.z;
        al::setEmitterMtx(emitter, info2, &offsetMtx);
        goto L50;
    }
    emitter->emit(NULL, position, drawGroup);
    goto L50;
L19:;
    emitter->emit(NULL, mTransPtr, drawGroup);
    if (emitter->isAlive()) al::updateEffectEmitterMtx(emitter, mInfo, mTransPtr, mFollowMtx);
L50:;
    nw::eft::Handle* handle = emitter->mHandle;
    nw::eft::EmitterSet* emitterSet = handle->mEmitterSet;
    if (emitterSet && handle->mEmitterSetId == emitterSet->mId) {
        al::EffectInfo* info3 = mInfo;
        s32 particleScale = bits(info3->mParticleScale);
        if (particleScale != 0x3F800000) {
            emitterSet->mOwnParticleScale.y = flt(particleScale);
            emitterSet->mOwnParticleScale.x = flt(particleScale);
            f32 particleScaleY = flt(particleScale) * emitterSet->mMatrixScale.y;
            emitterSet->mParticleScale.x = flt(particleScale) * emitterSet->mMatrixScale.x;
            emitterSet->mParticleScale.y = particleScaleY;
        }
        s32 emitRatio = bits(info3->mEmitRatio);
        if (emitRatio != 0x3F800000) {
            s32 emitterIndex = 0;
            if (emitterSet->mEmitterNum > 0) {
                do {
                    s32 wordIndex = emitterIndex * 3;
                    emitterIndex++;
                    field<s32>(emitterSet, wordIndex * 8 + 0x30) = toInt(flt(emitRatio) * 256.0f);
                } while (emitterSet->mEmitterNum > emitterIndex);
            }
        }
        if (info3->mIsExistColor) {
            f32 r = info3->mColor.r;
            f32 g = info3->mColor.g;
            f32 b = info3->mColor.b;
            emitterSet->mColor.a = info3->mColor.a;
            emitterSet->mColor.r = r;
            emitterSet->mColor.g = g;
            emitterSet->mColor.b = b;
        }
    }
}

// False only while an effect that never ends is still there.
bool al::EffectEmitter::isNeedEmit()
{
    s32 isFade;
    al::EffectResourceInfo* resourceInfo = mResourceInfo;
    if (resourceInfo->mIsInfiniteEmission || resourceInfo->mIsInfiniteLife) {
        nw::eft::Handle* handle = mHandle;
        nw::eft::EmitterSet* emitterSet = handle->mEmitterSet;
        if (emitterSet && handle->mEmitterSetId == emitterSet->mId && emitterSet->mEmitterNum > 0) {
            isFade = emitterSet->mIsFade;
            if (isFade == 0) return isFade;
        }
    }
    isFade = 1;
    return isFade;
}

void al::setEmitterMtx(al::EffectEmitter* emitter, al::EffectInfo* info, sead::Matrix34f* mtx)
{
    sead::Matrix34f normalizedMtx;
    if (!info->mIsEmitIgnoreScale) {
        f32 scale = info->mScale;
        nw::eft::EmitterSet* emitterSet = emitter->mHandle->mEmitterSet;
        emitterSet->mMatrixSRT.m[0][0] = mtx->m[0][0] * scale;
        emitterSet->mMatrixSRT.m[1][0] = mtx->m[1][0] * scale;
        emitterSet->mMatrixSRT.m[2][0] = mtx->m[2][0] * scale;
        emitterSet->mMatrixSRT.m[0][1] = mtx->m[0][1] * scale;
        emitterSet->mMatrixSRT.m[1][1] = mtx->m[1][1] * scale;
        emitterSet->mMatrixSRT.m[2][1] = mtx->m[2][1] * scale;
        emitterSet->mMatrixSRT.m[0][2] = mtx->m[0][2] * scale;
        emitterSet->mMatrixSRT.m[1][2] = mtx->m[1][2] * scale;
        emitterSet->mMatrixSRT.m[2][2] = mtx->m[2][2] * scale;
        emitterSet->mMatrixSRT.m[0][3] = mtx->m[0][3];
        emitterSet->mMatrixSRT.m[1][3] = mtx->m[1][3];
        emitterSet->mMatrixSRT.m[2][3] = mtx->m[2][3];
        copyMatrix(&emitterSet->mMatrixRT, mtx);
        emitterSet->mMatrixScale.x = scale;
        emitterSet->mMatrixScale.y = scale;
        emitterSet->mMatrixScale.z = scale;
        emitterSet->mParticleScale.x = emitterSet->mOwnParticleScale.x * scale;
        emitterSet->mParticleScale.y = emitterSet->mOwnParticleScale.y * scale;
        return;
    }
    nn::math::MTX34Copy(&normalizedMtx, mtx);
    al::normalize(&normalizedMtx);
    f32 scale2 = info->mScale;
    nw::eft::EmitterSet* emitterSet2 = emitter->mHandle->mEmitterSet;
    emitterSet2->mMatrixSRT.m[0][0] = normalizedMtx.m[0][0] * scale2;
    emitterSet2->mMatrixSRT.m[1][0] = normalizedMtx.m[1][0] * scale2;
    emitterSet2->mMatrixSRT.m[2][0] = normalizedMtx.m[2][0] * scale2;
    emitterSet2->mMatrixSRT.m[0][1] = normalizedMtx.m[0][1] * scale2;
    emitterSet2->mMatrixSRT.m[1][1] = normalizedMtx.m[1][1] * scale2;
    emitterSet2->mMatrixSRT.m[2][1] = normalizedMtx.m[2][1] * scale2;
    emitterSet2->mMatrixSRT.m[0][2] = normalizedMtx.m[0][2] * scale2;
    emitterSet2->mMatrixSRT.m[1][2] = normalizedMtx.m[1][2] * scale2;
    emitterSet2->mMatrixSRT.m[2][2] = normalizedMtx.m[2][2] * scale2;
    emitterSet2->mMatrixSRT.m[0][3] = normalizedMtx.m[0][3];
    emitterSet2->mMatrixSRT.m[1][3] = normalizedMtx.m[1][3];
    emitterSet2->mMatrixSRT.m[2][3] = normalizedMtx.m[2][3];
    copyMatrix(&emitterSet2->mMatrixRT, &normalizedMtx);
    emitterSet2->mMatrixScale.x = scale2;
    emitterSet2->mMatrixScale.y = scale2;
    emitterSet2->mMatrixScale.z = scale2;
    emitterSet2->mParticleScale.x = emitterSet2->mOwnParticleScale.x * scale2;
    emitterSet2->mParticleScale.y = emitterSet2->mOwnParticleScale.y * scale2;
}

bool al::EffectEmitter::isAlive()
{
    nw::eft::Handle* handle = mHandle;
    nw::eft::EmitterSet* emitterSet = handle->mEmitterSet;
    return emitterSet && handle->mEmitterSetId == emitterSet->mId && emitterSet->mEmitterNum > 0 ? 1 : 0;
}

void al::EffectEmitter::emit(sead::Matrix34f* mtx, sead::Vector3f* trans, s32 drawGroup)
{
    nw::eft::System* system2;
    s32 firstResourceId;
    sead::Matrix34f* emitterMtx;
    s32 groupId;
    s32 emitterMask;
    nw::eft::Handle* handle;
    s32 emitterSetId = mResourceInfo->mResourceId;
    if (emitterSetId != -1) {
        if (!mtx) {
            nw::eft::System* system = mEffectSystem->mSystem;
            handle = mHandle;
            system->mTransMtx.m[0][3] = trans->x;
            system->mTransMtx.m[1][3] = trans->y;
            system2 = system;
            system->mTransMtx.m[2][3] = trans->z;
            firstResourceId = 0;
            emitterMtx = &system->mTransMtx;
            groupId = (u8)drawGroup;
            emitterMask = -1;
        } else {
            firstResourceId = 0;
            groupId = (u8)drawGroup;
            emitterMask = -1;
            system2 = mEffectSystem->mSystem;
            emitterMtx = mtx;
            handle = mHandle;
        }
        system2->createEmitterSet(handle, *emitterMtx, emitterSetId, firstResourceId, groupId, emitterMask);
    }
}

f32 al::RailSection::getLength()
{
    al::BezierRailPart* bezierPart = mBezierPart;
    return !bezierPart ? mLinearPart->mLength : bezierPart->mLength;
}

bool al::tryGetRailPointTrans(sead::Vector3f* trans, const al::ByamlIter& pointIter)
{
    f32 readTrans[4];
    bool isRead = ((al::ByamlIter&)pointIter).tryGetFloatByKey((f32*)readTrans, "pnt0_x");
    if (isRead) {
        isRead = ((al::ByamlIter&)pointIter).tryGetFloatByKey(&readTrans[1], "pnt0_y");
        if (isRead) {
            isRead = ((al::ByamlIter&)pointIter).tryGetFloatByKey(&readTrans[2], "pnt0_z");
            if (isRead) {
                trans->x = readTrans[0];
                trans->y = readTrans[1];
                trans->z = readTrans[2];
                isRead = true;
            }
        }
    }
    return isRead;
}

void nw::snd::internal::BasicSound::pause(bool isPause, s32 fadeFrames)
{
    f32 currentVolume2;
    f32 fadeOrigin2;
    f32 currentVolume;
    f32 fadeOrigin;
    SoundPauseState pauseState = mPauseState;
    if (!isPause) {
        if (pauseState != cSoundPauseState_Normal && (pauseState == cSoundPauseState_Pausing || pauseState == cSoundPauseState_Paused || pauseState == cSoundPauseState_Unpausing)) {
            s32 pauseFadeCounter = mPauseFadeCounter;
            s32 pauseFadeFrame = mPauseFadeFrame;
            if (pauseFadeCounter >= pauseFadeFrame) {
                currentVolume = mPauseFadeTarget;
            } else {
                f32 pauseFadeOrigin = mPauseFadeOrigin;
                currentVolume = (mPauseFadeTarget - pauseFadeOrigin) * (f32)pauseFadeCounter / (f32)pauseFadeFrame + pauseFadeOrigin;
            }
            s32 resumeFrames = toInt((1.0f - currentVolume) * (f32)fadeFrames);
            if (resumeFrames <= 0) resumeFrames = 1;
            if (pauseFadeCounter >= pauseFadeFrame) {
                fadeOrigin = mPauseFadeTarget;
            } else {
                f32 pauseFadeOrigin2 = mPauseFadeOrigin;
                fadeOrigin = (mPauseFadeTarget - pauseFadeOrigin2) * (f32)pauseFadeCounter / (f32)pauseFadeFrame + pauseFadeOrigin2;
            }
            mPauseFadeOrigin = fadeOrigin;
            mPauseFadeTarget = 1.0f;
            mPauseFadeFrame = resumeFrames;
            mPauseFadeCounter = 0;
            mPauseState = cSoundPauseState_Unpausing;
            mIsUnpause = true;
        }
    } else if (pauseState == cSoundPauseState_Normal || pauseState == cSoundPauseState_Pausing || (pauseState != cSoundPauseState_Paused && pauseState == cSoundPauseState_Unpausing)) {
        s32 pauseFadeCounter2 = mPauseFadeCounter;
        s32 pauseFadeFrame2 = mPauseFadeFrame;
        if (pauseFadeCounter2 >= pauseFadeFrame2) {
            currentVolume2 = mPauseFadeTarget;
        } else {
            f32 pauseFadeOrigin3 = mPauseFadeOrigin;
            currentVolume2 = (mPauseFadeTarget - pauseFadeOrigin3) * (f32)pauseFadeCounter2 / (f32)pauseFadeFrame2 + pauseFadeOrigin3;
        }
        s32 pauseFrames = toInt(currentVolume2 * (f32)fadeFrames);
        if (pauseFrames <= 0) pauseFrames = 1;
        if (pauseFadeCounter2 >= pauseFadeFrame2) {
            fadeOrigin2 = mPauseFadeTarget;
        } else {
            f32 pauseFadeOrigin4 = mPauseFadeOrigin;
            fadeOrigin2 = (mPauseFadeTarget - pauseFadeOrigin4) * (f32)pauseFadeCounter2 / (f32)pauseFadeFrame2 + pauseFadeOrigin4;
        }
        mPauseFadeOrigin = fadeOrigin2;
        mPauseFadeTarget = 0.0f;
        mPauseFadeFrame = pauseFrames;
        mPauseFadeCounter = 0;
        mPauseState = cSoundPauseState_Pausing;
        mIsUnpause = false;
    }
}

void al::BgmLinePlayer::startFromTick(s32 tick)
{
    startCurrent(tick, 1);
}

// The offset is in milliseconds for type 0 and in ticks for type 1.
bool al::BgmLinePlayer::startCurrent(s32 startOffset, s32 startOffsetType)
{
    s32 startInfo[13];
    const char* soundLabel;
    s32 offset = startOffset;
    s32 playParam = (s32)mPlayParam;
    s32 offsetType = startOffsetType;
    if (playParam != 0) {
        if (mIsStartFromFirstBeat && offset <= 0) {
            offsetType = 2;
            offset = mTempoMode == 2 ? field<s32>(playParam, 0x20) : field<s32>(playParam, 0xC);
        }
        s32 tempoMode = mTempoMode;
        mIsStopped = false;
        if (tempoMode == 2) {
            soundLabel = (const char*)field<s32>(playParam, 0x14);
            mIsHurryUp = true;
        } else {
            soundLabel = (const char*)field<s32>(playParam, 0x0);
            mIsHurryUp = false;
        }
        nw::snd::internal::BasicSound* sound = mSoundHandle->mSound;
        if (!sound || !sound->isPrepared()) {
            sead::AudioPlayer* audioPlayer = al::getAudioPlayer();
            audioPlayer->mAudioDataMgr->loadData(soundLabel, -1, 0, NULL);
            ((nw::snd::SoundStartInfo*)startInfo)->mEnableFlag = 0;
            ((nw::snd::SoundStartInfo*)startInfo)->mSequenceData = NULL;
            ((nw::snd::SoundStartInfo*)startInfo)->mBankIds[0] = -1;
            ((nw::snd::SoundStartInfo*)startInfo)->mStartLabel = NULL;
            ((nw::snd::SoundStartInfo*)startInfo)->mBankIds[1] = -1;
            ((nw::snd::SoundStartInfo*)startInfo)->mBankIds[2] = -1;
            ((nw::snd::SoundStartInfo*)startInfo)->mBankIds[3] = -1;
            if (offset > 0) {
                field<u8>(((nw::snd::SoundStartInfo*)startInfo), 0x4) = offsetType;
                ((nw::snd::SoundStartInfo*)startInfo)->mStartOffset = offset;
                ((nw::snd::SoundStartInfo*)startInfo)->mEnableFlag = 1;
            }
            SoundStartResult isStarted = nw::snd::startSoundByLabel(&((nw::snd::SoundArchivePlayer&)*al::getAudioPlayer()), mSoundHandle, soundLabel, ((nw::snd::SoundStartInfo*)startInfo));
            applyParam();
            if ((u8)isStarted != 0) {
                playParam = 0;
                return playParam;
            }
        } else {
            nw::snd::internal::BasicSound* sound2 = mSoundHandle->mSound;
            if (sound2) sound2->startPrepared();
            al::BgmPlayParam* playParam2 = mPlayParam;
            f32 volumeRate = mVolumeRate;
            if (playParam2) mSoundHandle->setVolume(0, volumeRate * playParam2->mVolume);
        }
        playParam = 1;
    }
    return playParam;
}

bool nw::snd::internal::BasicSound::isPause()
{
    SoundPauseState pauseState = mPauseState;
    return pauseState == cSoundPauseState_Pausing || pauseState == cSoundPauseState_Paused ? 1 : 0;
}

void nw::snd::internal::BasicSound::startPrepared()
{
    mIsStart = true;
}

bool al::BgmLinePlayer::isPlaying()
{
    return mSoundHandle->isAttachedSound();
}

bool nw::snd::SoundHandle::isAttachedSound()
{
    s32 isAttached = (s32)mSound;
    if (isAttached != 0) isAttached = 1;
    return isAttached;
}
