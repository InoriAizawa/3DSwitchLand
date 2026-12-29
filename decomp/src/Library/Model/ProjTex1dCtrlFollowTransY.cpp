#include "Library/Model/ProjTex1dCtrlFollowTransY.hpp"

#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

al::ProjTex1dCtrlFollowTransY::ProjTex1dCtrlFollowTransY(f32* transYPtr, f32 offset, f32 heightScale)
{
    mOffset = offset;
    mHeightScale = heightScale;
    mTransYPtr = transYPtr;
}

void al::sendProjTex1dMatrix(f32 offset, f32 heightScale)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::ProjTex1dMatrix* projTex1dMatrix = liveActorKit->unk1C;
    sead::Matrix34f* matrix = projTex1dMatrix->mMatrix;
    matrix->m[0][0] = 1.0f;
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = 0.0f;
    matrix->m[0][3] = 0.0f;
    matrix->m[1][0] = 0.0f;
    matrix->m[1][1] = 1.0f;
    matrix->m[1][2] = 0.0f;
    matrix->m[1][3] = -offset;
    matrix->m[2][0] = 0.0f;
    matrix->m[2][1] = 0.0f;
    matrix->m[2][2] = 0.0f;
    matrix->m[2][3] = heightScale;
    projTex1dMatrix->unkC = 0;
}

s32 al::ProjTex1dCtrlFollowTransY::vf04()
{
    return 0;
}

void al::ProjTex1dCtrlFollowTransY::update()
{
    al::sendProjTex1dMatrix(*mTransYPtr + mOffset, mHeightScale);
}
