#include "Library/Sead/Audio3DActorParts.hpp"

#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Sound3DActor.hpp"
#include "Library/Nw/Sound3DManager.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundActorStop.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Library/Sead/Audio3DActor.hpp"
#include "Library/Sead/Audio3DMgr.hpp"
#include "Library/Sead/AudioMgr.hpp"
#include "Library/Sead/AudioPlayerBase.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

extern u8 data_003D9E18[];
extern u8 data_003D9E30[];
extern s32 data_003F38F4;
extern S_002BA7F0* data_003F38F8;
extern s32 data_003F392C;
extern S_002BA7F0* data_003F3930;

bool sead::Audio3DActor::startSound(nw::snd::SoundHandle* handle, u32 soundId, void* startInfo)
{
    s32 isStarted;
    if ((u8)nw::snd::startSound((nw::snd::SoundActor*)((u8*)this + 0x4), handle, soundId, (nw::snd::SoundStartInfo*)startInfo) == 0) {
        isStarted = 1;
    } else {
        isStarted = 0;
    }
    return isStarted;
}

void nw::snd::SoundActor::initialize(s32 archivePlayer)
{
    if (!mIsInitialized) {
        mSoundArchivePlayer = (nw::snd::SoundArchivePlayer*)archivePlayer;
        for (s32 i = 0; i < 4; i++) {
            mExternalSoundPlayers[i].setPlayableSoundCount(i != 0 ? 1 : 0x7FFFFFFF);
        }
        mIsInitialized = true;
        mIsFinalized = false;
    }
}

void sead::Audio3DActor::stopAll(s32 fadeFrames)
{
    ((nw::snd::SoundActor*)((u8*)this + 0x4))->stopAllSound(fadeFrames);
}

void nw::snd::initializeSound3DActor(nw::snd::Sound3DActor* actor, nw::snd::SoundArchivePlayer* archivePlayer, nw::snd::Sound3DManager* manager)
{
    if (!actor->mIsSound3DInitialized) {
        actor->initialize((s32)archivePlayer);
        actor->mArchivePlayer = archivePlayer;
        actor->mManager = manager;
        actor->mIsSound3DInitialized = true;
        actor->mIsSound3DFinalized = false;
    }
}

void sead::Audio3DActor::setPosition(const sead::Vector3f& position)
{
    if (!mIsReset) {
        mVelocity.x = position.x - mPosition.x;
        mVelocity.y = position.y - mPosition.y;
        mVelocity.z = position.z - mPosition.z;
    }
    mPosition = position;
    mIsReset = false;
}

void sead::Audio3DActor::resetPosition()
{
    mIsReset = true;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mPosition = mVelocity;
}

void nw::snd::internal::ExternalSoundPlayer::setPlayableSoundCount(s32 count)
{
    mPlayableCount = count;
    while ((s32)mSoundList.mCount > mPlayableCount) {
        nw::ut::internal::LinkListNode* node = mSoundList.mNode.mNext;
        s32 minPriority = 128;
        s32 stopSound = 0;
        for (;;) {
            s32 isListEnd = node != &mSoundList.mNode ? 0 : 1;
            if ((isListEnd ^ 1) == 0) break;
            s32 priority = usat<7>(field<u8>(node, -0x54) + field<s32>(node, -0x9C));
            s32 prevMinPriority = minPriority;
            if (prevMinPriority > priority) stopSound = (s32)((u8*)node + -0xEC);
            node = node->mNext;
            if (prevMinPriority > priority) minPriority = priority;
        }
        vcall<void>(stopSound, 0x10);
    }
}

void sead::Audio3DActor::initialize(sead::Audio3DMgr* mgr)
{
    s64 q1;
    s64 q2;
    sead::Audio3DMgr* audioMgr = mgr;
    sead::AudioPlayerBase* audioPlayer = sAudioMgrInstance->mAudioPlayer;
    if ((data_003F392C & 1) == 0 && __cxa_guard_acquire((s32*)&data_003F392C)) {
        mgr = (sead::Audio3DMgr*)data_003D9E30;
        data_003F3930 = (S_002BA7F0*)mgr;
    }
    if (audioPlayer) {
        const sead::RuntimeTypeInfo::Interface* playerTypeInfo = audioPlayer->getRuntimeTypeInfo();
        q1 = playerTypeInfo->isDerived((sead::RuntimeTypeInfo::Interface*)&data_003F3930);
        bool isDerivedPlayer = (s32)q1;
        mgr = (sead::Audio3DMgr*)(s32)(q1 >> 32);
        if (isDerivedPlayer) goto L21;
    }
    audioPlayer = NULL;
L21:;
    if ((data_003F38F4 & 1) == 0 && __cxa_guard_acquire((s32*)&data_003F38F4)) {
        mgr = (sead::Audio3DMgr*)data_003D9E18;
        data_003F38F8 = (S_002BA7F0*)mgr;
    }
    if (audioMgr) {
        const sead::RuntimeTypeInfo::Interface* mgrTypeInfo = audioMgr->getRuntimeTypeInfo();
        q2 = mgrTypeInfo->isDerived((sead::RuntimeTypeInfo::Interface*)&data_003F38F8);
        bool isDerivedMgr = (s32)q2;
        mgr = (sead::Audio3DMgr*)(s32)(q2 >> 32);
        if (isDerivedMgr) goto L3D;
    }
    audioMgr = NULL;
L3D:;
    sead::AudioPlayerBase* audioPlayer2 = audioPlayer;
    nw::snd::Sound3DManager* manager = audioMgr->mManager;
    if (audioPlayer2) mgr = (sead::Audio3DMgr*)((u8*)audioPlayer + 0x4);
    if (!audioPlayer2) mgr = NULL;
    nw::snd::initializeSound3DActor((nw::snd::Sound3DActor*)((u8*)this + 0x4), (nw::snd::SoundArchivePlayer*)mgr, manager);
}
