#include "Player/PlayerCharacterGet.hpp"

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Player/PlayerCharacter.hpp"
#include "System/GameSystem.hpp"
#include "System/RootTask.hpp"

PlayerCharacter* getPlayerCharacter()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mGameSystem->mPlayerCharacter;
}
