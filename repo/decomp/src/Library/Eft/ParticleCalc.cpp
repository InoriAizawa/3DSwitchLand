#include "Library/Eft/ParticleCalc.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterComplexCalc.hpp"
#include "Library/Eft/EmitterVolume.hpp"
#include "Library/Eft/ParticleFunctions.hpp"
#include "Library/Eft/PtclStripeCtor.hpp"
#include "Library/Eft/S_0042487C.hpp"
#include "Library/Eft/S_0042487C_8.hpp"
#include "Library/Eft/S_0042487C_8_20.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nn/SinCosSample.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/FieldRandomData.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Sead/TickSpan.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

// Starts all effects again that use one of the given emitters, or ends them.
void nw::eft::System::recreateEmitterSets(nw::eft::EmitterData** emitters, s32 emitterNum, s32 resourceId, s32 emitterSetId, bool isKillOnly)
{
    s32 maxEmitterNum = mMaxEmitterNum;
    if (maxEmitterNum > 0) {
        do {
            maxEmitterNum--;
        } while (maxEmitterNum != 0);
    }
    for (s32 i = 0; mMaxEmitterSetNum > i; i++) {
        s32 usesEmitter = 0;
        nw::eft::EmitterSet* emitterSet = &mEmitterSets[i];
        s32 groupId = usesEmitter;
        s32 createdEmitterNum = emitterSet->mCreatedEmitterNum;
        s32 index = usesEmitter;
        if (createdEmitterNum > 0) {
            do {
                nw::eft::EmitterInstance* emitter = emitterSet->mEmitters[index];
                if (emitter->mCalc && emitter->mCreateId == emitterSet->mId) {
                    s32 j = 0;
                    if (emitterNum > 0) {
                        nw::eft::EmitterData* data = emitter->mData;
                        while (data != emitters[j]) {
                            j++;
                            if (emitterNum <= j) goto L30;
                        }
                        usesEmitter = 1;
                        groupId = (u8)emitter->mGroupId;
                    }
                }
            L30:;
                index++;
            } while (createdEmitterNum > index);
            if (usesEmitter != 0) {
                if (!isKillOnly) {
                    recreateEmitterSet(emitterSet, resourceId, emitterSetId, groupId);
                } else {
                    emitterSet->kill();
                }
            }
        }
    }
}

void nw::eft::calcColorAnim(nw::eft::EmitterData* data, nw::eft::PtclInstance* particle)
{
    sead::Color4f* color;
    f32 r;
    f32 g;
    f32 b;
    if ((s32)(data->mFlags & 1) == 0) {
        s32 life = particle->mLife;
        s32 cycleLength = life / data->mColorRepeatNum;
        s32 age = particle->mAge;
        if (cycleLength == 0) cycleLength = life;
        s32 cycleFrame = (age - 1) % cycleLength;
        s32 v3 = (s32)(((s64)0x51EB851F * (data->mColorStartPercent * cycleLength)) >> 32);
        s32 startFrame = (v3 >> 5) - (v3 >> 0x1F);
        if (cycleFrame < startFrame) {
            color = &data->mColors[0];
        } else {
            s32 v5 = (s32)(((s64)0x51EB851F * (data->mColorPeakPercent * cycleLength)) >> 32);
            s32 peakFrame = (v5 >> 5) - (v5 >> 0x1F);
            if (cycleFrame < peakFrame) {
                f32 r3 = data->mColors[0].r;
                f32 g3 = data->mColors[0].g;
                f32 b3 = data->mColors[0].b;
                f32 peakRate = (f32)(cycleFrame - startFrame) / (f32)(peakFrame - startFrame);
                r = r3 + (data->mColors[1].r - r3) * peakRate;
                g = g3 + (data->mColors[1].g - g3) * peakRate;
                b = b3 + (data->mColors[1].b - b3) * peakRate;
                goto L59;
            }
            s32 v7 = (s32)(((s64)0x51EB851F * (data->mColorEndPercent * cycleLength)) >> 32);
            s32 endFrame = (v7 >> 5) - (v7 >> 0x1F);
            if (cycleFrame < endFrame) {
                f32 r2 = data->mColors[1].r;
                f32 g2 = data->mColors[1].g;
                f32 b2 = data->mColors[1].b;
                f32 endRate = (f32)(cycleFrame - peakFrame) / (f32)(endFrame - peakFrame);
                r = r2 + (data->mColors[2].r - r2) * endRate;
                g = g2 + (data->mColors[2].g - g2) * endRate;
                b = b2 + (data->mColors[2].b - b2) * endRate;
                goto L59;
            }
            color = &data->mColors[2];
        }
        r = color->r;
        g = color->g;
        b = color->b;
    } else {
        s32 random = particle->mRandom;
        s32 v9 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)random)) >> 32) >> 1;
        sead::Color4f* randomColor = &data->mColors[random + v9 * -3];
        r = randomColor->r;
        g = randomColor->g;
        b = randomColor->b;
    }
L59:;
    particle->mColor.r = r;
    particle->mColor.g = g;
    particle->mColor.b = b;
}

// Each of these six returns where the next field's data start.
void* nw::eft::applyFieldPosAdd(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldPosAddData* data)
{
    f32 newY = particle->mPosition.y + data->mAdd.y;
    f32 newZ = particle->mPosition.z + data->mAdd.z;
    particle->mPosition.x += data->mAdd.x;
    particle->mPosition.y = newY;
    particle->mPosition.z = newZ;
    return (u8*)data + 0xC;
}

void* nw::eft::applyFieldConvergence(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldConvergenceData* data)
{
    f32 x = particle->mPosition.x;
    f32 y = particle->mPosition.y;
    f32 z = particle->mPosition.z;
    f32 rate = data->mRate;
    f32 newZ = z + (data->mPosition.z - z) * rate;
    f32 newY = y + (data->mPosition.y - y) * rate;
    particle->mPosition.x = x + (data->mPosition.x - x) * rate;
    particle->mPosition.y = newY;
    particle->mPosition.z = newZ;
    return (u8*)data + 0x10;
}

void* nw::eft::applyFieldCollision(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldCollisionData* data)
{
    sead::Vector3f worldPosition;
    sead::Vector3f worldVelocity;
    sead::Matrix34f inverseMatrix;
    f32 y;
    f32 height = data->mHeight;
    if (data->mIsWorld == 0) {
        u16 type = data->mType;
        if (type == 0) {
            if (particle->mPosition.y < height) {
                s32 life = particle->mLife;
                particle->mPosition.y = height;
                particle->mAge = life - 1;
            }
        } else if (type == 1 && particle->mPosition.y < height) {
            f32 bounceRatio = data->mBounceRatio;
            y = particle->mVelocity.y;
            particle->mPosition.y = height;
            particle->mVelocity.y = -(y * bounceRatio);
        }
    } else {
        sead::Matrix34f* emitterMatrix = emitter->mData->mFollowsEmitter ? &emitter->mMatrixSRT : &particle->mMatrixSRT;
        transformVector(&worldPosition, emitterMatrix, &particle->mPosition);
        u16 type2 = data->mType;
        if (type2 == 0) {
            if (worldPosition.y < height) particle->mAge = particle->mLife - 1;
        } else if (type2 == 1 && worldPosition.y < height) {
            worldPosition.y = height + 0.0001f;
            rotateVector(&worldVelocity, emitterMatrix, &particle->mVelocity);
            worldVelocity.y = -(worldVelocity.y * data->mBounceRatio);
            invertMatrix(&inverseMatrix, emitterMatrix);
            transformVector(&particle->mPosition, &inverseMatrix, &worldPosition);
            rotateVector(&particle->mVelocity, &inverseMatrix, &worldVelocity);
        }
    }
    return (u8*)data + 0xC;
}

void* nw::eft::applyFieldSpin(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldSpinData* data)
{
    f32 y;
    f32 z;
    s32 rotation = data->mRotation;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)rotation >> 0x18)];
    f32 rate = (f32)(u32)(rotation & 0xFFFFFF) * 5.9604645e-8f;
    s32 axis = data->mAxis;
    f32 sin = sample->mSin + sample->mSinDelta * rate;
    f32 x3 = sample->mCos + sample->mCosDelta * rate;
    if (axis == 0) {
        y = particle->mPosition.y;
        z = particle->mPosition.z;
        particle->mPosition.y = y * x3 + z * sin;
        particle->mPosition.z = z * x3 - y * sin;
    } else if (axis == 1) {
        f32 z2 = particle->mPosition.z;
        f32 x4 = particle->mPosition.x;
        particle->mPosition.z = z2 * x3 + x4 * sin;
        particle->mPosition.x = x4 * x3 - z2 * sin;
    } else if (axis == 2) {
        f32 x5 = particle->mPosition.x;
        f32 y2 = particle->mPosition.y;
        particle->mPosition.x = x5 * x3 + y2 * sin;
        particle->mPosition.y = y2 * x3 - x5 * sin;
    }
    return (u8*)data + 0x8;
}

void* nw::eft::applyFieldMagnet(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldMagnetData* data)
{
    if ((data->mAxisFlags & 1) != 0) {
        f32 x = particle->mVelocity.x;
        particle->mVelocity.x = x + (data->mPosition.x - particle->mPosition.x - x) * data->mPower;
    }
    if ((data->mAxisFlags & 2) != 0) {
        f32 y = particle->mVelocity.y;
        particle->mVelocity.y = y + (data->mPosition.y - particle->mPosition.y - y) * data->mPower;
    }
    if ((data->mAxisFlags & 4) != 0) {
        f32 z = particle->mVelocity.z;
        particle->mVelocity.z = z + (data->mPosition.z - particle->mPosition.z - z) * data->mPower;
    }
    return (u8*)data + 0x14;
}

void* nw::eft::applyFieldRandom(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldRandomData* data)
{
    if (particle->mAge % data->mInterval == 0) {
        sead::Vector3f* sEmitterRandomVectors2 = sEmitterRandomVectors;
        u16 velocityRandomIndex = emitter->mVelocityRandomIndex;
        emitter->mVelocityRandomIndex = velocityRandomIndex + 1;
        sead::Vector3f* randomVector = &sEmitterRandomVectors2[(velocityRandomIndex & ~0xFE00)];
        f32 newY = particle->mVelocity.y + randomVector->y * data->mVelocity.y;
        f32 newZ = particle->mVelocity.z + randomVector->z * data->mVelocity.z;
        particle->mVelocity.x = particle->mVelocity.x + randomVector->x * data->mVelocity.x;
        particle->mVelocity.y = newY;
        particle->mVelocity.z = newZ;
    }
    return (u8*)data + 0x10;
}

void nw::eft::applyFluctuation(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    nw::eft::EmitterData* data = emitter->mData;
    s32 fluctuation = (s32)((u8*)data + data->mFluctuationOffset);
    f32 ratio = 1.0f - sEmitterCosineTable[(particle->mRandom * field<s32>(fluctuation, 0x8) + toInt((f32)particle->mAge * field<f32>(fluctuation, 0x4)) & 0x7F)] * field<f32>(fluctuation, 0x0);
    if ((data->mFluctuationFlags & 2) != 0) particle->mAlphaFluctuation = ratio;
    if ((data->mFluctuationFlags & 4) != 0) particle->mScaleFluctuation = ratio;
}

void nw::eft::calcTexturePattern(nw::eft::EmitterData* data, nw::eft::PtclInstance* particle)
{
    s16 patternInterval = data->mPatternInterval;
    s16 patternNum = data->mPatternNum;
    s32 age = particle->mAge;
    u8 patternColumnNum = data->mPatternColumnNum;
    u8 pattern = data->mPatterns[(patternInterval == 0 ? age * patternNum / particle->mLife : age / patternInterval) % patternNum];
    f32 offsetY = data->mPatternSize.y * (f32)(pattern / patternColumnNum);
    particle->mTextureOffset.x = data->mPatternSize.x * (f32)(pattern % patternColumnNum);
    particle->mTextureOffset.y = offsetY;
}

// Gives a new particle its speed, life, size, rotation and pattern, partly at random, and adds it to the emitter's list.
void nw::eft::initializeParticle(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 random = emitter->mRandom;
    emitter->mRandom = random * 0x41C64E6D + 0x3039;
    f32 x = emitterSet->mAddedVelocity.x;
    f32 y = emitterSet->mAddedVelocity.y;
    f32 z = emitterSet->mAddedVelocity.z;
    f32 x2 = x * emitterSet->mMatrixRT.m[0][0];
    f32 x3 = x * emitterSet->mMatrixRT.m[0][1];
    f32 x4 = x * emitterSet->mMatrixRT.m[0][2];
    f32 x5 = y * emitterSet->mMatrixRT.m[1][0];
    f32 x6 = y * emitterSet->mMatrixRT.m[1][1];
    f32 x7 = y * emitterSet->mMatrixRT.m[1][2];
    f32 x8 = z * emitterSet->mMatrixRT.m[2][0];
    f32 x9 = z * emitterSet->mMatrixRT.m[2][1];
    f32 speedRatio = 1.0f - data->mRandomSpeedRatio * emitterSet->mRandomSpeedRatio * ((f32)(u32)random * 2.3283064e-10f);
    f32 directionSpeed = data->mDirectionSpeed * emitterSet->mDirectionSpeedRatio;
    f32 x12 = z * emitterSet->mMatrixRT.m[2][2];
    f32 x13 = particle->mVelocity.x;
    f32 y2 = particle->mVelocity.y;
    f32 z2 = particle->mVelocity.z;
    if (!emitterSet->mHasDirection) {
        velocityX = (x13 + data->mDirection.x * directionSpeed) * speedRatio;
        velocityY = (y2 + data->mDirection.y * directionSpeed) * speedRatio;
        velocityZ = (z2 + data->mDirection.z * directionSpeed) * speedRatio;
    } else {
        velocityX = (x13 + emitterSet->mDirection.x * directionSpeed) * speedRatio;
        velocityY = (y2 + emitterSet->mDirection.y * directionSpeed) * speedRatio;
        velocityZ = (z2 + emitterSet->mDirection.z * directionSpeed) * speedRatio;
    }
    sead::Vector3f* sEmitterRandomVectors2 = sEmitterRandomVectors;
    u16 velocityRandomIndex = emitter->mVelocityRandomIndex;
    emitter->mVelocityRandomIndex = velocityRandomIndex + 1;
    sead::Vector3f* randomVector = &sEmitterRandomVectors2[(velocityRandomIndex & ~0xFE00)];
    f32 x17 = velocityX + randomVector->x * data->mRandomVelocity.x;
    f32 x18 = velocityY + randomVector->y * data->mRandomVelocity.y;
    f32 x19 = velocityZ + randomVector->z * data->mRandomVelocity.z;
    particle->mAge = 0;
    s32 random2 = emitter->mRandom;
    s32 v = random2 * 0x41C64E6D + 0x3039;
    emitter->mRandom = v;
    s32 particleLife = data->mParticleLife;
    particle->mRandom = random2;
    if (particleLife == 0x7FFFFFFF) {
        particle->mLife = 0x7FFFFFFF;
    } else {
        s32 randomParticleLife = data->mRandomParticleLife;
        emitter->mRandom = v * 0x41C64E6D + 0x3039;
        particle->mLife = (particleLife - (v * (randomParticleLife >> 0x1F) + (randomParticleLife * 0 + (s32)(((s64)((u64)(u32)v * (u32)randomParticleLife)) >> 32)))) * emitter->mController->mLifeRatio >> 8;
    }
    s32 random3 = emitter->mRandom;
    emitter->mRandom = random3 * 0x41C64E6D + 0x3039;
    s32 lastFrame = particle->mLife - 1;
    f32 scaleRatio = 1.0f - data->mRandomScaleRatio * ((f32)(u32)random3 * 2.3283064e-10f);
    f32 scaleX = emitterSet->mEmissionScale.x * scaleRatio;
    f32 scaleY = emitterSet->mEmissionScale.y * scaleRatio;
    if (lastFrame == 0) {
        f32 alpha = data->mAlpha;
        particle->mAlphaStartFrame = -1;
        particle->mAlphaEndFrame = 0x7FFFFFFF;
        particle->mAlphaStartVelocity = 0.0f;
        particle->mAlphaEndVelocity = 0.0f;
        particle->mAlpha = alpha;
        particle->mScaleStartFrame = -1;
        particle->mScaleEndFrame = 0x7FFFFFFF;
        particle->mScaleStartVelocity.x = sead::Vector2f::zero.x;
        particle->mScaleStartVelocity.y = sead::Vector2f::zero.y;
        particle->mScaleEndVelocity.x = sead::Vector2f::zero.x;
        particle->mScaleEndVelocity.y = sead::Vector2f::zero.y;
        f32 x23 = data->mParticleScale.y * scaleY;
        particle->mScale.x = data->mParticleScale.x * scaleX;
        particle->mScale.y = x23;
    } else {
        f32 alphaStartChange = data->mAlphaStartChange;
        s32 v3 = (s32)(((s64)0x51EB851F * (data->mScaleStartPercent * lastFrame)) >> 32);
        s32 v4 = (s32)(((s64)0x51EB851F * (data->mScaleEndPercent * lastFrame)) >> 32);
        s32 v5 = (s32)(((s64)0x51EB851F * (data->mAlphaStartPercent * lastFrame)) >> 32);
        s32 scaleStartFrame = (v3 >> 5) - (v3 >> 0x1F);
        s32 alphaStartFrame = (v5 >> 5) - (v5 >> 0x1F);
        f32 alphaEndChange = data->mAlphaEndChange;
        s32 v8 = (s32)(((s64)0x51EB851F * (data->mAlphaEndPercent * lastFrame)) >> 32);
        s32 scaleEndFrame = (v4 >> 5) - (v4 >> 0x1F);
        s32 alphaEndFrame = (v8 >> 5) - (v8 >> 0x1F);
        f32 scaleStartRate = 1.0f / (f32)scaleStartFrame;
        f32 x25 = data->mScaleStartChange.x;
        f32 x26 = data->mParticleScale.x;
        f32 y3 = data->mParticleScale.y;
        f32 x27 = data->mScaleEndChange.x;
        f32 y4 = data->mScaleEndChange.y;
        f32 scaleEndRate = 1.0f / (f32)(lastFrame - scaleEndFrame);
        f32 scaleStartVelocityY = data->mScaleStartChange.y * (scaleStartRate * scaleY);
        f32 alpha2 = data->mAlpha;
        particle->mScaleEndFrame = scaleEndFrame;
        f32 alphaStartVelocity = alphaStartChange / (f32)alphaStartFrame;
        particle->mScaleStartFrame = scaleStartFrame;
        particle->mAlphaStartFrame = alphaStartFrame;
        particle->mAlphaEndFrame = alphaEndFrame;
        f32 scaleStartVelocityX = x25 * (scaleStartRate * scaleX);
        particle->mAlpha = alpha2 - alphaStartVelocity;
        particle->mScale.x = (x26 - scaleStartVelocityX) * scaleX;
        particle->mScale.y = (y3 - scaleStartVelocityY) * scaleY;
        particle->mScaleStartVelocity.x = scaleStartVelocityX;
        particle->mScaleStartVelocity.y = scaleStartVelocityY;
        particle->mScaleEndVelocity.x = x27 * (scaleEndRate * scaleX);
        particle->mScaleEndVelocity.y = y4 * (scaleEndRate * scaleY);
        particle->mAlphaStartVelocity = alphaStartVelocity;
        particle->mAlphaEndVelocity = alphaEndChange / (f32)(lastFrame - alphaEndFrame);
    }
    s32 random4 = emitter->mRandom;
    s32 v11 = random4 * 0x41C64E6D + 0x3039;
    emitter->mRandom = v11;
    particle->mRotation[0] = ((u32)random4 >> 0x18) * data->mRandomParticleRotation[0] + data->mParticleRotation[0];
    s32 v12 = v11 * 0x41C64E6D + 0x3039;
    emitter->mRandom = v12;
    particle->mRotation[1] = ((u32)v11 >> 0x18) * data->mRandomParticleRotation[1] + data->mParticleRotation[1];
    s32 v13 = v12 * 0x41C64E6D + 0x3039;
    emitter->mRandom = v13;
    particle->mRotation[2] = ((u32)v12 >> 0x18) * data->mRandomParticleRotation[2] + data->mParticleRotation[2];
    s32 v14 = v13 * 0x41C64E6D + 0x3039;
    emitter->mRandom = v14;
    particle->mAngularVelocity[0] = ((u32)v13 >> 0x18) * data->mRandomAngularVelocity[0] + data->mAngularVelocity[0];
    s32 v15 = v14 * 0x41C64E6D + 0x3039;
    emitter->mRandom = v15;
    particle->mAngularVelocity[1] = ((u32)v14 >> 0x18) * data->mRandomAngularVelocity[1] + data->mAngularVelocity[1];
    emitter->mRandom = v15 * 0x41C64E6D + 0x3039;
    bool followsEmitter = data->mFollowsEmitter;
    particle->mAngularVelocity[2] = ((u32)v15 >> 0x18) * data->mRandomAngularVelocity[2] + data->mAngularVelocity[2];
    if (!followsEmitter) {
        al::multMtx(&particle->mMatrixRT, emitterSet->mMatrixRT, data->mMatrixRT);
        al::multMtx(&particle->mMatrixSRT, emitterSet->mMatrixSRT, data->mMatrixSRT);
    }
    u16 randomPatternNum = data->mRandomPatternNum;
    if (randomPatternNum > 1) {
        s32 random5 = emitter->mRandom;
        emitter->mRandom = random5 * 0x41C64E6D + 0x3039;
        s32 pattern = random5 * (randomPatternNum >> 0x1F) + (randomPatternNum * 0 + (s32)(((s64)((u64)(u32)random5 * (u32)randomPatternNum)) >> 32));
        u8 patternColumnNum = data->mPatternColumnNum;
        f32 y5 = data->mPatternSize.y;
        f32 x40 = data->mPatternSize.x;
        particle->mTextureScale.x = x40;
        particle->mTextureScale.y = y5;
        particle->mTextureOffset.x = x40 * (f32)(pattern % patternColumnNum);
        particle->mTextureOffset.y = y5 * (f32)(pattern / patternColumnNum);
    } else {
        f32 x41 = data->mPatternSize.x;
        f32 y6 = data->mPatternSize.y;
        particle->mTextureOffset.x = 0.0f;
        particle->mTextureOffset.y = 0.0f;
        particle->mTextureScale.x = x41;
        particle->mTextureScale.y = y6;
    }
    particle->mVelocity.x = x2 + x5 + x8 + x17;
    particle->mVelocity.y = x3 + x6 + x9 + x18;
    particle->mVelocity.z = x4 + x7 + x12 + x19;
    nw::eft::PtclInstance* particles = emitter->mParticles;
    if (!particles) {
        emitter->mParticles = particle;
        particle->mNext = NULL;
    } else {
        particles->mPrev = particle;
        emitter->mParticles = particle;
        particle->mNext = particles;
    }
    particle->mPrev = NULL;
}

nw::eft::PtclInstance* nw::eft::System::allocParticle()
{
    s32 i = 0;
    nw::eft::PtclInstance* particles = mParticles;
    s32 particleNumMask = mParticleNumMask;
    do {
        s32 index = mLastParticleIndex + 1 & particleNumMask;
        mLastParticleIndex = index;
        if (!particles[index].mData) {
            mCreatedParticleNum++;
            s32 lastParticleIndex = mLastParticleIndex;
            return &particles[lastParticleIndex];
        }
        i++;
    } while (mMaxParticleNum > i);
    warn("\203\160\201\133\203\145\203\102\203\116\203\213\202\252\214\315\212\211\202\265\202\334\202\265\202\275\n" /* パーティクルが枯渇しました
 */);
    return NULL;
}

u32* nw::eft::Renderer::useParticleShader(u32* command)
{
    u32* next;
    if (mShaderType == 1) {
        next = command;
    } else {
        mShaderType = 1;
        memcpy(command, (void*)mParticleCommand, mParticleCommandNum << 2);
        s32 particleCommandNum = mParticleCommandNum;
        sEmitterLastCombinerType = 0x1C;
        next = &command[particleCommandNum];
        sEmitterLastBlendType = 4;
        sEmitterLastDepthTestType = 0;
        sEmitterLastTexture = NULL;
    }
    return next;
}

void nw::eft::System::warn(const char* message)
{
    sead::TickSpan tickSpan;
    if (data_00424884 <= 0) {
        sead::TickTime tickTime;
        s32 tickHigh = mLastWarnTime.mTickHigh;
        calcTickSpan(&tickSpan, tickHigh, tickTime.mTickLow, tickTime.mTickHigh, mLastWarnTime.mTickLow, tickHigh);
        u32 spanLow = tickSpan.mSpanLow;
        s32 spanHigh = tickSpan.mSpanHigh;
        s32 sTickFrequencyLow2 = sTickFrequencyLow;
        s32 sTickFrequencyHigh2 = sTickFrequencyHigh;
        s32 secondsHigh = (s32)((join(spanLow, spanHigh) / join(sTickFrequencyLow2, sTickFrequencyHigh2)) >> 32);
        s32 seconds = (s32)(join(spanLow, spanHigh) / join(sTickFrequencyLow2, sTickFrequencyHigh2));
        if (-secondsHigh - ((2 >= (u32)seconds) ^ 1) < 0) mLastWarnTime = tickTime;
    } else {
        S_0042487C* slotNode = data_00424880;
        for (;;) {
            S_0042487C* nextNode = slotNode->unk4;
            if ((s32)slotNode == (s32)&sWarningSlots) break;
            S_0042487C_8_20* callback = slotNode->unk8->unk20;
            if (callback) vcall<void>(callback, 0x0, (s32)message);
            slotNode = nextNode;
        }
    }
}

void nw::eft::System::killEmitter(nw::eft::EmitterInstance* emitter)
{
    nw::eft::PtclInstance* particle = emitter->mParticles;
    while (particle) {
        nw::eft::PtclStripe* stripe = particle->mStripe;
        particle->mData = NULL;
        if (stripe) {
            s32 groupId = stripe->mGroupId;
            field<s32>(stripe, (0x2610 | 0x2610 >> 0xB)) = 0;
            s32 stripeGroupEntry = (s32)((u8*)this + groupId * 4);
            if ((u32)field<s32>(stripeGroupEntry, 0x428) != (u32)(s32)stripe) {
                nw::eft::PtclStripe* next = stripe->mNext;
                if (next) next->mPrev = stripe->mPrev;
                stripe->mPrev->mNext = stripe->mNext;
            } else {
                nw::eft::PtclStripe* next2 = stripe->mNext;
                field<s32>(stripeGroupEntry, 0x428) = (s32)next2;
                if (next2) next2->mPrev = NULL;
            }
        }
        particle = particle->mNext;
    }
    nw::eft::PtclInstance* child = emitter->mChildren;
    while (child) {
        child->mData = NULL;
        child = child->mNext;
    }
    emitter->mCalc = NULL;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    emitterSet->mEmitterNum--;
    emitter->mCreateId = -1;
    if (emitter->mEmitterSet->mEmitterNum == 0) mCreatedEmitterSetNum--;
    mFreeEmitterNum++;
    s32 groupEntry = (s32)((u8*)this + emitter->mGroupId * 4);
    nw::eft::EmitterInstance* next3 = emitter->mNext;
    if ((u32)field<s32>(groupEntry, 0x1C) != (u32)(s32)emitter) {
        if (next3) next3->mPrev = emitter->mPrev;
        emitter->mPrev->mNext = emitter->mNext;
        return;
    }
    field<s32>(groupEntry, 0x1C) = (s32)next3;
    if (next3) next3->mPrev = NULL;
}
