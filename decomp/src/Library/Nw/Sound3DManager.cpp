#include "Library/Nw/Sound3DManager.hpp"

#include "Library/Nw/Sound3DActorSetup.hpp"
#include "Library/Nw/Sound3DEngineTypes.hpp"
#include "Library/Nw/SoundAmbientParam.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern u8 data_003D8B94[];

s32 nw::snd::Sound3DManager::getAmbientPriority(nw::snd::Sound3DParam* param, u32 soundId)
{
    nw::snd::Sound3DEngine* engine = mEngine;
    s32 priority = 0;
    if (engine) priority = engine->getAmbientPriority(this, param, soundId);
    return priority;
}

void nw::snd::Sound3DManager::updateAmbientParam(nw::snd::Sound3DParam* param, u32 soundId, nw::snd::SoundAmbientParam* outParam)
{
    nw::snd::Sound3DEngine* engine = mEngine;
    if (engine) engine->updateAmbientParam(this, param, soundId, outParam);
}

nw::snd::Sound3DManager::Sound3DManager()
{
    unk4 = (s32)data_003D8B94;
    mParamPool.mNext = NULL;
    mListeners.mCount = 0;
    mListeners.mNode.mNext = &mListeners.mNode;
    mEngine = &sDefaultSound3DEngine;
    mMaxPriorityReduction = 32;
    mListeners.mNode.mPrev = &mListeners.mNode;
    mPanRange = 0.9f;
    mSonicVelocity = 0.0f;
    mBiquadFilterType = 0;
    mBuffer = NULL;
    mBufferSize = 0;
    mUnusedSize = 0;
    mIsInitialized = false;
}
