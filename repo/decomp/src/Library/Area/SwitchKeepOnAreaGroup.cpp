#include "Library/Area/SwitchKeepOnAreaGroup.hpp"

#include "Library/Area/SwitchAreaDirectorTypes.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::SwitchKeepOnAreaGroup::SwitchKeepOnAreaGroup(al::AreaObjGroup* areaGroup)
{
    mOnAreas = NULL;
    mAreaGroup = areaGroup;
    mMaxOnAreaNum = 0;
    mOnAreaNum = 0;
    if (areaGroup) {
        s32 areaObjNum = areaGroup->mAreaObjNum;
        mMaxOnAreaNum = areaObjNum;
        if (areaObjNum > 0) mOnAreas = (al::IUseStageSwitch**)operator new[](areaObjNum << 2);
    }
}

void al::SwitchAreaDirector::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{
    al::initExecutorMapObjMovement(this, info);
    makeActorAppeared();
    al::AreaObjGroup* areaObjGroup = al::getAreaObjGroup("SwitchOnArea");
    if (areaObjGroup) {
        void* switchOnAreaGroup = operator new(4);
        if (switchOnAreaGroup) field<s32>(switchOnAreaGroup, 0x0) = (s32)areaObjGroup;
        mSwitchOnAreaGroup = (al::SwitchOnAreaGroup*)switchOnAreaGroup;
    }
    al::AreaObjGroup* areaObjGroup2 = al::getAreaObjGroup("SwitchKeepOnArea");
    if (areaObjGroup2) {
        mSwitchKeepOnAreaGroup = new al::SwitchKeepOnAreaGroup(areaObjGroup2);
    }
}
