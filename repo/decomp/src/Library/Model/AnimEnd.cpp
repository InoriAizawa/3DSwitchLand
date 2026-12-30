#include "Library/Model/AnimEnd.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/AngleHV.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/C_003D91E8.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::isMclAnimEnd(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMclAnim->isAnimEnd();
}

bool al::AnimPlayerSimple::isAnimEnd()
{
    s32 isEnd;
    if (mCurrentResource) {
        C_003D91E8* c_003D91E8 = &mAnimObj->unk30;
        if (!(field<f32>(c_003D91E8, 0x18) <= field<f32>(c_003D91E8, 0x8))) {
            isEnd = 0;
            return isEnd;
        }
    }
    isEnd = 1;
    return isEnd;
}

bool al::isInAngleDegreeHV(const sead::Vector3f& vec, const sead::Vector3f& front, const sead::Vector3f& up, f32 degreeH, f32 degreeV)
{
    return al::isInAngleHV(vec, front, up, degreeH * 0.017453292f, degreeV * 0.017453292f);
}

s32 al::ModelKeeper::findJointIndex(const char* jointName)
{
    nw::ut::ResDictionary* joints;
    nw::gfx::ResTransformNode* resModel = mModelCtr->mGfxModel->mResource;
    if (resModel && (0x40000092 & ~resModel->mTypeInfo) != 0) resModel = NULL;
    if (resModel) {
        s32 skeletonOffset = field<s32>(resModel, 0xE0);
        s32 jointDict = 0;
        s32 resSkeleton = (s32)(skeletonOffset == 0 ? (u8*)(void*)jointDict : (u8*)resModel + skeletonOffset + 0xE0);
        s32 jointDictOffset = field<s32>(resSkeleton, 0x1C);
        if (jointDictOffset != 0) jointDict = jointDictOffset + resSkeleton + 0x1C;
        const char* p = (const char*)jointDict;
        s32 v5 = 0;
        if ((u32)(s32)p != (u32)v5) {
            p = jointName;
            v5 = 0;
        }
        joints = (nw::ut::ResDictionary*)jointDict;
        if ((u32)(s32)p != (u32)v5) {
            nw::ut::ResDictionaryNode* resDictionaryNode = nw::ut::findDictionaryNode(&joints, jointName, strlen(jointName));
            if (resDictionaryNode) return (s32)((u8*)resDictionaryNode + -(s32)joints - 0x1C) >> 4;
        }
    }
    return -1;
}

bool al::tryGetScale(sead::Vector3f* scale, const al::ActorInitInfo& info)
{
    s32 value[3];
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (!placementInfo->isValid() || !placementInfo->tryGetFloatByKey((f32*)value, "scale_x") || !placementInfo->tryGetFloatByKey((f32*)((s32)value + 4), "scale_y") || !placementInfo->tryGetFloatByKey((f32*)((s32)value + 8), "scale_z")) return false;
    scale->x = field<f32>(value, 0x0);
    scale->y = field<f32>(value, 0x4);
    scale->z = field<f32>(value, 0x8);
    return true;
}
