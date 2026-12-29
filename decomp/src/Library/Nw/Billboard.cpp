#include "Library/Nw/Billboard.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Sead/MatrixScale.hpp"
#include "Library/Sead/PrimitiveRenderer.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/PrimitiveRendererCtrTypes.hpp"
#include "Library/Sead/PrimitiveRendererTexturedQuad.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Message 35 gets the item, too, whoever sends it.
bool rp::isMsgItemGetByPlayer(u32 msg, al::HitSensor* other)
{
    bool isItemGet;
    if (!al::isSensorPlayer(other) || !rp::isMsgItemGet(msg)) {
        isItemGet = al::isMsg35(msg);
        if (!isItemGet) return isItemGet;
    }
    isItemGet = true;
    return isItemGet;
}

// Multiplies only the rotation parts; the translation of the result stays as it is.
void nn::math::MTX33Mult(sead::Matrix34f* out, sead::Matrix34f* a, sead::Matrix34f* b)
{
    f32 m;
    if (16 != 0xC) {
        f32 m3 = b->m[0][0];
        m = b->m[0][1];
        f32 m2 = b->m[0][2];
        f32 m4 = a->m[0][0];
        f32 m5 = a->m[0][1];
        f32 m6 = a->m[0][2];
        f32 m7 = b->m[1][0];
        f32 m8 = b->m[1][1];
        f32 m9 = b->m[1][2];
        f32 m10 = a->m[1][0];
        f32 m11 = a->m[1][1];
        f32 m12 = a->m[1][2];
        f32 m13 = b->m[2][0];
        f32 m14 = b->m[2][1];
        f32 m15 = b->m[2][2];
        f32 m16 = a->m[2][0];
        f32 m17 = a->m[2][1];
        f32 m18 = a->m[2][2];
        out->m[0][0] = m3 * m4 + m7 * m5 + m13 * m6;
        out->m[0][1] = m * m4 + m8 * m5 + m14 * m6;
        out->m[0][2] = m2 * m4 + m9 * m5 + m15 * m6;
        out->m[1][0] = m3 * m10 + m7 * m11 + m13 * m12;
        out->m[1][1] = m * m10 + m8 * m11 + m14 * m12;
        out->m[1][2] = m2 * m10 + m9 * m11 + m15 * m12;
        out->m[2][0] = m3 * m16 + m7 * m17 + m13 * m18;
        out->m[2][1] = m * m16 + m8 * m17 + m14 * m18;
        out->m[2][2] = m2 * m16 + m9 * m17 + m15 * m18;
        return;
    }
    f32 m19 = b->m[0][0];
    f32 m20 = b->m[0][1];
    f32 m21 = b->m[0][2];
    f32 m22 = b->m[0][3];
    f32 m23 = b->m[1][0];
    f32 m24 = b->m[1][1];
    f32 m25 = a->m[0][0];
    f32 m26 = a->m[0][3];
    f32 m27 = a->m[1][2];
    f32 m28 = a->m[0][1];
    f32 m29 = a->m[1][0];
    f32 m30 = b->m[1][2];
    f32 m31 = b->m[1][3];
    f32 m32 = b->m[2][0];
    f32 m33 = a->m[1][3];
    f32 m34 = a->m[0][2];
    f32 m35 = a->m[1][1];
    f32 m36 = a->m[2][0];
    out->m[0][0] = m19 * m25 + m22 * m28 + m30 * m34;
    out->m[0][1] = m20 * m25 + m23 * m28 + m31 * m34;
    out->m[0][2] = m21 * m25 + m24 * m28 + m32 * m34;
    out->m[0][3] = m19 * m26 + m22 * m29 + m30 * m35;
    out->m[1][0] = m20 * m26 + m23 * m29 + m31 * m35;
    out->m[1][1] = m21 * m26 + m24 * m29 + m32 * m35;
    out->m[1][2] = m19 * m27 + m22 * m33 + m30 * m36;
    out->m[1][3] = m20 * m27 + m23 * m33 + m31 * m36;
    out->m[2][0] = m21 * m27 + m24 * m33 + m32 * m36;
}

void nw::gfx::calcScreenBillboardMatrix(sead::Matrix34f* out, nw::gfx::CalculatedTransform* world, sead::Matrix34f* inverseView, sead::Vector3f* direction, f32 upX, f32 upY, f32 upZ)
{
    s32 axes[12];
    field<f32>(axes, 0x20) = upX;
    field<f32>(axes, 0x24) = upY;
    field<f32>(axes, 0x28) = upZ;
    if ((s32)(32 & ~world->mFlags) == 0) {
        field<f32>(axes, 0x0) = 0.0f;
        field<f32>(axes, 0x4) = 1.0f;
        field<f32>(axes, 0x8) = 0.0f;
        nn::math::VEC3Cross((sead::Vector3f*)((s32)axes + 0xC), (sead::Vector3f*)axes, direction);
        f32 rightX = field<f32>(axes, 0xC);
        f32 rightY = field<f32>(axes, 0x10);
        f32 rightZ = field<f32>(axes, 0x14);
        f32 rightScale = 1.0f / __builtin_sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
        field<f32>(axes, 0xC) = rightX * rightScale;
        field<f32>(axes, 0x10) = rightY * rightScale;
        field<f32>(axes, 0x14) = rightZ * rightScale;
        nn::math::VEC3Cross((sead::Vector3f*)axes, direction, (sead::Vector3f*)((s32)axes + 0xC));
        out->m[0][0] = field<f32>(axes, 0xC);
        out->m[0][1] = field<f32>(axes, 0x0);
        out->m[0][2] = direction->x;
        out->m[0][3] = 0.0f;
        out->m[1][0] = field<f32>(axes, 0x10);
        out->m[1][1] = field<f32>(axes, 0x4);
        out->m[1][2] = direction->y;
        out->m[1][3] = 0.0f;
        out->m[2][0] = field<f32>(axes, 0x14);
        out->m[2][1] = field<f32>(axes, 0x8);
        out->m[2][2] = direction->z;
        out->m[2][3] = 0.0f;
    } else {
        f32 upAxisX = field<f32>(axes, 0x20);
        f32 upAxisY = field<f32>(axes, 0x24);
        f32 upAxisZ = field<f32>(axes, 0x28);
        f32 upScale = 1.0f / __builtin_sqrtf(upAxisX * upAxisX + upAxisY * upAxisY + upAxisZ * upAxisZ);
        field<f32>(axes, 0x20) = upAxisX * upScale;
        field<f32>(axes, 0x24) = upAxisY * upScale;
        field<f32>(axes, 0x28) = upAxisZ * upScale;
        nn::math::VEC3Cross((sead::Vector3f*)axes, (sead::Vector3f*)((s32)axes + 32), direction);
        f32 sideX = field<f32>(axes, 0x0);
        f32 sideY = field<f32>(axes, 0x4);
        f32 sideZ = field<f32>(axes, 0x8);
        f32 sideScale = 1.0f / __builtin_sqrtf(sideX * sideX + sideY * sideY + sideZ * sideZ);
        field<f32>(axes, 0x0) = sideX * sideScale;
        field<f32>(axes, 0x4) = sideY * sideScale;
        field<f32>(axes, 0x8) = sideZ * sideScale;
        nn::math::VEC3Cross((sead::Vector3f*)((s32)axes + 32), direction, (sead::Vector3f*)axes);
        out->m[0][0] = field<f32>(axes, 0x0);
        out->m[0][1] = field<f32>(axes, 0x20);
        out->m[0][2] = direction->x;
        out->m[0][3] = world->mMtx.m[0][3];
        out->m[1][0] = field<f32>(axes, 0x4);
        out->m[1][1] = field<f32>(axes, 0x24);
        out->m[1][2] = direction->y;
        out->m[1][3] = world->mMtx.m[1][3];
        out->m[2][0] = field<f32>(axes, 0x8);
        out->m[2][1] = field<f32>(axes, 0x28);
        out->m[2][2] = direction->z;
        out->m[2][3] = world->mMtx.m[2][3];
    }
    nn::math::MTX33Mult(out, inverseView, out);
    f32 transY = world->mMtx.m[1][3];
    f32 transZ = world->mMtx.m[2][3];
    out->m[0][3] = world->mMtx.m[0][3];
    out->m[1][3] = transY;
    out->m[2][3] = transZ;
}

void nw::gfx::calcWorldBillboardMatrix(sead::Matrix34f* out, nw::gfx::CalculatedTransform* world, bool isYAxisFree, f32 directionX, f32 directionY, f32 directionZ)
{
    s32 axes[16];
    sead::Vector3f* crossB;
    sead::Vector3f* crossA;
    sead::Vector3f* crossOut;
    sead::Vector3f* worldCrossB;
    sead::Vector3f* worldCrossA;
    sead::Vector3f* worldCrossOut;
    field<f32>(axes, 0x30) = directionX;
    field<f32>(axes, 0x34) = directionY;
    field<f32>(axes, 0x38) = directionZ;
    f32 frontX = field<f32>(axes, 0x30);
    f32 frontY = field<f32>(axes, 0x34);
    f32 x3 = field<f32>(axes, 0x38);
    f32 frontScale = 1.0f / __builtin_sqrtf(frontX * frontX + frontY * frontY + x3 * x3);
    field<f32>(axes, 0x30) = frontX * frontScale;
    field<f32>(axes, 0x34) = frontY * frontScale;
    field<f32>(axes, 0x38) = x3 * frontScale;
    if ((s32)(32 & ~world->mFlags) == 0) {
        field<f32>(axes, 0x0) = 0.0f;
        field<f32>(axes, 0x4) = 1.0f;
        field<f32>(axes, 0x8) = 0.0f;
        nn::math::VEC3Cross((sead::Vector3f*)((s32)axes + 0xC), (sead::Vector3f*)axes, (sead::Vector3f*)((s32)axes + 0x30));
        field<f32>(axes, 0x18) = 1.0f;
        field<f32>(axes, 0x1C) = 0.0f;
        field<f32>(axes, 0x20) = 0.0f;
        nw::eft::normalizeOr((sead::Vector3f*)((s32)axes + 0xC), (sead::Vector3f*)((s32)axes + 0xC), (sead::Vector3f*)((s32)axes + 0x18));
        if (isYAxisFree) {
            crossB = (sead::Vector3f*)((s32)axes + 0xC);
            crossA = (sead::Vector3f*)((s32)axes + 0x30);
            crossOut = (sead::Vector3f*)axes;
        } else {
            crossB = (sead::Vector3f*)axes;
            crossA = (sead::Vector3f*)((s32)axes + 0xC);
            crossOut = (sead::Vector3f*)((s32)axes + 0x30);
        }
        nn::math::VEC3Cross(crossOut, crossA, crossB);
        out->m[0][0] = field<f32>(axes, 0xC);
        out->m[0][1] = field<f32>(axes, 0x0);
        f32 outFrontX = field<f32>(axes, 0x30);
        out->m[0][3] = 0.0f;
        out->m[0][2] = outFrontX;
        out->m[1][0] = field<f32>(axes, 0x10);
        out->m[1][1] = field<f32>(axes, 0x4);
        f32 outFrontY = field<f32>(axes, 0x34);
        out->m[1][3] = 0.0f;
        out->m[1][2] = outFrontY;
        out->m[2][0] = field<f32>(axes, 0x14);
        out->m[2][1] = field<f32>(axes, 0x8);
        f32 outFrontZ = field<f32>(axes, 0x38);
        out->m[2][3] = 0.0f;
        out->m[2][2] = outFrontZ;
    } else {
        s32 axisY = bits(world->mMtx.m[1][1]);
        s32 axisZ = bits(world->mMtx.m[2][1]);
        field<s32>(axes, 0x0) = bits(world->mMtx.m[0][1]);
        field<s32>(axes, 0x4) = axisY;
        field<s32>(axes, 0x8) = axisZ;
        field<f32>(axes, 0xC) = 1.0f;
        field<f32>(axes, 0x10) = 0.0f;
        field<f32>(axes, 0x14) = 0.0f;
        nw::eft::normalizeOr((sead::Vector3f*)axes, (sead::Vector3f*)axes, (sead::Vector3f*)((s32)axes + 0xC));
        nn::math::VEC3Cross((sead::Vector3f*)((s32)axes + 0x18), (sead::Vector3f*)axes, (sead::Vector3f*)((s32)axes + 0x30));
        s32 fallbackY = bits(world->mMtx.m[1][2]);
        s32 fallbackZ = bits(world->mMtx.m[2][2]);
        field<s32>(axes, 0xC) = bits(world->mMtx.m[0][2]);
        field<s32>(axes, 0x10) = fallbackY;
        field<s32>(axes, 0x14) = fallbackZ;
        nw::eft::normalizeOr((sead::Vector3f*)((s32)axes + 0x18), (sead::Vector3f*)((s32)axes + 0x18), (sead::Vector3f*)((s32)axes + 0xC));
        if (!isYAxisFree) {
            worldCrossB = (sead::Vector3f*)axes;
            worldCrossA = (sead::Vector3f*)((s32)axes + 0x18);
            worldCrossOut = (sead::Vector3f*)((s32)axes + 0x30);
        } else {
            worldCrossB = (sead::Vector3f*)((s32)axes + 0x18);
            worldCrossA = (sead::Vector3f*)((s32)axes + 0x30);
            worldCrossOut = (sead::Vector3f*)axes;
        }
        nn::math::VEC3Cross(worldCrossOut, worldCrossA, worldCrossB);
        out->m[0][0] = field<f32>(axes, 0x18);
        out->m[0][1] = field<f32>(axes, 0x0);
        out->m[0][2] = field<f32>(axes, 0x30);
        out->m[0][3] = world->mMtx.m[0][3];
        out->m[1][0] = field<f32>(axes, 0x1C);
        out->m[1][1] = field<f32>(axes, 0x4);
        out->m[1][2] = field<f32>(axes, 0x34);
        out->m[1][3] = world->mMtx.m[1][3];
        out->m[2][0] = field<f32>(axes, 0x20);
        out->m[2][1] = field<f32>(axes, 0x8);
        out->m[2][2] = field<f32>(axes, 0x38);
        out->m[2][3] = world->mMtx.m[2][3];
    }
}

void nn::math::VEC3Cross(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b)
{
    f32 bx = b->x;
    f32 by = b->y;
    f32 x2 = a->x;
    f32 bz = b->z;
    f32 ay = a->y;
    f32 az = a->z;
    out->x = ay * bz - az * by;
    out->y = az * bx - x2 * bz;
    out->z = x2 * by - ay * bx;
}

void nw::eft::normalizeOr(sead::Vector3f* out, sead::Vector3f* vector, sead::Vector3f* fallback)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 lengthSq = x * x + y * y + z * z;
    if (lengthSq != 0.0f) {
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
        out->x = x * inverseLength;
        out->y = y * inverseLength;
        out->z = z * inverseLength;
        return;
    }
    f32 fallbackX = fallback->x;
    f32 fallbackY = fallback->y;
    out->z = fallback->z;
    out->x = fallbackX;
    out->y = fallbackY;
}

void sead::PrimitiveRenderer::drawQuad(const sead::PrimitiveQuadArg& arg)
{
    sead::Vector3f rotate;
    sead::Matrix34f quadMatrix;
    sead::Matrix34f modelQuadMatrix;
    sead::Vector3f scale;
    sead::Vector3f rotatedScale;
    f32 height = arg.mSize.y;
    f32 width = arg.mSize.x;
    if (!arg.mIsHorizontal) {
        scale.y = height;
        scale.x = width;
        scale.z = 1.0f;
        makeScaleTranslationMatrix(&quadMatrix, &scale, (sead::Vector3f*)&arg.mCenter);
    } else {
        rotatedScale.x = height;
        rotatedScale.y = width;
        rotatedScale.z = 1.0f;
        rotate.x = 0.0f;
        rotate.y = 0.0f;
        rotate.z = 1.5707964f;
        makeSrtMatrix(&quadMatrix, &rotatedScale, &rotate, (sead::Vector3f*)&arg.mCenter);
    }
    al::multMtx(&modelQuadMatrix, mModelMatrix, quadMatrix);
    sead::PrimitiveRendererCtr* rendererImpl = mRendererImpl;
    rendererImpl->drawQuad(modelQuadMatrix, arg.mStartColor, arg.mEndColor);
}

void sead::PrimitiveRenderer::end()
{
    sead::PrimitiveRendererCtr* rendererImpl = mRendererImpl;
    rendererImpl->end();
}

void sead::PrimitiveRenderer::begin()
{
    sead::PrimitiveRendererCtr* rendererImpl = mRendererImpl;
    rendererImpl->begin();
}

void sead::PrimitiveRenderer::setModelMatrix(const sead::Matrix34f& matrix)
{
    copyMatrix(&mModelMatrix, (sead::Matrix34f*)&matrix);
}

void sead::PrimitiveRenderer::setViewport(const sead::Viewport& viewport)
{
    sead::PrimitiveRendererCtr* rendererImpl = mRendererImpl;
    rendererImpl->setViewport(viewport);
}

void sead::PrimitiveRenderer::setProjection(sead::Projection& projection)
{
    sead::PrimitiveRendererCtr* rendererImpl = mRendererImpl;
    rendererImpl->setProjection(projection);
}

void sead::PrimitiveRenderer::setCamera(const sead::Camera& camera)
{
    sead::PrimitiveRendererCtr* rendererImpl = mRendererImpl;
    rendererImpl->setCamera(camera);
}
