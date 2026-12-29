#include "Library/Nw/CalculatedTransformWorld.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Nn/Matrix34Translate.hpp"
#include "Library/Nw/Billboard.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/MathTransform.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/WorldMatrixUpdater.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void nw::gfx::calcWorldTransformSoftimage(nw::gfx::WorldMatrixUpdater* updater, nw::gfx::CalculatedTransform* world, sead::Vector3f* worldScale, nw::gfx::CalculatedTransform* local, nw::gfx::CalculatedTransform* parentWorld)
{
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    f32 z;
    s32 v = local->mFlags & 0x60;
    if (v == 0) {
        u32 flags = parentWorld->mFlags;
        f32 m = local->mMtx.m[0][3];
        f32 m2 = local->mMtx.m[1][3];
        f32 m3 = local->mMtx.m[2][3];
        vector.x = m;
        vector.y = m2;
        vector.z = m3;
        u32 flags2 = local->mFlags;
        s32 v2 = 0x200 & ~flags;
        s32 v3 = v2 != 0 ? 0 : 1;
        if ((s32)(128 & ~flags2) != 0) {
            if (v3 == 0) {
                nn::math::MTX34Copy(&matrix, &local->mMtx);
                matrix.m[0][3] *= parentWorld->mScale.x;
                matrix.m[1][3] *= parentWorld->mScale.y;
                matrix.m[2][3] *= parentWorld->mScale.z;
                nn::math::MTX34Mult(&world->mMtx, &parentWorld->mMtx, &matrix);
            } else {
                nn::math::MTX34Mult(&world->mMtx, &parentWorld->mMtx, &local->mMtx);
            }
        } else {
            if (v3 == 0) {
                vector.x = m * parentWorld->mScale.x;
                vector.y = m2 * parentWorld->mScale.y;
                vector.z = m3 * parentWorld->mScale.z;
            }
            nn::math::MTX34MultTranslate(&world->mMtx, &parentWorld->mMtx, &vector);
        }
    } else {
        nn::math::MTX34Copy(&world->mMtx, &parentWorld->mMtx);
    }
    if ((s32)(0x200 & ~parentWorld->mFlags) != 0) {
        worldScale->x = parentWorld->mScale.x * local->mScale.x;
        worldScale->y = parentWorld->mScale.y * local->mScale.y;
        z = parentWorld->mScale.z * local->mScale.z;
    } else {
        worldScale->x = local->mScale.x;
        worldScale->y = local->mScale.y;
        z = local->mScale.z;
    }
    worldScale->z = z;
}

void nw::gfx::calcWorldTransformMaya(nw::gfx::WorldMatrixUpdater* updater, nw::gfx::CalculatedTransform* world, sead::Vector3f* worldScale, nw::gfx::CalculatedTransform* local, nw::gfx::CalculatedTransform* parentWorld, nw::gfx::CalculatedTransform* parentLocal)
{
    nn::math::MTX33 mTX334;
    nn::math::MTX33 mTX333;
    nn::math::MTX33 mTX332;
    nn::math::MTX33 mTX33;
    sead::Vector3f vector;
    f32 z;
    s32 v = local->mFlags & 0x60;
    if (v == 0) {
        f32 m = local->mMtx.m[1][3];
        f32 m2 = local->mMtx.m[2][3];
        vector.x = local->mMtx.m[0][3];
        vector.y = m;
        vector.z = m2;
        s32 v2 = 0x200 & ~parentLocal->mFlags;
        if ((s32)(128 & ~local->mFlags) != 0) {
            if (v2 != 0) {
                nn::math::MTX34Copy(&world->mMtx, &parentWorld->mMtx);
                nw::math::MTX34ToMTX33(&mTX33, &world->mMtx);
                f32 x9 = parentLocal->mScale.x;
                mTX332.m[0] = mTX33.m[0] * x9;
                mTX332.m[3] = mTX33.m[3] * x9;
                mTX332.m[6] = mTX33.m[6] * parentLocal->mScale.x;
                mTX332.m[1] = mTX33.m[1] * parentLocal->mScale.y;
                mTX332.m[4] = mTX33.m[4] * parentLocal->mScale.y;
                mTX332.m[7] = mTX33.m[7] * parentLocal->mScale.y;
                mTX332.m[2] = mTX33.m[2] * parentLocal->mScale.z;
                mTX332.m[5] = mTX33.m[5] * parentLocal->mScale.z;
                mTX332.m[8] = mTX33.m[8] * parentLocal->mScale.z;
                nw::math::VEC3Transform(&vector, &mTX332, &vector);
                world->mMtx.m[0][3] += vector.x;
                world->mMtx.m[1][3] += vector.y;
                world->mMtx.m[2][3] += vector.z;
                nn::math::MTX33Mult(&world->mMtx, &world->mMtx, &local->mMtx);
            } else {
                nn::math::MTX34MultTranslate(&world->mMtx, &parentWorld->mMtx, &vector);
                nn::math::MTX33Mult(&world->mMtx, &world->mMtx, &local->mMtx);
            }
        } else if (v2 != 0) {
            nn::math::MTX34Copy(&world->mMtx, &parentWorld->mMtx);
            nw::math::MTX34ToMTX33(&mTX333, &world->mMtx);
            f32 x34 = parentLocal->mScale.x;
            mTX334.m[0] = mTX333.m[0] * x34;
            mTX334.m[3] = mTX333.m[3] * x34;
            mTX334.m[6] = mTX333.m[6] * parentLocal->mScale.x;
            mTX334.m[1] = mTX333.m[1] * parentLocal->mScale.y;
            mTX334.m[4] = mTX333.m[4] * parentLocal->mScale.y;
            mTX334.m[7] = mTX333.m[7] * parentLocal->mScale.y;
            mTX334.m[2] = mTX333.m[2] * parentLocal->mScale.z;
            mTX334.m[5] = mTX333.m[5] * parentLocal->mScale.z;
            mTX334.m[8] = mTX333.m[8] * parentLocal->mScale.z;
            nw::math::VEC3Transform(&vector, &mTX334, &vector);
            world->mMtx.m[0][3] += vector.x;
            world->mMtx.m[1][3] += vector.y;
            world->mMtx.m[2][3] += vector.z;
        } else {
            nn::math::MTX34MultTranslate(&world->mMtx, &parentWorld->mMtx, &vector);
        }
    } else {
        nn::math::MTX34Copy(&world->mMtx, &parentWorld->mMtx);
    }
    if ((s32)(0x200 & ~parentWorld->mFlags) != 0) {
        worldScale->x = parentWorld->mScale.x * local->mScale.x;
        worldScale->y = parentWorld->mScale.y * local->mScale.y;
        z = parentWorld->mScale.z * local->mScale.z;
    } else {
        worldScale->x = local->mScale.x;
        worldScale->y = local->mScale.y;
        z = local->mScale.z;
    }
    worldScale->z = z;
}
