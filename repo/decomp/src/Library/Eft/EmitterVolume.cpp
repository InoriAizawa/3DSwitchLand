#include "Library/Eft/EmitterVolume.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterComplexCalc.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/Eft/ParticleFunctions.hpp"
#include "Library/Nn/SinCosSample.hpp"
#include "Library/Nw/EmitterController.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/Path.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::eft::emitPoint(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                s32 zeroX = bits(sead::Vector3f::zero.x);
                s32 zeroY = bits(sead::Vector3f::zero.y);
                particle->mCreatedEmitterNum = bits(sead::Vector3f::zero.z);
                particle->mMatrixSRT.m[2][1] = 0.0f;
                particle->mSystem = (nw::eft::System*)zeroX;
                particle->mEmitterNum = zeroY;
                u16 positionRandomIndex = emitter->mPositionRandomIndex;
                sead::Vector3f* directions = sEmitterRandomDirections;
                emitter->mPositionRandomIndex = positionRandomIndex + 1;
                sead::Vector3f* direction = &directions[(positionRandomIndex & ~0xFE00)];
                f32 velocityY = direction->y * outwardSpeed;
                f32 velocityZ = direction->z * outwardSpeed;
                (f32&)particle->mEmitters[2] = direction->x * outwardSpeed;
                (f32&)particle->mEmitters[3] = velocityY;
                (f32&)particle->mEmitters[4] = velocityZ;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

void nw::eft::emitCircle(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                s32 random = emitter->mRandom;
                particle->mMatrixSRT.m[2][1] = 0.0f;
                emitter->mRandom = random * 0x41C64E6D + 0x3039;
                s32 randomAngle = (u32)random % (u32)data->mSweepAngle;
                s32 sweepStart = data->mSweepStart;
                (f32&)particle->mEmitterNum = 0.0f;
                (f32&)particle->mEmitters[3] = 0.0f;
                nn::math::SinCosSample* sample = &sSinCosTable[((u32)(sweepStart + randomAngle) >> 0x18)];
                f32 rate = (f32)(u32)(sweepStart + randomAngle & 0xFFFFFF) * 5.9604645e-8f;
                f32 angleSin = sample->mSin + sample->mSinDelta * rate;
                f32 angleCos = sample->mCos + sample->mCosDelta * rate;
                (f32&)particle->mSystem = angleSin * radiusX;
                (f32&)particle->mCreatedEmitterNum = angleCos * radiusZ;
                (f32&)particle->mEmitters[2] = angleSin * outwardSpeed;
                (f32&)particle->mEmitters[4] = angleCos * outwardSpeed;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

void nw::eft::emitSphere(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 radiusY = data->mVolumeSize.y * emitterSet->mVolumeScale.y;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        emitterSet = (nw::eft::EmitterSet*)emitter;
        nw::eft::EmitterController* randomState = &emitterSet->mControllers[3];
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                s32 random = randomState->mIntervalRatio;
                particle->mMatrixSRT.m[2][1] = 0.0f;
                s32 nextRandom = random * 0x41C64E6D + 0x3039;
                randomState->mIntervalRatio = nextRandom;
                s32 yaw = data->mSweepStart + (u32)random % (u32)data->mSweepAngle;
                s32 pitch = ((u32)nextRandom >> 1) + (s32)(s32)0xC0000001;
                randomState->mIntervalRatio = nextRandom * 0x41C64E6D + 0x3039;
                nn::math::SinCosSample* pitchSample = &sSinCosTable[((u32)pitch >> 0x18)];
                nn::math::SinCosSample* yawSample = &sSinCosTable[((u32)yaw >> 0x18)];
                f32 yawRate = (f32)(u32)(yaw & 0xFFFFFF) * 5.9604645e-8f;
                f32 pitchRate = (f32)(u32)(pitch & 0xFFFFFF) * 5.9604645e-8f;
                f32 pitchCos = pitchSample->mCos + pitchSample->mCosDelta * pitchRate;
                f32 directionX = (yawSample->mSin + yawSample->mSinDelta * yawRate) * pitchCos;
                f32 directionZ = (yawSample->mCos + yawSample->mCosDelta * yawRate) * pitchCos;
                f32 directionY = -(pitchSample->mSin + pitchSample->mSinDelta * pitchRate);
                (f32&)particle->mEmitters[2] = directionX * outwardSpeed;
                (f32&)particle->mEmitters[3] = directionY * outwardSpeed;
                (f32&)particle->mEmitters[4] = directionZ * outwardSpeed;
                (f32&)particle->mSystem = directionX * radiusX;
                (f32&)particle->mEmitterNum = directionY * radiusY;
                (f32&)particle->mCreatedEmitterNum = directionZ * radiusZ;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

// (The game leaves the direction of one that starts right at the center unset; it is 0 here.)
void nw::eft::emitFillBox(nw::eft::EmitterInstance* emitter)
{
    f32 directionX = 0.0f;
    f32 directionY = 0.0f;
    f32 directionZ = 0.0f;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 sizeX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 sizeY = data->mVolumeSize.y * emitterSet->mVolumeScale.y;
        f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                s32 randomX = emitter->mRandom;
                particle->mMatrixSRT.m[2][1] = 0.0f;
                s32 randomY = randomX * 0x41C64E6D + 0x3039;
                s32 randomZ = randomY * 0x41C64E6D + 0x3039;
                f32 posX = ((f32)(u32)randomX * 2.3283064e-10f * 2.0f - 1.0f) * sizeX;
                emitter->mRandom = randomZ * 0x41C64E6D + 0x3039;
                (f32&)particle->mSystem = posX;
                f32 posZ = ((f32)(u32)randomZ * 2.3283064e-10f * 2.0f - 1.0f) * sizeZ;
                (f32&)particle->mEmitterNum = ((f32)(u32)randomY * 2.3283064e-10f * 2.0f - 1.0f) * sizeY;
                (f32&)particle->mCreatedEmitterNum = posZ;
                f32 posY = flt(particle->mEmitterNum);
                f32 length = __builtin_sqrtf(posX * posX + posY * posY + posZ * posZ);
                if (length > 0.0f) {
                    f32 inverseLength = 1.0f / length;
                    directionY = posY * inverseLength;
                    directionZ = flt(particle->mCreatedEmitterNum) * inverseLength;
                    directionX = posX * inverseLength;
                }
                (f32&)particle->mEmitters[2] = directionX * outwardSpeed;
                (f32&)particle->mEmitters[3] = directionY * outwardSpeed;
                (f32&)particle->mEmitters[4] = directionZ * outwardSpeed;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

void nw::eft::emitCylinder(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 sizeY = data->mVolumeSize.y * emitterSet->mVolumeScale.y;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        emitterSet = (nw::eft::EmitterSet*)emitter;
        s32 sweepStart = data->mSweepStart;
        nw::eft::EmitterController* randomState = &emitterSet->mControllers[3];
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                s32 random = randomState->mIntervalRatio;
                particle->mMatrixSRT.m[2][1] = 0.0f;
                randomState->mIntervalRatio = random * 0x41C64E6D + 0x3039;
                s32 angle = (u32)random % (u32)data->mSweepAngle + sweepStart;
                nn::math::SinCosSample* sample = &sSinCosTable[((u32)angle >> 0x18)];
                sead::Vector3f* vectors = sEmitterRandomVectors;
                u16 randomIndex = field<u16>(randomState, 0x0);
                (f32&)particle->mEmitters[3] = 0.0f;
                f32 baseSin = sample->mSin;
                f32 sinDelta = sample->mSinDelta;
                f32 cosDelta = sample->mCosDelta;
                f32 rate = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                f32 baseCos = sample->mCos;
                field<u16>(randomState, 0x0) = randomIndex + 1;
                f32 angleSin = baseSin + sinDelta * rate;
                f32 angleCos = baseCos + cosDelta * rate;
                f32 posY = vectors[(randomIndex & ~0xFE00)].y * sizeY;
                (f32&)particle->mSystem = angleSin * radiusX;
                (f32&)particle->mCreatedEmitterNum = angleCos * radiusZ;
                (f32&)particle->mEmitterNum = posY;
                (f32&)particle->mEmitters[2] = angleSin * outwardSpeed;
                (f32&)particle->mEmitters[4] = angleCos * outwardSpeed;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

// (The game leaves the direction of one that starts right at the center unset; it is 0 here.)
void nw::eft::emitRectangle(nw::eft::EmitterInstance* emitter)
{
    f32 directionX = 0.0f;
    f32 directionZ = 0.0f;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 sizeX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                particle->mMatrixSRT.m[2][1] = 0.0f;
                s32 axisRandom = emitter->mRandom;
                s32 sideRandom = axisRandom * 0x41C64E6D + 0x3039;
                emitter->mRandom = sideRandom * 0x41C64E6D + 0x3039;
                u16 velocityRandomIndex = emitter->mVelocityRandomIndex;
                sead::Vector3f* vectors = sEmitterRandomVectors;
                emitter->mVelocityRandomIndex = velocityRandomIndex + 1;
                sead::Vector3f* randomVector = &vectors[(velocityRandomIndex & ~0xFE00)];
                if ((u32)axisRandom >= 0x7FFFFFFF) {
                    f32 edgeZ = randomVector->z * sizeZ;
                    if ((u32)sideRandom >= 0x7FFFFFFF) {
                        (f32&)particle->mSystem = -sizeX;
                        (f32&)particle->mEmitterNum = 0.0f;
                    }
                    (f32&)particle->mCreatedEmitterNum = edgeZ;
                    if ((u32)sideRandom < 0x7FFFFFFF) {
                        (f32&)particle->mSystem = sizeX;
                        (f32&)particle->mEmitterNum = 0.0f;
                    }
                } else {
                    f32 edgeX = randomVector->x * sizeX;
                    if ((u32)sideRandom < 0x7FFFFFFF) {
                        (f32&)particle->mCreatedEmitterNum = sizeZ;
                    } else {
                        (f32&)particle->mCreatedEmitterNum = -sizeZ;
                    }
                    (f32&)particle->mEmitterNum = 0.0f;
                    (f32&)particle->mSystem = edgeX;
                }
                f32 posX = flt((s32)particle->mSystem);
                f32 posZ = flt(particle->mCreatedEmitterNum);
                f32 length = __builtin_sqrtf(posX * posX + 0.0f * 0.0f + posZ * posZ);
                if (length > 0.0f) {
                    f32 inverseLength = 1.0f / length;
                    directionZ = posZ * inverseLength;
                    directionX = posX * inverseLength;
                }
                (f32&)particle->mEmitters[2] = directionX * outwardSpeed;
                (f32&)particle->mEmitters[4] = directionZ * outwardSpeed;
                (f32&)particle->mEmitters[3] = 0.0f;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

u32* nw::eft::writeChildRotateX(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child)
{
    s32 angleX = child->mRotation[0] + child->mAngularVelocity[0];
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    child->mRotation[0] = angleX;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleX >> 0x18)];
    f32 rate = (f32)(u32)(angleX & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinX = sample->mSin + sample->mSinDelta * rate;
    f32 cosX = sample->mCos + sample->mCosDelta * rate;
    f32 green = child->mColor.g * emitterSet->mColor.g;
    f32 blue = child->mColor.b * emitterSet->mColor.b;
    (f32&)*command = child->mColor.r * emitterSet->mColor.r;
    command[1] = 0;
    command[2] = 0;
    command[3] = 0x3F800000;
    (f32&)command[6] = cosX;
    (f32&)command[4] = green;
    (f32&)command[5] = -sinX;
    command[7] = 0;
    (f32&)command[8] = blue;
    (f32&)command[9] = cosX;
    (f32&)command[10] = sinX;
    command[11] = 0;
    return &command[12];
}

u32* nw::eft::writeChildRotateY(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child)
{
    s32 angleY = child->mRotation[1] + child->mAngularVelocity[1];
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    child->mRotation[1] = angleY;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleY >> 0x18)];
    f32 setGreen = emitterSet->mColor.g;
    f32 rate = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinY = sample->mSin + sample->mSinDelta * rate;
    f32 cosY = sample->mCos + sample->mCosDelta * rate;
    f32 green = child->mColor.g;
    f32 blue = child->mColor.b;
    f32 setBlue = emitterSet->mColor.b;
    (f32&)*command = child->mColor.r * emitterSet->mColor.r;
    (f32&)command[1] = sinY;
    command[2] = 0;
    (f32&)command[3] = cosY;
    (f32&)command[4] = green * setGreen;
    command[5] = 0;
    command[6] = 0x3F800000;
    command[7] = 0;
    (f32&)command[8] = blue * setBlue;
    (f32&)command[9] = cosY;
    command[10] = 0;
    (f32&)command[11] = -sinY;
    return &command[12];
}

u32* nw::eft::writeChildRotateZ(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child)
{
    s32 angleZ = child->mRotation[2] + child->mAngularVelocity[2];
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    child->mRotation[2] = angleZ;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleZ >> 0x18)];
    f32 rate = (f32)(u32)(angleZ & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinZ = sample->mSin + sample->mSinDelta * rate;
    f32 cosZ = sample->mCos + sample->mCosDelta * rate;
    f32 green = child->mColor.g * emitterSet->mColor.g;
    f32 blue = child->mColor.b * emitterSet->mColor.b;
    (f32&)*command = child->mColor.r * emitterSet->mColor.r;
    command[1] = 0;
    (f32&)command[2] = -sinZ;
    (f32&)command[3] = cosZ;
    (f32&)command[4] = green;
    command[5] = 0;
    (f32&)command[8] = blue;
    (f32&)command[6] = cosZ;
    (f32&)command[7] = sinZ;
    command[10] = 0;
    command[9] = 0x3F800000;
    command[11] = 0;
    return &command[12];
}

void nw::eft::emitFillCircle(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                s32 random = emitter->mRandom;
                particle->mMatrixSRT.m[2][1] = 0.0f;
                s32 radiusRandom = random * 0x41C64E6D + 0x3039;
                emitter->mRandom = radiusRandom;
                s32 angle = data->mSweepStart + (u32)random % (u32)data->mSweepAngle;
                (f32&)particle->mEmitterNum = 0.0f;
                (f32&)particle->mEmitters[3] = 0.0f;
                nn::math::SinCosSample* sample = &sSinCosTable[((u32)angle >> 0x18)];
                f32 baseCos = sample->mCos;
                f32 cosDelta = sample->mCosDelta;
                f32 sinDelta = sample->mSinDelta;
                f32 radiusRate = (f32)(u32)radiusRandom * 2.3283064e-10f;
                f32 rate = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                f32 baseSin = sample->mSin;
                emitter->mRandom = radiusRandom * 0x41C64E6D + 0x3039;
                f32 angleCos = baseCos + cosDelta * rate;
                f32 angleSin = baseSin + sinDelta * rate;
                (f32&)particle->mEmitters[2] = angleSin * outwardSpeed;
                (f32&)particle->mEmitters[4] = angleCos * outwardSpeed;
                (f32&)particle->mSystem = angleSin * radiusRate * radiusX;
                (f32&)particle->mCreatedEmitterNum = angleCos * radiusRate * radiusZ;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

void nw::eft::emitFillSphere(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 radiusY = data->mVolumeSize.y * emitterSet->mVolumeScale.y;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        emitterSet = (nw::eft::EmitterSet*)data->mSweepStart;
        nw::eft::EmitterSet* sweepStart = emitterSet;
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                s32 random = emitter->mRandom;
                particle->mMatrixSRT.m[2][1] = 0.0f;
                s32 pitchRandom = random * 0x41C64E6D + 0x3039;
                emitter->mRandom = pitchRandom;
                s32 pitch = ((u32)pitchRandom >> 1) + (s32)(s32)0xC0000001;
                s32 yaw = (s32)((u8*)sweepStart + (u32)random % (u32)data->mSweepAngle);
                nn::math::SinCosSample* yawSample = &sSinCosTable[((u32)yaw >> 0x18)];
                nn::math::SinCosSample* pitchSample = &sSinCosTable[((u32)pitch >> 0x18)];
                s32 radiusRandom = pitchRandom * 0x41C64E6D + 0x3039;
                emitter->mRandom = radiusRandom;
                f32 yawRate = (f32)(u32)(yaw & 0xFFFFFF) * 5.9604645e-8f;
                f32 pitchRate = (f32)(u32)(pitch & 0xFFFFFF) * 5.9604645e-8f;
                f32 pitchCos = pitchSample->mCos + pitchSample->mCosDelta * pitchRate;
                f32 yawCos = yawSample->mCos + yawSample->mCosDelta * yawRate;
                f32 pitchSin = pitchSample->mSin + pitchSample->mSinDelta * pitchRate;
                f32 radiusRate = (f32)(u32)radiusRandom * 2.3283064e-10f;
                f32 directionX = (yawSample->mSin + yawSample->mSinDelta * yawRate) * pitchCos;
                emitter->mRandom = radiusRandom * 0x41C64E6D + 0x3039;
                (f32&)particle->mSystem = directionX * (radiusRate * radiusX);
                (f32&)particle->mEmitterNum = -pitchSin * (radiusRate * radiusY);
                (f32&)particle->mCreatedEmitterNum = yawCos * pitchCos * (radiusRate * radiusZ);
                (f32&)particle->mEmitters[2] = directionX * outwardSpeed;
                (f32&)particle->mEmitters[3] = -pitchSin * outwardSpeed;
                (f32&)particle->mEmitters[4] = yawCos * pitchCos * outwardSpeed;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

u32* nw::eft::writeChildRotateXYZ(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child)
{
    s32 angleZ = child->mRotation[2] + child->mAngularVelocity[2];
    s32 angleX = child->mRotation[0] + child->mAngularVelocity[0];
    s32 angleY = child->mRotation[1] + child->mAngularVelocity[1];
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    child->mRotation[0] = angleX;
    child->mRotation[1] = angleY;
    child->mRotation[2] = angleZ;
    nn::math::SinCosSample* sampleX = &sSinCosTable[((u32)angleX >> 0x18)];
    f32 rateX = (f32)(u32)(angleX & 0xFFFFFF) * 5.9604645e-8f;
    nn::math::SinCosSample* sampleY = &sSinCosTable[((u32)angleY >> 0x18)];
    f32 sinX = sampleX->mSin + sampleX->mSinDelta * rateX;
    f32 cosX = sampleX->mCos + sampleX->mCosDelta * rateX;
    s32 newAngleZ = child->mRotation[2];
    f32 green = child->mColor.g * emitterSet->mColor.g;
    f32 blue = child->mColor.b * emitterSet->mColor.b;
    nn::math::SinCosSample* sampleZ = &sSinCosTable[((u32)newAngleZ >> 0x18)];
    f32 rateY = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinY = sampleY->mSin + sampleY->mSinDelta * rateY;
    f32 cosY = sampleY->mCos + sampleY->mCosDelta * rateY;
    f32 rateZ = (f32)(u32)(newAngleZ & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinZ = sampleZ->mSin + sampleZ->mSinDelta * rateZ;
    f32 cosZ = sampleZ->mCos + sampleZ->mCosDelta * rateZ;
    (f32&)*command = child->mColor.r * emitterSet->mColor.r;
    (f32&)command[1] = sinX * sinZ + cosX * cosZ * sinY;
    (f32&)command[2] = sinX * sinY * cosZ - cosX * sinZ;
    (f32&)command[5] = sinY * (cosX * sinZ) - sinX * cosZ;
    (f32&)command[6] = cosX * cosZ + sinX * sinY * sinZ;
    (f32&)command[7] = cosY * sinZ;
    (f32&)command[8] = blue;
    (f32&)command[9] = cosX * cosY;
    (f32&)command[10] = sinX * cosY;
    (f32&)command[11] = -sinY;
    (f32&)command[3] = cosY * cosZ;
    (f32&)command[4] = green;
    return &command[12];
}

void nw::eft::emitFillCylinder(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 sizeY = data->mVolumeSize.y * emitterSet->mVolumeScale.y;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        emitterSet = (nw::eft::EmitterSet*)emitter;
        s32 sweepStart = data->mSweepStart;
        nw::eft::EmitterController* randomState = &emitterSet->mControllers[3];
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                s32 random = randomState->mIntervalRatio;
                particle->mMatrixSRT.m[2][1] = 0.0f;
                s32 radiusRandom = random * 0x41C64E6D + 0x3039;
                randomState->mIntervalRatio = radiusRandom;
                s32 angle = (u32)random % (u32)data->mSweepAngle + sweepStart;
                (f32&)particle->mEmitters[3] = 0.0f;
                nn::math::SinCosSample* sample = &sSinCosTable[((u32)angle >> 0x18)];
                f32 cosDelta = sample->mCosDelta;
                f32 baseSin = sample->mSin;
                f32 sinDelta = sample->mSinDelta;
                f32 radiusRate = (f32)(u32)radiusRandom * 2.3283064e-10f;
                f32 rate = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                f32 baseCos = sample->mCos;
                randomState->mIntervalRatio = radiusRandom * 0x41C64E6D + 0x3039;
                u16 randomIndex = field<u16>(randomState, 0x0);
                sead::Vector3f* vectors = sEmitterRandomVectors;
                f32 angleCos = baseCos + cosDelta * rate;
                f32 angleSin = baseSin + sinDelta * rate;
                field<u16>(randomState, 0x0) = randomIndex + 1;
                f32 posY = vectors[(randomIndex & ~0xFE00)].y * sizeY;
                (f32&)particle->mCreatedEmitterNum = radiusRate * angleCos * radiusZ;
                (f32&)particle->mEmitters[2] = angleSin * outwardSpeed;
                (f32&)particle->mEmitters[4] = angleCos * outwardSpeed;
                (f32&)particle->mSystem = radiusRate * angleSin * radiusX;
                (f32&)particle->mEmitterNum = posY;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}
