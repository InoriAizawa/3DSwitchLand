#include "MapObj/BlockRailParts.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/System/SystemKit.hpp"
#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

u8* al::tryGetObjectDataByml(const sead::SafeString& archiveName, const sead::SafeString& bymlName)
{
    u8* byml;
    sead::FormatFixedSafeString<256> archivePath("ObjectData/%s", archiveName.cstr());
    al::Resource* resource = alProjectInterface::getSystemKit()->mResourceSystem->findOrCreateResource(archivePath);
    sead::FormatFixedSafeString<128> bymlFileName("%s.byml", bymlName.cstr());
    sead::FormatFixedSafeString<128> bymlFileName2("%s.byml", bymlName.cstr());
    if ((resource->isExistFile(bymlFileName2) ^ 1) != 0) {
        byml = NULL;
    } else {
        byml = resource->getByml(bymlName);
    }
    return byml;
}

BlockRail::BlockRail(const char* name)
    : al::LiveActor(name)
{
    mStartRail = NULL;
    mEndRail = NULL;
    mEndModelName = NULL;
    mRailColor = 0;
}

void BlockRail::init(const al::ActorInitInfo& info)
{
    s32 objectName[4];
    field<s32>(objectName, 0x0) = 0;
    if (al::tryGetObjectName((const char**)objectName, info)) {
        al::ByamlIter byamlIter(al::tryGetObjectDataByml((const char*)field<s32>(objectName, 0x0), "BlockRailParam"));
        byamlIter.tryGetStringByKey(&mEndModelName, "EndModel");
    }
    al::tryGetArg0(&mRailColor, info);
    if (al::tryStartMclAnimIfExist(this, "RailColor")) al::setMclAnimFrameAndStop(this, (f32)mRailColor);
}

void BlockRail::registerToHolder()
{
    al::ISceneObj* blockRailHolder = al::getSceneObj(cSceneObjId_BlockRailHolder);
    s32 railNum = field<s32>(blockRailHolder, 0x8);
    if (railNum < field<s32>(blockRailHolder, 0xC)) {
        field<s32>(field<s32>(blockRailHolder, 0x4), railNum * 4) = (s32)this;
        field<s32>(blockRailHolder, 0x8)++;
    }
}

bool BlockRail::isTerminater()
{
    return false;
}

f32 BlockRail::getLength()
{
    return 0.0f;
}

bool BlockRail::calcCrossRate(f32* outRate, const sead::Vector3f& start, const sead::Vector3f& end)
{
    return false;
}

void BlockRail::calcDir(sead::Vector3f* outDir, f32 rate)
{
    *outDir = *&sead::Vector3f::ez;
}

void BlockRail::calcPos(sead::Vector3f* outPos, f32 rate)
{
    *outPos = *&sead::Vector3f::zero;
}
