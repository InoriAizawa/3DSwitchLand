#include "Library/Scene/SceneObjHolderGetObj.hpp"

#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Execute/ExecuteRequestKeeper.hpp"
#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"
#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

bool al::isExistSceneObj(SceneObjId index)
{
    return al::getCurrentSceneObjHolder()->isExist(index);
}

bool al::SceneObjHolder::isExist(s32 index)
{
    s32 sceneObjs = (s32)mSceneObjs[index];
    if (sceneObjs != 0) sceneObjs = 1;
    return sceneObjs;
}

al::ISceneObj* al::tryGetSceneObj(SceneObjId index)
{
    return al::getCurrentSceneObjHolder()->getObj(index);
}

al::ISceneObj* al::SceneObjHolder::getObj(s32 index)
{
    return mSceneObjs[index];
}

al::AreaObjGroup* al::getAreaObjGroup(const char* name)
{
    return al::getLiveActorKit()->mAreaObjDirector->getGroup(name);
}

al::AreaObjGroup* al::AreaObjDirector::getGroup(const char* name)
{
    s32 middle;
    s32 low = 0;
    s32 groupNum = mGroupNum;
    if (groupNum > 0) {
        for (;;) {
            middle = (s32)(low + groupNum + ((u32)(low + groupNum) >> 0x1F)) >> 1;
            s32 order = strcmp(name, mGroups[middle]->mName);
            if (order > 0) {
                low = middle + 1;
            } else {
                if (order >= 0) break;
                groupNum = middle;
                if (order == 0) break;
            }
            if (groupNum <= low) return NULL;
        }
        return mGroups[middle];
    }
    return NULL;
}

void al::updateKitList(al::LiveActorKit* kit, const char* listName)
{
    al::ExecuteDirector* executeDirector = kit->mExecuteDirector;
    executeDirector->mRequestKeeper->executeAddMovement();
    executeDirector->mRequestKeeper->executeAddDraw();
    executeDirector->mUpdateTable->executeList(listName);
    executeDirector->mRequestKeeper->executeRemoveMovement();
    executeDirector->mRequestKeeper->executeRemoveDraw();
}

void al::ExecuteDirector::draw(const char* tableName)
{
    if (!tableName) {
        (*mDrawTables)->execute();
        return;
    }
    s32 i = 0;
    if (mDrawTableNum > 0) {
        while (!al::isEqualString(tableName, mDrawTables[i]->mName)) {
            i++;
            if (mDrawTableNum <= i) return;
        }
        mDrawTables[i]->execute();
    }
}
