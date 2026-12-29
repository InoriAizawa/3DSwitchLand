#include "Library/Nw/WaveSound.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SoundInstanceManager.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::WaveSound::initialize()
{
    nw::snd::internal::BasicSound::initialize();
    mTempSpecialHandle = NULL;
    mIsLoading = false;
    mIsInitialized = true;
}

void nw::snd::internal::WaveSound::onUpdatePlayerPriority()
{
    nw::snd::internal::SoundInstanceManager* instanceManager = mInstanceManager;
    s32 priority = usat<7>(mPriority + mAmbientPriority);
    instanceManager->mPriorityList.erase(&mInstanceLink);
    nw::ut::internal::LinkListNode* next = instanceManager->mPriorityList.mNode.mNext;
    s32 isEmpty = next != &instanceManager->mPriorityList.mNode ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        while (usat<7>(field<s32>(next, -0x84) + field<u8>(next, -0x3C)) <= priority) {
            next = next->mNext;
            s32 isEnd = next != &instanceManager->mPriorityList.mNode ? 0 : 1;
            if ((isEnd ^ 1) == 0) break;
        }
    }
    instanceManager->mPriorityList.insert(next, &mInstanceLink);
}

void nw::snd::internal::WaveSound::detachTempSpecialHandle()
{

}

nw::snd::internal::driver::BasicSoundPlayer* nw::snd::internal::WaveSound::getBasicSoundPlayer()
{
    return &mPlayer;
}

bool nw::snd::internal::WaveSound::isAttachedTempSpecialHandle()
{
    s32 tempSpecialHandle = (s32)mTempSpecialHandle;
    if (tempSpecialHandle != 0) tempSpecialHandle = 1;
    return tempSpecialHandle;
}

void nw::snd::internal::WaveSound::finalize()
{
    if (!mIsInitialized) return;
    mIsInitialized = false;
    if (mIsLoading) {
        nw::snd::internal::TaskManager::getInstance()->cancelTask(&mLoadTask);
        mLoadTask.mFinishedEvent.wait();
    }
    nw::snd::internal::BasicSound::finalize();
    mPlayerHeapDataManager.finalize();
    nw::snd::internal::SoundInstanceManager* instanceManager = mInstanceManager;
    instanceManager->mPriorityList.erase(&mInstanceLink);
    finalize();
    instanceManager->mFreeList.insert(&instanceManager->mFreeList.mNode, &mInstanceLink);
}

nw::snd::internal::WaveSound::WaveSound(nw::snd::internal::SoundInstanceManager* a1)
{
    mInstanceManager = a1;
    mLoadTask.mPlayerHeapDataManager = NULL;
    mLoadTask.mPlayerHeap = NULL;
    mLoadTask.mCallback = NULL;
    mLoadTask.mWaveSoundData.mItemId = -1;
    mLoadTask.mCallbackArg = NULL;
    mLoadTask.mWaveSoundData.mAddress = NULL;
    mIsInitialized = false;
}

bool nw::snd::internal::WaveSound::isPrepared()
{
    return mIsPlayerAvailable ? mPlayer.mIsPrepared : 0;
}

nw::ut::internal::RuntimeTypeInfo* nw::snd::internal::WaveSound::getRuntimeTypeInfo()
{
    return &sWaveSoundTypeInfo;
}
