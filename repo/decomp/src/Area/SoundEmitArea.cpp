#include "Area/SoundEmitAreaParts.hpp"

#include "Area/SoundEmitArea.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundEmitArea::init(const al::ByamlIter& placementInfo)
{
    s32 seId[2];
    al::AreaObj::init(placementInfo);
    field<s32>(seId, 0x0) = -1;
    al::tryGetArg0((s32*)seId, placementInfo);
    al::tryGetArg1(&unk5C.unk0, placementInfo);
    al::tryGetArg2(&mFadeFrames, placementInfo);
    mIsOnce = false;
    mIsPlayed = false;
    al::tryGetArg3(&mIsOnce, placementInfo);
    sead::FormatFixedSafeString<128> keeperName("SoundEmitArea:%d", field<s32>(seId, 0x0));
    mAudioKeeper = al::createAudioKeeper(keeperName, 2);
}

SoundEmitArea::SoundEmitArea(const char* name)
    : al::AreaObj(name)
{
    mIsOnce = false;
    mIsPlayed = false;
    mAudioKeeper = NULL;
    mIsPlaying = false;
    unk5C.unk0 = 0;
    mFadeFrames = 0;
    al::createSceneObj(cSceneObjId_SoundEmitAreaHolder);
}

bool al::tryGetArg3(bool* arg, const al::ByamlIter& iter)
{
    return al::tryGetArgBool(arg, iter, "Arg3");
}
