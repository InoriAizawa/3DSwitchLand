#include "MapObj/CourseSelectObj.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CourseSelectObj::init(const al::ActorInitInfo& info)
{
    s32 colorFrame;
    s32 isHideByDokan[1];
    s32 courseId[2];
    al::initActor(this, info);
    colorFrame = 0;
    al::tryGetArg0(&colorFrame, info);
    al::tryStartAction(this, "Wait");
    al::startMclAnimAndSetFrameAndStop(this, "ColorChange", (f32)colorFrame);
    field<s32>(courseId, 0x0) = rp::getCourseSelectWorldIndex();
    field<s32>(courseId, 0x4) = 0;
    field<u8>(isHideByDokan, 0x0) = 0;
    al::tryGetArg1((bool*)isHideByDokan, info);
    if (field<u8>(isHideByDokan, 0x0) != 0 && !((CourseId*)courseId)->isDokanClosed()) {
        makeActorDead();
        return;
    }
    makeActorAppeared();
}

CourseSelectObj::CourseSelectObj(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

s32 rp::getCourseSelectWorldIndex()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CourseSelectWorldIndex);
    return field<s32>(iSceneObj, 0x4);
}
