#include "Player/PlayerActorInitInfo.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerParts.hpp"
#include "Scene/SceneHeapSetter.hpp"

void rp::createMiiParts()
{
    al::getApplication()->getRootTask();
    al::createMiiParts();
}

void setPlayerActor(al::LiveActor* player)
{
    al::getApplication()->mPlayer = player;
}

PlayerActorInitInfo::PlayerActorInitInfo()
{
    mArchiveNames = rp::getPlayerArchiveNames();
    mAnimArchiveNames = rp::getPlayerAnimArchiveNames();
    mSoundReplacer = rp::getPlayerSoundReplacer();
}
