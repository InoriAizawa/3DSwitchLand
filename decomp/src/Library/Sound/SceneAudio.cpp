#include "Library/Sound/SceneAudio.hpp"

#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Scene/Scene.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::SceneAudio::SceneAudio()
    : mListenerUpdater(NULL), mStageSe(NULL), mSoundModifier(NULL), mBgmDirector(NULL)
{
    mBgmDirector = new al::BgmDirector(rp::isMuteBgm());
}

bool al::isExistAreaObjDirector()
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    s32 isExist = (s32)liveActorKit->mAreaObjDirector;
    if (isExist != 0) isExist = 1;
    return isExist;
}

bool rp::isMuteBgm()
{
    SoundSystem* soundSystem = getSoundSystem();
    return soundSystem->mBgmPlayer->mIsMute;
}

void al::SceneAudio::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{
    bool v = al::isExistAreaObjDirector();
    mBgmDirector->mLineDirector->mIsUpdateChangeArea = !v ? 0 : 1;
}

const char* al::SceneAudio::getSceneObjName()
{
    return "\203\126\201\133\203\223\203\111\201\133\203\146\203\102\203\111" /* シーンオーディオ */;
}
