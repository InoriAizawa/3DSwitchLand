#include "Layout/CounterTimeLimitKill.hpp"

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::killCounterTimeLimit()
{
    if (!al::isExistSceneObj(cSceneObjId_CounterTimeLimit)) return;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterTimeLimit);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x30);
    iSceneObj->initSceneObj();
}
