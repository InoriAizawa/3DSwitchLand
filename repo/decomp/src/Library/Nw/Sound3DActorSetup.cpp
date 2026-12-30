#include "Library/Nw/Sound3DActorSetup.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundStartResult.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/Audio3DActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern nw::snd::internal::AmbientInfo sAudio3DActorAmbientInfo;

SoundStartResult sead::Audio3DActor::setupSoundWithInfo(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::SoundStartInfo* startInfo, bool* isHold)
{
    nw::snd::Sound3DInfo sound3DInfo;
    nw::snd::internal::AmbientInfo ambientInfo;
    if (field<u8>(this, 0x85) == 0) return cSoundStartResult_NotAvailable;
    nw::snd::Sound3DParam sound3DParam;
    sound3DParam.mPosition = mPosition;
    sound3DParam.mVelocity = mVelocity;
    sound3DParam.mActorUserParam = field<s32>(this, 0x68);
    s32 archivePlayer = field<s32>(this, 0x64);
    if (archivePlayer != 0) {
        nw::snd::SoundArchive* soundArchive = (nw::snd::SoundArchive*)field<s32>(archivePlayer, 0x4);
        if (soundArchive->readSound3DInfo(soundId, &sound3DInfo)) {
            sound3DParam.mControlFlags = sound3DInfo.mControlFlags;
            sound3DParam.mDecayRatio = sound3DInfo.mDecayRatio;
            sound3DParam.mDopplerFactor = sound3DInfo.mDopplerFactor;
            u8 decayCurve = sound3DInfo.mDecayCurve;
            if (decayCurve != 1 && decayCurve == 2) {
                sound3DParam.mDecayCurve = decayCurve;
            } else {
                sound3DParam.mDecayCurve = 1;
            }
        }
        sound3DParam.mSoundUserParam = soundArchive->getSoundUserParam(soundId);
    }
    ambientInfo = *&sAudio3DActorAmbientInfo;
    ambientInfo.mParamUpdateCallback = (S_0022ABB8__0*)field<s32>(this, 0x60);
    ambientInfo.mArgUpdateCallback = (s32)((u8*)this + 0x5C);
    s32 argAllocator = field<s32>(this, 0x60);
    ambientInfo.mArg = &sound3DParam;
    if (argAllocator != 0) argAllocator += 4;
    ambientInfo.mArgAllocator = (S_0022ABB8__8*)argAllocator;
    SoundStartResult result = ((nw::snd::SoundActor*)((u8*)this + 0x4))->nw::snd::SoundActor::setupSoundWithAmbientInfo(handle, soundId, startInfo, &ambientInfo, isHold);
    nw::snd::internal::BasicSound* sound = handle->mSound;
    if (sound) sound->setPanCurve(3);
    return (SoundStartResult)(u8)result;
}

nw::snd::Sound3DParam::Sound3DParam()
{
    mControlFlags = 0;
    mActorUserParam = 0;
    mSoundUserParam = 0;
    mDecayRatio = 0.5f;
    mDecayCurve = 1;
    mDopplerFactor = 0;
}

void* nw::snd::internal::SoundArchiveSoundEntry::getSound3dInfo()
{
    u32 offset;
    s32 value = mOptions.getValue(&offset, 8);
    if (value != 0) value = (s32)((u8*)this + offset);
    return (void*)value;
}

// Gives false when the sound has no 3D settings of its own.
bool nw::snd::SoundArchive::readSound3DInfo(u32 soundId, nw::snd::Sound3DInfo* outInfo)
{
    nw::snd::internal::SoundArchiveSoundEntry* soundInfo = mFileReader->mInfoBlock->getSoundInfo(soundId);
    if (soundInfo) {
        void* sound3dInfo = soundInfo->getSound3dInfo();
        if (sound3dInfo) {
            outInfo->mControlFlags = field<s32>(sound3dInfo, 0x0);
            outInfo->mDecayRatio = field<f32>(sound3dInfo, 0x4);
            outInfo->mDecayCurve = field<u8>(sound3dInfo, 0x8);
            outInfo->mDopplerFactor = field<u8>(sound3dInfo, 0x9);
            return true;
        }
    }
    return false;
}

s32 nw::snd::SoundArchive::getSoundUserParam(u32 soundId)
{
    nw::snd::internal::SoundArchiveSoundEntry* soundInfo = mFileReader->mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return (s32)soundInfo;
    return soundInfo->getUserParam();
}
