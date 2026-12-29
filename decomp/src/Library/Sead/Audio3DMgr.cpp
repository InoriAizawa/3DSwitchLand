#include "Library/Sead/Audio3DMgr.hpp"

#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Model/ModelKeeperJointMtx.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nw/Sound3DManager.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/AudioMgr.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioPlayerBase.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

bool nw::snd::Sound3DManager::initialize(nw::snd::SoundArchive* archive, void* buffer, u32 size)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    if (mIsInitialized == 1) return false;
    s32 soundCount = 0;
    if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) soundCount = soundArchivePlayerInfo.mWaveSoundCount + (soundArchivePlayerInfo.mSequenceSoundCount + soundArchivePlayerInfo.mStreamSoundCount);
    mParamPool.create((s32)buffer, size, 0x2C);
    mBufferSize = size;
    mUnusedSize = size - soundCount * 0x2C;
    mBuffer = buffer;
    mIsInitialized = true;
    return true;
}

u32 nw::snd::Sound3DManager::getRequiredMemorySize(nw::snd::SoundArchive* archive)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    s32 soundCount = 0;
    if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) soundCount = soundArchivePlayerInfo.mWaveSoundCount + (soundArchivePlayerInfo.mSequenceSoundCount + soundArchivePlayerInfo.mStreamSoundCount);
    return soundCount * 0x2C;
}

void nw::snd::Sound3DManager::finalize()
{
    bool isInitialized = mIsInitialized;
    if (isInitialized) {
        mEngine = &sDefaultSound3DEngine;
        mMaxPriorityReduction = 32;
        mPanRange = 0.9f;
        mSonicVelocity = 0.0f;
        mBiquadFilterType = 0;
        while ((s32)mListeners.mCount != 0) {
            mListeners.erase(mListeners.mNode.mPrev);
        }
        mParamPool.destroy((s32)mBuffer, mBufferSize);
        mBuffer = NULL;
        mBufferSize = 0;
        mUnusedSize = 0;
        isInitialized = true;
        mIsInitialized = false;
    }
}

void nw::snd::Sound3DListener::resetMatrix()
{
    mMatrix.m[2][3] = 0.0f;
    mMatrix.m[2][2] = 0.0f;
    mMatrix.m[2][1] = 0.0f;
    mMatrix.m[2][0] = 0.0f;
    mMatrix.m[1][3] = 0.0f;
    mMatrix.m[1][2] = 0.0f;
    mMatrix.m[1][1] = 0.0f;
    mMatrix.m[1][0] = 0.0f;
    mMatrix.m[0][3] = 0.0f;
    mMatrix.m[0][2] = 0.0f;
    mMatrix.m[0][1] = 0.0f;
    mMatrix.m[0][0] = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsVelocitySkipped = true;
}

void nw::snd::Sound3DListener::setMatrix(const sead::Matrix34f& matrix)
{
    f32 prevX = mPosition.x;
    f32 prevY = mPosition.y;
    f32 prevZ = mPosition.z;
    mPosition.x = -(matrix.m[2][0] * matrix.m[2][3] + (matrix.m[0][0] * matrix.m[0][3] + matrix.m[1][0] * matrix.m[1][3]));
    mPosition.y = -(matrix.m[2][1] * matrix.m[2][3] + (matrix.m[0][1] * matrix.m[0][3] + matrix.m[1][1] * matrix.m[1][3]));
    mPosition.z = -(matrix.m[2][2] * matrix.m[2][3] + (matrix.m[0][2] * matrix.m[0][3] + matrix.m[1][2] * matrix.m[1][3]));
    bool isVelocitySkipped = mIsVelocitySkipped;
    copy<4>(this, &matrix);
    copy<4>((void*)mMatrix.m[1], (void*)matrix.m[1]);
    copy<4>((void*)mMatrix.m[2], (void*)matrix.m[2]);
    if (isVelocitySkipped) {
        mIsVelocitySkipped = false;
    } else {
        mVelocity.x = mPosition.x - prevX;
        mVelocity.y = mPosition.y - prevY;
        mVelocity.z = mPosition.z - prevZ;
    }
}

void sead::Audio3DMgr::initialize(sead::AudioMgr* audioMgr, sead::Heap* heap)
{
    sead::AudioPlayerBase* audioPlayer = audioMgr->mAudioPlayer;
    sead::AudioPlayer* audioPlayer2 = sead::DynamicCast<sead::AudioPlayer>(audioPlayer);
    nw::snd::SoundArchive* archive = audioPlayer2->mAudioDataMgr->getSoundArchive();
    u32 requiredMemorySize = mManager->getRequiredMemorySize(archive);
    void* buffer = allocFromHeap(requiredMemorySize, heap, 32);
    mBuffer = buffer;
    if (!mManager->initialize(archive, buffer, requiredMemorySize)) return;
    nw::snd::Sound3DManager* manager = mManager;
    manager->mListeners.insert(&manager->mListeners.mNode, &mListener->mLink);
}

void al::setSoundListenerMatrix(sead::Matrix34f* matrix)
{
    al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
    seadAudioPlayer->mAudio3DMgr->mListener->setMatrix(*matrix);
}

void al::resetSoundListenerMatrix()
{
    al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
    seadAudioPlayer->mAudio3DMgr->mListener->resetMatrix();
}

void sead::Audio3DMgr::finalize()
{
    mManager->finalize();
    void* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}

void sead::Audio3DMgr::calc()
{

}

s32 sead::Audio3DMgr::vf24()
{
    return 0;
}
