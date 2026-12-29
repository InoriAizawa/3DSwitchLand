#include "Library/Effect/EffectEmitterMtx.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/Path.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Puts the emitter at the position or the matrix, moved by the effect's own offset and scaled by its scale.
void al::updateEffectEmitterMtx(al::EffectEmitter* emitter, al::EffectInfo* info, sead::Vector3f* pos, sead::Matrix34f* mtx)
{
    sead::Vector3f emitPos;
    s32 mtxTrans[3];
    sead::Matrix34f rotateMtx;
    sead::Vector3f* addOffset;
    sead::Vector3f* dstPos;
    sead::Vector3f* basePos;
    if (info->mIsExistPosOffset) {
        if (!mtx) {
            basePos = pos;
            dstPos = &emitPos;
            addOffset = &info->mPosOffset;
        } else {
            nn::math::MTX34Copy(&rotateMtx, mtx);
            rotateMtx.m[0][3] = sead::Vector3f::zero.x;
            rotateMtx.m[1][3] = sead::Vector3f::zero.y;
            rotateMtx.m[2][3] = sead::Vector3f::zero.z;
            transformVector(&emitPos, &rotateMtx, &info->mPosOffset);
            addOffset = (sead::Vector3f*)mtxTrans;
            field<f32>(mtxTrans, 0x4) = 0.0f;
            field<f32>(mtxTrans, 0x8) = 0.0f;
            field<s32>(mtxTrans, 0x0) = bits(mtx->m[0][3]);
            field<s32>(mtxTrans, 0x4) = bits(mtx->m[1][3]);
            field<s32>(mtxTrans, 0x8) = bits(mtx->m[2][3]);
            dstPos = &emitPos;
            basePos = dstPos;
        }
        dstPos->setAdd(*basePos, *addOffset);
        f32 scale3 = info->mScale;
        nw::eft::EmitterSet* emitterSet3 = emitter->mHandle->mEmitterSet;
        copyMatrix(&emitterSet3->mMatrixRT, &sIdentityMatrix34);
        emitterSet3->mMatrixRT.m[0][3] = emitPos.x;
        emitterSet3->mMatrixRT.m[1][3] = emitPos.y;
        emitterSet3->mMatrixRT.m[2][3] = emitPos.z;
        copyMatrix(&emitterSet3->mMatrixSRT, &emitterSet3->mMatrixRT);
        emitterSet3->mMatrixSRT.m[0][0] *= scale3;
        emitterSet3->mMatrixSRT.m[1][1] *= scale3;
        emitterSet3->mMatrixSRT.m[2][2] *= scale3;
        emitterSet3->mMatrixScale.x = scale3;
        emitterSet3->mMatrixScale.y = scale3;
        emitterSet3->mMatrixScale.z = scale3;
        emitterSet3->mParticleScale.x = emitterSet3->mOwnParticleScale.x * scale3;
        emitterSet3->mParticleScale.y = emitterSet3->mOwnParticleScale.y * scale3;
        return;
    }
    if (!mtx) {
        f32 scale = info->mScale;
        nw::eft::EmitterSet* emitterSet = emitter->mHandle->mEmitterSet;
        copyMatrix(&emitterSet->mMatrixRT, &sIdentityMatrix34);
        emitterSet->mMatrixRT.m[0][3] = pos->x;
        emitterSet->mMatrixRT.m[1][3] = pos->y;
        emitterSet->mMatrixRT.m[2][3] = pos->z;
        copyMatrix(&emitterSet->mMatrixSRT, &emitterSet->mMatrixRT);
        emitterSet->mMatrixSRT.m[0][0] *= scale;
        emitterSet->mMatrixSRT.m[1][1] *= scale;
        emitterSet->mMatrixSRT.m[2][2] *= scale;
        emitterSet->mMatrixScale.x = scale;
        emitterSet->mMatrixScale.y = scale;
        emitterSet->mMatrixScale.z = scale;
        emitterSet->mParticleScale.x = emitterSet->mOwnParticleScale.x * scale;
        emitterSet->mParticleScale.y = emitterSet->mOwnParticleScale.y * scale;
        return;
    }
    f32 scale2 = info->mScale;
    f32 transX = mtx->m[0][3];
    nw::eft::EmitterSet* emitterSet2 = emitter->mHandle->mEmitterSet;
    f32 transY = mtx->m[1][3];
    f32 transZ = mtx->m[2][3];
    copyMatrix(&emitterSet2->mMatrixRT, &sIdentityMatrix34);
    emitterSet2->mMatrixRT.m[0][3] = transX;
    emitterSet2->mMatrixRT.m[1][3] = transY;
    emitterSet2->mMatrixRT.m[2][3] = transZ;
    copyMatrix(&emitterSet2->mMatrixSRT, &emitterSet2->mMatrixRT);
    emitterSet2->mMatrixSRT.m[0][0] *= scale2;
    emitterSet2->mMatrixSRT.m[1][1] *= scale2;
    emitterSet2->mMatrixSRT.m[2][2] *= scale2;
    emitterSet2->mMatrixScale.x = scale2;
    emitterSet2->mMatrixScale.y = scale2;
    emitterSet2->mMatrixScale.z = scale2;
    emitterSet2->mParticleScale.x = emitterSet2->mOwnParticleScale.x * scale2;
    emitterSet2->mParticleScale.y = emitterSet2->mOwnParticleScale.y * scale2;
}

void func_002D3A38()
{

}
