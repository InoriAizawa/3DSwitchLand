#include "Library/Sead/StereoCameraCalc.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/DirectCamera.hpp"
#include "Library/Sead/DirectProjection.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/StreamRead.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::calcStereoMatrices(nn::ulcd::StereoCamera* stereoCamera, sead::DirectProjection* leftProjection, sead::DirectCamera* leftCamera, sead::DirectProjection* rightProjection, f32 depthLevel, f32 factor, sead::DirectCamera* rightCamera, sead::Projection* baseProjection, sead::Camera* baseCamera, bool isReal)
{
    f32 farDistance;
    sead::Matrix44f leftProjectionMatrix;
    sead::Matrix44f rightProjectionMatrix;
    sead::Matrix34f rightCameraMatrix;
    sead::Matrix34f leftCameraMatrix;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    s32 nearDistance[2];
    sead::getFrustum(&top, &bottom, &left, &right, (f32*)nearDistance, &farDistance, *baseProjection->getProjectionMatrix());
    stereoCamera->SetBaseFrustum(left, right, bottom, top, field<f32>(nearDistance, 0x0), farDistance);
    stereoCamera->SetBaseCamera(&baseCamera->mMatrix);
    if (!isReal) {
        stereoCamera->CalculateMatrices(&leftProjectionMatrix, &leftCameraMatrix, &rightProjectionMatrix, &rightCameraMatrix, depthLevel, factor, 0);
    } else {
        stereoCamera->CalculateMatricesReal(&leftProjectionMatrix, &leftCameraMatrix, &rightProjectionMatrix, &rightCameraMatrix, depthLevel, factor, 0);
    }
    leftProjectionMatrix.m[8] = -leftProjectionMatrix.m[8];
    leftProjectionMatrix.m[9] = -leftProjectionMatrix.m[9];
    leftProjectionMatrix.m[10] = -leftProjectionMatrix.m[10];
    leftProjectionMatrix.m[11] = -leftProjectionMatrix.m[11];
    leftProjection->setDirectProjectionMatrix(leftProjectionMatrix, 0);
    rightProjectionMatrix.m[8] = -rightProjectionMatrix.m[8];
    rightProjectionMatrix.m[9] = -rightProjectionMatrix.m[9];
    rightProjectionMatrix.m[10] = -rightProjectionMatrix.m[10];
    rightProjectionMatrix.m[11] = -rightProjectionMatrix.m[11];
    rightProjection->setDirectProjectionMatrix(rightProjectionMatrix, 0);
    copyMatrix(&leftCamera->mDirectMatrix, &leftCameraMatrix);
    leftCamera->doUpdateMatrix(&leftCamera->mMatrix);
    copyMatrix(&rightCamera->mDirectMatrix, &rightCameraMatrix);
    rightCamera->doUpdateMatrix(&rightCamera->mMatrix);
    stereoCamera->GetCoefficientForParallax();
}
