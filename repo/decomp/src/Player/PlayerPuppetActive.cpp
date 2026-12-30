#include "Player/PlayerPuppetActive.hpp"

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

bool rp::isPlayerPuppetActive()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_PlayerHolder);
    return field<s8>(iSceneObj, 0x8);
}
