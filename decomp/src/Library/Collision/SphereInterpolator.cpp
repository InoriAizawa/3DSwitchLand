#include "Library/Collision/SphereInterpolator.hpp"

#include "Boss/SphereHitInfo.hpp"
#include "Library/Collision/AlSphereInterpolator.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Nn/Matrix34Translate.hpp"
#include "Library/Nw/Billboard.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/WorldMatrixUpdater.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Sound/SeVolumeDirector.hpp"
#include "Types.hpp"

void SoundListenerChanger::end()
{
    al::setSoundListenerPoser(mPrevPoserName);
    al::setSoundEnvironment(mPrevEnvironmentName, 0);
}

s32 al::setSoundEnvironment(const char* name, s32 fadeFrames)
{
    return (s32)((SeVolumeModifierHolder*)field<s32>(al::getSeDirector(), 0x10))->changePreset(0, name, fadeFrames);
}

void nw::gfx::setBlendColor(nw::gfx::ResBlendOperationData** blendOperation, f32 r, f32 g, f32 b, f32 a)
{
    f32* color = &(*blendOperation)->mBlendColor[0];
    *color = r;
    color[1] = g;
    color[2] = b;
    color[3] = a;
    nw::gfx::ResBlendOperationData* blendOperation2 = *blendOperation;
    f32 red = blendOperation2->mBlendColor[0];
    f32 clampedRed = 0.0f;
    if (red > 1.0f) {
        clampedRed = 1.0f;
    } else if (!(red < clampedRed)) {
        clampedRed = red;
    }
    f32 green = blendOperation2->mBlendColor[1];
    f32 clampedGreen = 1.0f;
    s32 redInt = (u8)toUInt(0.5f + clampedRed * 255.0f);
    if (!(green > clampedGreen)) clampedGreen = green < 0.0f ? 0.0f : green;
    f32 blue = blendOperation2->mBlendColor[2];
    f32 clampedBlue = 1.0f;
    s32 greenInt = (u8)toUInt(0.5f + clampedGreen * 255.0f);
    if (!(blue > clampedBlue)) clampedBlue = blue < 0.0f ? 0.0f : blue;
    f32 alpha = blendOperation2->mBlendColor[3];
    s32 blueInt = (u8)toUInt(0.5f + clampedBlue * 255.0f);
    if (alpha > 1.0f) {
        alpha = 1.0f;
    } else if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    blendOperation2->mPackedBlendColor = toUInt(0.5f + alpha * 255.0f) << 0x18 | blueInt << 16 | greenInt << 8 | redInt;
}

nw::ut::ResDictionaryNode* nw::ut::findDictionaryNode(nw::ut::ResDictionary** dictionary, const char* name, s32 length)
{
    s32 previousNode;
    nw::ut::ResDictionary* dictionary2 = *dictionary;
    s32 rootAddress = (s32)((u8*)dictionary2 + dictionary2->unkC.mLeftIndex * 16);
    s32 node = rootAddress + 0xC;
    if ((u32)dictionary2->unkC.mRefBit > (u32)field<s32>(rootAddress, 0xC)) {
        do {
            s32 refBit = field<s32>(node, 0x0);
            previousNode = node;
            node = (s32)((u32)refBit >> 3 < (u32)length && (asr((s8)name[((u32)refBit >> 3)], refBit & 7) & 1) != 0 ? (u8*)dictionary2 + field<u16>(node, 0x6) * 16 + 0xC : (u8*)dictionary2 + field<u16>(node, 0x4) * 16 + 0xC);
        } while ((u32)field<s32>(previousNode, 0x0) > (u32)field<s32>(node, 0x0));
    }
    s32 nameOffset = field<s32>(node, 0x8);
    if (nameOffset == 0 || strcmp(name, (const char*)(nameOffset + node + 8)) != 0) return NULL;
    return (nw::ut::ResDictionaryNode*)node;
}

void nw::gfx::calcWorldTransformBasic(nw::gfx::WorldMatrixUpdater* updater, nw::gfx::CalculatedTransform* world, sead::Vector3f* worldScale, nw::gfx::CalculatedTransform* local, nw::gfx::CalculatedTransform* parentWorld, nw::gfx::CalculatedTransform* parentLocal)
{
    sead::Vector3f translateOnly;
    sead::Vector3f translate;
    f32 scaleZ;
    f32 m;
    u32 localFlags = local->mFlags;
    s32 isScaleParent = 0x200 & ~parentLocal->mFlags;
    if ((s32)(localFlags & 0x60) == 0) {
        if ((s32)(128 & ~localFlags) != 0) {
            m = local->mMtx.m[1][3];
            f32 m2 = local->mMtx.m[2][3];
            translate.x = local->mMtx.m[0][3];
            translate.y = m;
            translate.z = m2;
            if (isScaleParent != 0) {
                world->mMtx.m[0][0] = parentWorld->mMtx.m[0][0] * parentLocal->mScale.x;
                world->mMtx.m[1][0] = parentWorld->mMtx.m[1][0] * parentLocal->mScale.x;
                world->mMtx.m[2][0] = parentWorld->mMtx.m[2][0] * parentLocal->mScale.x;
                world->mMtx.m[0][1] = parentWorld->mMtx.m[0][1] * parentLocal->mScale.y;
                world->mMtx.m[1][1] = parentWorld->mMtx.m[1][1] * parentLocal->mScale.y;
                world->mMtx.m[2][1] = parentWorld->mMtx.m[2][1] * parentLocal->mScale.y;
                world->mMtx.m[0][2] = parentWorld->mMtx.m[0][2] * parentLocal->mScale.z;
                world->mMtx.m[1][2] = parentWorld->mMtx.m[1][2] * parentLocal->mScale.z;
                world->mMtx.m[2][2] = parentWorld->mMtx.m[2][2] * parentLocal->mScale.z;
                world->mMtx.m[0][3] = parentWorld->mMtx.m[0][3];
                world->mMtx.m[1][3] = parentWorld->mMtx.m[1][3];
                world->mMtx.m[2][3] = parentWorld->mMtx.m[2][3];
                nn::math::MTX34MultTranslate(&world->mMtx, &world->mMtx, &translate);
                nn::math::MTX33Mult(&world->mMtx, &world->mMtx, &local->mMtx);
            } else {
                nn::math::MTX34MultTranslate(&world->mMtx, &parentWorld->mMtx, &translate);
                nn::math::MTX33Mult(&world->mMtx, &world->mMtx, &local->mMtx);
            }
        } else {
            f32 m3 = local->mMtx.m[1][3];
            f32 m4 = local->mMtx.m[2][3];
            translateOnly.x = local->mMtx.m[0][3];
            translateOnly.y = m3;
            translateOnly.z = m4;
            if (isScaleParent != 0) {
                world->mMtx.m[0][0] = parentWorld->mMtx.m[0][0] * parentLocal->mScale.x;
                world->mMtx.m[1][0] = parentWorld->mMtx.m[1][0] * parentLocal->mScale.x;
                world->mMtx.m[2][0] = parentWorld->mMtx.m[2][0] * parentLocal->mScale.x;
                world->mMtx.m[0][1] = parentWorld->mMtx.m[0][1] * parentLocal->mScale.y;
                world->mMtx.m[1][1] = parentWorld->mMtx.m[1][1] * parentLocal->mScale.y;
                world->mMtx.m[2][1] = parentWorld->mMtx.m[2][1] * parentLocal->mScale.y;
                world->mMtx.m[0][2] = parentWorld->mMtx.m[0][2] * parentLocal->mScale.z;
                world->mMtx.m[1][2] = parentWorld->mMtx.m[1][2] * parentLocal->mScale.z;
                world->mMtx.m[2][2] = parentWorld->mMtx.m[2][2] * parentLocal->mScale.z;
                world->mMtx.m[0][3] = parentWorld->mMtx.m[0][3];
                world->mMtx.m[1][3] = parentWorld->mMtx.m[1][3];
                world->mMtx.m[2][3] = parentWorld->mMtx.m[2][3];
                nn::math::MTX34MultTranslate(&world->mMtx, &world->mMtx, &translateOnly);
            } else {
                nn::math::MTX34MultTranslate(&world->mMtx, &parentWorld->mMtx, &translateOnly);
            }
        }
    } else if (isScaleParent != 0) {
        world->mMtx.m[0][0] = parentWorld->mMtx.m[0][0] * parentLocal->mScale.x;
        world->mMtx.m[1][0] = parentWorld->mMtx.m[1][0] * parentLocal->mScale.x;
        world->mMtx.m[2][0] = parentWorld->mMtx.m[2][0] * parentLocal->mScale.x;
        world->mMtx.m[0][1] = parentWorld->mMtx.m[0][1] * parentLocal->mScale.y;
        world->mMtx.m[1][1] = parentWorld->mMtx.m[1][1] * parentLocal->mScale.y;
        world->mMtx.m[2][1] = parentWorld->mMtx.m[2][1] * parentLocal->mScale.y;
        world->mMtx.m[0][2] = parentWorld->mMtx.m[0][2] * parentLocal->mScale.z;
        world->mMtx.m[1][2] = parentWorld->mMtx.m[1][2] * parentLocal->mScale.z;
        world->mMtx.m[2][2] = parentWorld->mMtx.m[2][2] * parentLocal->mScale.z;
        world->mMtx.m[0][3] = parentWorld->mMtx.m[0][3];
        world->mMtx.m[1][3] = parentWorld->mMtx.m[1][3];
        world->mMtx.m[2][3] = parentWorld->mMtx.m[2][3];
    } else {
        nn::math::MTX34Copy(&world->mMtx, &parentWorld->mMtx);
    }
    if ((s32)(0x200 & ~parentWorld->mFlags) != 0) {
        worldScale->x = parentWorld->mScale.x * local->mScale.x;
        worldScale->y = parentWorld->mScale.y * local->mScale.y;
        scaleZ = parentWorld->mScale.z * local->mScale.z;
    } else {
        worldScale->x = local->mScale.x;
        worldScale->y = local->mScale.y;
        scaleZ = local->mScale.z;
    }
    worldScale->z = scaleZ;
}

sead::Matrix34f* al::ModelCtr::getBaseMtxPtr()
{
    return &mGfxModel->mLocalTransform.mMtx;
}

sead::Vector3f& al::Triangle::getEdgeNormal(s32 index)
{
    return mNormals[index + 1];
}

sead::Vector3f& al::Triangle::getVertex(s32 index)
{
    return mVertices[index];
}

bool al::SphereHitInfo::isCollisionAtFace()
{
    s32 hitLocation = mHitLocation;
    if (hitLocation != 1) hitLocation = 0;
    return hitLocation;
}

void al::SphereInterpolator::calcInterp(sead::Vector3f* position, f32* radius, sead::Vector3f* remainMove)
{
    position->setMulAdd(mRate, mMove, mStartPosition);
    f32 startRadius = mStartRadius;
    *radius = startRadius + (mEndRadius - startRadius) * mRate;
    if (!remainMove) return;
    remainMove->setMul(mMove, 1.0f - mRate);
}

void al::SphereInterpolator::nextStep()
{
    f32 stepRate = mStepRate;
    f32 rate = mRate;
    mPreviousRate = rate;
    f32 x = rate + stepRate;
    if (1.0f < x) x = 1.0f;
    mRate = x;
}

void al::SphereInterpolator::startInterp(const sead::Vector3f& start, const sead::Vector3f& end, f32 startRadius, f32 endRadius, f32 stepLength)
{
    sead::Vector3f move;
    f32 y;
    f32 z;
    mRate = 0.0f;
    mPreviousRate = 0.0f;
    mStartPosition.x = start.x;
    mStartPosition.y = start.y;
    mStartPosition.z = start.z;
    move.setSub(end, start);
    y = move.y;
    z = move.z;
    mMove.x = move.x;
    mMove.y = y;
    mMove.z = z;
    mStartRadius = startRadius;
    mEndRadius = endRadius;
    f32 x5 = mMove.x;
    f32 moveLength = __builtin_sqrtf(x5 * x5 + y * y + z * z) + endRadius - startRadius;
    if (moveLength <= 0.0f) {
        mStepRate = 1.0f;
    } else {
        mStepRate = stepLength / moveLength;
    }
}

void al::Triangle::copy(const al::Triangle& other)
{
    mCollisionParts = other.mCollisionParts;
    mPrism = other.mPrism;
    mNormals[0] = other.mNormals[0];
    mNormals[1] = other.mNormals[1];
    mNormals[2] = other.mNormals[2];
    mNormals[3] = other.mNormals[3];
    mVertices[0] = other.mVertices[0];
    mVertices[1] = other.mVertices[1];
    mVertices[2] = other.mVertices[2];
}
