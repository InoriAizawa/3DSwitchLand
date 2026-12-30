#include "Player/GhostPlayerRestart.hpp"

#include "Enemy/GhostPlayerRecorder.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::restartGhostPlayer(s32 delay)
{
    if (al::isExistSceneObj(cSceneObjId_GhostPlayerRecorder)) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_GhostPlayerRecorder);
        if (iSceneObj) ((GhostPlayerRecorder*)iSceneObj)->restartGhostPlayer(delay);
    }
}
