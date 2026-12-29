#include "Library/Eft/ParticleFunctions.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterComplexCalc.hpp"
#include "Library/Eft/EmitterVolume.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Nn/SinCosSample.hpp"
#include "Library/Nw/EmitterController.hpp"
#include "Library/Nw/FieldRandomData.hpp"
#include "Library/Sead/Path.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

extern sead::Vector3f* sSphereDivideDirections[8];

u32* nw::eft::writeChildRotateNone(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child)
{
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    f32 r = child->mColor.r;
    f32 g = child->mColor.g;
    f32 b = child->mColor.b;
    command[11] = 0;
    command[10] = 0;
    command[7] = 0;
    f32 r2 = emitterSet->mColor.r;
    f32 g2 = emitterSet->mColor.g;
    f32 b2 = emitterSet->mColor.b;
    command[5] = 0;
    command[2] = 0;
    command[1] = 0;
    command[9] = 0x3F800000;
    command[6] = 0x3F800000;
    command[3] = 0x3F800000;
    (f32&)*command = r * r2;
    (f32&)command[4] = g * g2;
    (f32&)command[8] = b * b2;
    return &command[12];
}

// Spaces the particles evenly along the emitter's Z axis; a single one goes into the middle.
void nw::eft::emitLineSameDivide(nw::eft::EmitterInstance* emitter)
{
    s32 i;
    f32 rateStep;
    f32 z;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio;
    if (emissionNum >> 8 != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 length = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        f32 rate = 0.0f;
        if (emissionNum >> 8 == 1) {
            rateStep = 0.0f;
            rate = 0.5f;
            i = 0;
        } else {
            emitterSet = (nw::eft::EmitterSet*)((emissionNum >> 8) - 1);
            i = 0;
            rateStep = 1.0f / (f32)(s32)emitterSet;
            if (emissionNum >> 8 <= 0) return;
        }
        do {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                z = rate * length;
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                rate += rateStep;
                particle->mMatrixSRT.m[2][1] = 0.0f;
                (f32&)particle->mEmitters[4] = outwardSpeed;
                (f32&)particle->mSystem = 0.0f;
                (f32&)particle->mEmitterNum = 0.0f;
                (f32&)particle->mEmitters[2] = 0.0f;
                (f32&)particle->mEmitters[3] = 0.0f;
                (f32&)particle->mCreatedEmitterNum = z;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
            i++;
        } while (i < emissionNum >> 8);
    }
}

// Spaces the particles evenly on the circle, mSweepAngle apart.
void nw::eft::emitCircleSameDivide(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        s32 angle = data->mSweepStart;
        s32 sweepAngle = data->mSweepAngle;
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                nn::math::SinCosSample* sample = &sSinCosTable[((u32)angle >> 0x18)];
                particle->mMatrixSRT.m[2][1] = 0.0f;
                f32 angleFraction = (f32)(u32)(angle & 0xFFFFFF);
                f32 sin = sample->mSin;
                f32 sinDelta = sample->mSinDelta;
                f32 cos = sample->mCos;
                f32 cosDelta = sample->mCosDelta;
                (f32&)particle->mEmitterNum = 0.0f;
                (f32&)particle->mEmitters[3] = 0.0f;
                angle += sweepAngle;
                f32 sampleRate = angleFraction * 5.9604645e-8f;
                f32 angleSin = sin + sinDelta * sampleRate;
                f32 angleCos = cos + cosDelta * sampleRate;
                (f32&)particle->mSystem = angleSin * radiusX;
                (f32&)particle->mCreatedEmitterNum = angleCos * radiusZ;
                (f32&)particle->mEmitters[2] = angleSin * outwardSpeed;
                (f32&)particle->mEmitters[4] = angleCos * outwardSpeed;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

// One particle for each direction of a table that divides the sphere evenly.
void nw::eft::emitSphereSameDivide(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 x3 = data->mVolumeSize.y * emitterSet->mVolumeScale.y;
        f32 x4 = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        emitterSet = (nw::eft::EmitterSet*)sSphereDivideDirections;
        s32 direction = field<s32>(emitterSet, data->mSphereDivideType * 4);
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                particle->mMatrixSRT.m[2][1] = 0.0f;
                f32 directionX = field<f32>(direction, 0x0);
                f32 directionY = field<f32>(direction, 0x4);
                f32 directionZ = field<f32>(direction, 0x8);
                direction += 0xC;
                (f32&)particle->mEmitters[2] = directionX * outwardSpeed;
                (f32&)particle->mEmitters[3] = directionY * outwardSpeed;
                (f32&)particle->mEmitters[4] = directionZ * outwardSpeed;
                (f32&)particle->mSystem = directionX * radiusX;
                (f32&)particle->mEmitterNum = directionY * x3;
                (f32&)particle->mCreatedEmitterNum = directionZ * x4;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}

u32* nw::eft::writeRotateNoneColor(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    command[11] = 0;
    command[10] = 0;
    f32 r = data->mColors[0].r;
    f32 g = data->mColors[0].g;
    f32 b = data->mColors[0].b;
    command[7] = 0;
    command[5] = 0;
    f32 r2 = emitterSet->mColor.r;
    f32 g2 = emitterSet->mColor.g;
    f32 b2 = emitterSet->mColor.b;
    command[2] = 0;
    command[1] = 0;
    command[9] = 0x3F800000;
    command[6] = 0x3F800000;
    command[3] = 0x3F800000;
    (f32&)*command = r * r2;
    (f32&)command[4] = g * g2;
    (f32&)command[8] = b * b2;
    return &command[12];
}

u32* nw::eft::writeRotateXYZColor(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 angleZ = particle->mAngularVelocity[2] + particle->mRotation[2];
    s32 angleY = particle->mRotation[1] + particle->mAngularVelocity[1];
    s32 angleX = particle->mRotation[0] + particle->mAngularVelocity[0];
    nw::eft::EmitterData* data = emitter->mData;
    nn::math::SinCosSample* sampleX = &sSinCosTable[((u32)angleX >> 0x18)];
    nn::math::SinCosSample* sampleZ = &sSinCosTable[((u32)angleZ >> 0x18)];
    f32 sin = sampleX->mSin;
    f32 rateZ = (f32)(u32)(angleZ & 0xFFFFFF) * 5.9604645e-8f;
    f32 rateX = (f32)(u32)(angleX & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinDelta = sampleX->mSinDelta;
    f32 cos = sampleZ->mCos;
    f32 cosDelta = sampleZ->mCosDelta;
    f32 r = data->mColors[0].r;
    f32 r2 = emitterSet->mColor.r;
    f32 g = data->mColors[0].g;
    f32 sinZ = sampleZ->mSin + sampleZ->mSinDelta * rateZ;
    f32 cosX = sampleX->mCos + sampleX->mCosDelta * rateX;
    f32 rateY = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
    f32 b = data->mColors[0].b;
    f32 g2 = emitterSet->mColor.g;
    f32 b2 = emitterSet->mColor.b;
    nn::math::SinCosSample* sampleY = &sSinCosTable[((u32)angleY >> 0x18)];
    particle->mRotation[1] = angleY;
    particle->mRotation[0] = angleX;
    f32 sinX = sin + sinDelta * rateX;
    f32 cosZ = cos + cosDelta * rateZ;
    f32 sinY = sampleY->mSin + sampleY->mSinDelta * rateY;
    f32 cosY = sampleY->mCos + sampleY->mCosDelta * rateY;
    particle->mRotation[2] = angleZ;
    (f32&)*command = r * r2;
    (f32&)command[1] = sinX * sinZ + cosX * cosZ * sinY;
    (f32&)command[2] = sinX * sinY * cosZ - cosX * sinZ;
    (f32&)command[3] = cosY * cosZ;
    (f32&)command[4] = g * g2;
    (f32&)command[5] = sinY * (cosX * sinZ) - sinX * cosZ;
    (f32&)command[6] = cosX * cosZ + sinX * sinY * sinZ;
    (f32&)command[7] = cosY * sinZ;
    (f32&)command[8] = b * b2;
    (f32&)command[9] = cosX * cosY;
    (f32&)command[10] = sinX * cosY;
    (f32&)command[11] = -sinY;
    return &command[12];
}

u32* nw::eft::writeRotateXColor(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleX = particle->mRotation[0] + particle->mAngularVelocity[0];
    nw::eft::EmitterData* data = emitter->mData;
    particle->mRotation[0] = angleX;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleX >> 0x18)];
    f32 rate = (f32)(u32)(angleX & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinX = sample->mSin + sample->mSinDelta * rate;
    f32 cosX = sample->mCos + sample->mCosDelta * rate;
    f32 green = data->mColors[0].g * emitterSet->mColor.g;
    f32 blue = data->mColors[0].b * emitterSet->mColor.b;
    (f32&)*command = data->mColors[0].r * emitterSet->mColor.r;
    command[1] = 0;
    command[2] = 0;
    command[3] = 0x3F800000;
    (f32&)command[4] = green;
    (f32&)command[5] = -sinX;
    (f32&)command[6] = cosX;
    command[7] = 0;
    (f32&)command[8] = blue;
    (f32&)command[9] = cosX;
    (f32&)command[10] = sinX;
    command[11] = 0;
    return &command[12];
}

u32* nw::eft::writeRotateYColor(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleY = particle->mRotation[1] + particle->mAngularVelocity[1];
    nw::eft::EmitterData* data = emitter->mData;
    particle->mRotation[1] = angleY;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleY >> 0x18)];
    f32 rate = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinY = sample->mSin + sample->mSinDelta * rate;
    f32 cosY = sample->mCos + sample->mCosDelta * rate;
    f32 green = data->mColors[0].g * emitterSet->mColor.g;
    f32 blue = data->mColors[0].b * emitterSet->mColor.b;
    (f32&)*command = data->mColors[0].r * emitterSet->mColor.r;
    (f32&)command[1] = sinY;
    command[2] = 0;
    (f32&)command[3] = cosY;
    (f32&)command[4] = green;
    command[5] = 0;
    command[6] = 0x3F800000;
    command[7] = 0;
    (f32&)command[8] = blue;
    (f32&)command[9] = cosY;
    command[10] = 0;
    (f32&)command[11] = -sinY;
    return &command[12];
}

u32* nw::eft::writeRotateZColor(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleZ = particle->mRotation[2] + particle->mAngularVelocity[2];
    nw::eft::EmitterData* data = emitter->mData;
    particle->mRotation[2] = angleZ;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleZ >> 0x18)];
    f32 rate = (f32)(u32)(angleZ & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinZ = sample->mSin + sample->mSinDelta * rate;
    f32 cosZ = sample->mCos + sample->mCosDelta * rate;
    f32 green = data->mColors[0].g * emitterSet->mColor.g;
    f32 blue = data->mColors[0].b * emitterSet->mColor.b;
    (f32&)*command = data->mColors[0].r * emitterSet->mColor.r;
    command[1] = 0;
    (f32&)command[2] = -sinZ;
    (f32&)command[3] = cosZ;
    (f32&)command[4] = green;
    command[5] = 0;
    (f32&)command[6] = cosZ;
    (f32&)command[7] = sinZ;
    (f32&)command[8] = blue;
    command[9] = 0x3F800000;
    command[10] = 0;
    command[11] = 0;
    return &command[12];
}

// Writes the vertex attributes with the columns of the particle's rotation, and its color in the fourth numbers.
u32* nw::eft::writeRotateNone(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    *command = 0;
    command[1] = 0;
    command[2] = 0;
    command[3] = 0x3F800000;
    command[4] = 0;
    command[5] = 0;
    command[6] = 0x3F800000;
    command[7] = 0;
    command[8] = 0;
    command[9] = 0x3F800000;
    command[10] = 0;
    command[11] = 0;
    return &command[12];
}

u32* nw::eft::writeRotateXYZ(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleX = particle->mRotation[0] + particle->mAngularVelocity[0];
    s32 angleZ = particle->mAngularVelocity[2] + particle->mRotation[2];
    s32 angleY = particle->mAngularVelocity[1] + particle->mRotation[1];
    particle->mRotation[0] = angleX;
    nn::math::SinCosSample* sampleX = &sSinCosTable[((u32)angleX >> 0x18)];
    nn::math::SinCosSample* sampleZ = &sSinCosTable[((u32)angleZ >> 0x18)];
    f32 cos = sampleX->mCos;
    f32 rateX = (f32)(u32)(angleX & 0xFFFFFF) * 5.9604645e-8f;
    f32 sin = sampleZ->mSin;
    f32 rateZ = (f32)(u32)(angleZ & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinDelta = sampleZ->mSinDelta;
    f32 cosDelta = sampleX->mCosDelta;
    f32 rateY = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
    f32 sin2 = sampleX->mSin;
    f32 sinDelta2 = sampleX->mSinDelta;
    f32 cos2 = sampleZ->mCos;
    f32 cosDelta2 = sampleZ->mCosDelta;
    particle->mRotation[1] = angleY;
    particle->mRotation[2] = angleZ;
    f32 sinZ = sin + sinDelta * rateZ;
    f32 cosX = cos + cosDelta * rateX;
    nn::math::SinCosSample* sampleY = &sSinCosTable[((u32)angleY >> 0x18)];
    f32 cosZ = cos2 + cosDelta2 * rateZ;
    f32 sinX = sin2 + sinDelta2 * rateX;
    f32 cos3 = sampleY->mCos;
    f32 cosDelta3 = sampleY->mCosDelta;
    f32 sinY = sampleY->mSin + sampleY->mSinDelta * rateY;
    *command = 0;
    f32 cosY = cos3 + cosDelta3 * rateY;
    (f32&)command[1] = sinX * sinZ + cosX * cosZ * sinY;
    (f32&)command[2] = sinX * sinY * cosZ - cosX * sinZ;
    (f32&)command[3] = cosY * cosZ;
    command[4] = 0;
    (f32&)command[5] = sinY * (cosX * sinZ) - sinX * cosZ;
    (f32&)command[6] = cosX * cosZ + sinX * sinY * sinZ;
    (f32&)command[7] = cosY * sinZ;
    command[8] = 0;
    (f32&)command[9] = cosX * cosY;
    (f32&)command[10] = sinX * cosY;
    (f32&)command[11] = -sinY;
    return &command[12];
}

u32* nw::eft::writeRotateX(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleX = particle->mRotation[0] + particle->mAngularVelocity[0];
    particle->mRotation[0] = angleX;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleX >> 0x18)];
    f32 sinDelta = sample->mSinDelta;
    f32 cosDelta = sample->mCosDelta;
    f32 rate = (f32)(u32)(angleX & 0xFFFFFF) * 5.9604645e-8f;
    f32 sin = sample->mSin;
    f32 cos = sample->mCos;
    *command = 0;
    command[1] = 0;
    command[2] = 0;
    command[3] = 0x3F800000;
    command[4] = 0;
    f32 sinX = sin + sinDelta * rate;
    f32 cosX = cos + cosDelta * rate;
    (f32&)command[5] = -sinX;
    (f32&)command[6] = cosX;
    command[7] = 0;
    command[8] = 0;
    (f32&)command[9] = cosX;
    (f32&)command[10] = sinX;
    command[11] = 0;
    return &command[12];
}

u32* nw::eft::writeRotateY(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleY = particle->mRotation[1] + particle->mAngularVelocity[1];
    particle->mRotation[1] = angleY;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleY >> 0x18)];
    f32 sinDelta = sample->mSinDelta;
    f32 cosDelta = sample->mCosDelta;
    f32 rate = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
    f32 sin = sample->mSin;
    f32 cos = sample->mCos;
    *command = 0;
    f32 sinY = sin + sinDelta * rate;
    f32 cosY = cos + cosDelta * rate;
    (f32&)command[1] = sinY;
    command[2] = 0;
    (f32&)command[3] = cosY;
    command[4] = 0;
    command[5] = 0;
    command[6] = 0x3F800000;
    command[7] = 0;
    command[8] = 0;
    (f32&)command[9] = cosY;
    command[10] = 0;
    (f32&)command[11] = -sinY;
    return &command[12];
}

u32* nw::eft::writeRotateZ(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleZ = particle->mRotation[2] + particle->mAngularVelocity[2];
    particle->mRotation[2] = angleZ;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleZ >> 0x18)];
    f32 sinDelta = sample->mSinDelta;
    f32 cosDelta = sample->mCosDelta;
    f32 rate = (f32)(u32)(angleZ & 0xFFFFFF) * 5.9604645e-8f;
    f32 sin = sample->mSin;
    f32 cos = sample->mCos;
    *command = 0;
    command[1] = 0;
    f32 sinZ = sin + sinDelta * rate;
    f32 cosZ = cos + cosDelta * rate;
    (f32&)command[2] = -sinZ;
    (f32&)command[3] = cosZ;
    command[4] = 0;
    command[5] = 0;
    (f32&)command[6] = cosZ;
    (f32&)command[7] = sinZ;
    command[8] = 0;
    command[9] = 0x3F800000;
    command[10] = 0;
    command[11] = 0;
    return &command[12];
}

// Moves the particle, which stays in the emitter's space, and returns how many more vectors it wrote into the command list.
s32 nw::eft::moveSimpleFollowAll(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    sead::Vector3f direction;
    f32 alphaVelocity;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    nw::eft::EmitterData* data = emitter->mData;
    f32 x = particle->mVelocity.x;
    f32 velocityResistance = data->mVelocityResistance;
    s32 age = particle->mAge;
    f32 alpha = particle->mAlpha;
    f32 y = particle->mVelocity.y;
    f32 z = particle->mVelocity.z;
    f32 x2 = particle->mPosition.x + x;
    f32 x3 = particle->mPosition.y + y;
    f32 x4 = particle->mPosition.z + z;
    f32 scaleX = particle->mScale.x;
    f32 scaleY = particle->mScale.y;
    if (age <= particle->mAlphaStartFrame) {
        alphaVelocity = particle->mAlphaStartVelocity;
    } else {
        if (age <= particle->mAlphaEndFrame) goto L20;
        alphaVelocity = particle->mAlphaEndVelocity;
    }
    alpha = alphaVelocity + alpha;
L20:;
    f32 gravityY = data->mGravity.y;
    f32 gravityX = data->mGravity.x;
    f32 gravityZ = data->mGravity.z;
    if (!data->mIsGravityInWorld) {
        velocityX = gravityX + velocityResistance * x;
        velocityY = gravityY + velocityResistance * y;
        velocityZ = gravityZ + velocityResistance * z;
    } else {
        velocityX = velocityResistance * x + (gravityX * emitter->mMatrixRT.m[0][0] + gravityY * emitter->mMatrixRT.m[1][0] + gravityZ * emitter->mMatrixRT.m[2][0]);
        velocityY = velocityResistance * y + (gravityX * emitter->mMatrixRT.m[0][1] + gravityY * emitter->mMatrixRT.m[1][1] + gravityZ * emitter->mMatrixRT.m[2][1]);
        velocityZ = velocityResistance * z + (gravityX * emitter->mMatrixRT.m[0][2] + gravityY * emitter->mMatrixRT.m[1][2] + gravityZ * emitter->mMatrixRT.m[2][2]);
    }
    bool hasTextureAnim = data->mHasTextureAnim;
    particle->mVelocity.x = velocityX;
    particle->mVelocity.y = velocityY;
    particle->mVelocity.z = velocityZ;
    particle->mPosition.x = x2;
    particle->mPosition.y = x3;
    particle->mPosition.z = x4;
    if (hasTextureAnim) nw::eft::calcTexturePattern(data, particle);
    transformVector(&particle->mWorldPosition, &emitter->mMatrixSRT, &particle->mPosition);
    s32 scaleAge = particle->mAge;
    if (scaleAge > particle->mScaleStartFrame) {
        if (scaleAge > particle->mScaleEndFrame) {
            scaleX = particle->mScaleEndVelocity.x + scaleX;
            scaleY = particle->mScaleEndVelocity.y + scaleY;
        }
    } else {
        scaleX = particle->mScaleStartVelocity.x + scaleX;
        scaleY = particle->mScaleStartVelocity.y + scaleY;
    }
    bool sendsMoveDirection = data->mSendsMoveDirection;
    particle->mAge = scaleAge + 1;
    if (!sendsMoveDirection) {
        particle->mAlpha = alpha;
        particle->mScale.x = scaleX;
        particle->mScale.y = scaleY;
        return 0;
    }
    direction = particle->mVelocity;
    rotateVector(&direction, &emitter->mMatrixSRT, &direction);
    command[27] = 0;
    (f32&)command[28] = direction.z;
    (f32&)command[29] = direction.y;
    f32 directionX = direction.x;
    particle->mAlpha = alpha;
    particle->mScale.x = scaleX;
    particle->mScale.y = scaleY;
    (f32&)command[30] = directionX;
    return 1;
}

// Like moveSimpleFollowAll, but the particle keeps the matrices that the emitter had when it was born.
s32 nw::eft::moveSimpleFollowNone(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    sead::Vector3f direction;
    f32 m;
    f32 alphaVelocity;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    nw::eft::EmitterData* data = emitter->mData;
    f32 y = particle->mVelocity.y;
    f32 z = particle->mVelocity.z;
    f32 velocityResistance = data->mVelocityResistance;
    f32 x = particle->mVelocity.x;
    f32 newY = particle->mPosition.y + y;
    f32 newZ = particle->mPosition.z + z;
    f32 newX = particle->mPosition.x + x;
    s32 age = particle->mAge;
    f32 alpha = particle->mAlpha;
    f32 scaleX = particle->mScale.x;
    f32 scaleY = particle->mScale.y;
    if (age <= particle->mAlphaStartFrame) {
        alphaVelocity = particle->mAlphaStartVelocity;
    } else {
        if (age <= particle->mAlphaEndFrame) goto L21;
        alphaVelocity = particle->mAlphaEndVelocity;
    }
    alpha = alphaVelocity + alpha;
L21:;
    nw::eft::EmitterData* data2 = emitter->mData;
    f32 gravityY = data2->mGravity.y;
    f32 gravityX = data2->mGravity.x;
    f32 gravityZ = data2->mGravity.z;
    if (!data->mIsGravityInWorld) {
        velocityX = gravityX + velocityResistance * x;
        velocityY = gravityY + velocityResistance * y;
        velocityZ = gravityZ + velocityResistance * z;
    } else {
        velocityX = velocityResistance * x + (gravityX * particle->mMatrixRT.m[0][0] + gravityY * particle->mMatrixRT.m[1][0] + gravityZ * particle->mMatrixRT.m[2][0]);
        velocityY = velocityResistance * y + (gravityX * particle->mMatrixRT.m[0][1] + gravityY * particle->mMatrixRT.m[1][1] + gravityZ * particle->mMatrixRT.m[2][1]);
        velocityZ = velocityResistance * z + (gravityX * particle->mMatrixRT.m[0][2] + gravityY * particle->mMatrixRT.m[1][2] + gravityZ * particle->mMatrixRT.m[2][2]);
    }
    bool hasTextureAnim = data->mHasTextureAnim;
    particle->mVelocity.x = velocityX;
    particle->mVelocity.y = velocityY;
    particle->mVelocity.z = velocityZ;
    particle->mPosition.x = newX;
    particle->mPosition.y = newY;
    particle->mPosition.z = newZ;
    if (hasTextureAnim) nw::eft::calcTexturePattern(data, particle);
    transformVector(&particle->mWorldPosition, &particle->mMatrixSRT, &particle->mPosition);
    s32 scaleAge = particle->mAge;
    if (scaleAge > particle->mScaleStartFrame) {
        if (scaleAge > particle->mScaleEndFrame) {
            scaleX = particle->mScaleEndVelocity.x + scaleX;
            scaleY = particle->mScaleEndVelocity.y + scaleY;
        }
    } else {
        scaleX = particle->mScaleStartVelocity.x + scaleX;
        scaleY = particle->mScaleStartVelocity.y + scaleY;
    }
    bool sendsParticleMatrix = data->mSendsParticleMatrix;
    particle->mAge = scaleAge + 1;
    if (!sendsParticleMatrix) {
        if (!data->mSendsMoveDirection) {
            particle->mAlpha = alpha;
            particle->mScale.x = scaleX;
            particle->mScale.y = scaleY;
            return 0;
        }
        direction = particle->mVelocity;
        rotateVector(&direction, &particle->mMatrixSRT, &direction);
        command[27] = 0;
        (f32&)command[28] = direction.z;
        (f32&)command[29] = direction.y;
        f32 directionX = direction.x;
        particle->mAlpha = alpha;
        particle->mScale.x = scaleX;
        particle->mScale.y = scaleY;
        (f32&)command[30] = directionX;
        return 1;
    }
    particle->mAlpha = alpha;
    particle->mScale.x = scaleX;
    particle->mScale.y = scaleY;
    m = particle->mMatrixRT.m[0][2];
    f32 m2 = particle->mMatrixRT.m[0][1];
    f32 m3 = particle->mMatrixRT.m[0][0];
    f32 m4 = particle->mMatrixRT.m[1][2];
    f32 m5 = particle->mMatrixRT.m[1][1];
    f32 m6 = particle->mMatrixRT.m[1][0];
    f32 m7 = particle->mMatrixRT.m[2][2];
    f32 m8 = particle->mMatrixRT.m[2][1];
    f32 m9 = particle->mMatrixRT.m[2][0];
    command[27] = 0;
    command[31] = 0;
    command[35] = 0;
    (f32&)command[28] = m;
    (f32&)command[29] = m2;
    (f32&)command[30] = m3;
    (f32&)command[32] = m4;
    (f32&)command[33] = m5;
    (f32&)command[34] = m6;
    (f32&)command[38] = m9;
    (f32&)command[36] = m7;
    (f32&)command[37] = m8;
    return 3;
}

// Like moveSimpleFollowNone, but the particle's matrices follow the emitter's position.
s32 nw::eft::moveSimpleFollowPosition(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    sead::Vector3f direction;
    f32 alphaVelocity;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    nw::eft::EmitterData* data = emitter->mData;
    f32 velocityResistance = data->mVelocityResistance;
    s32 age = particle->mAge;
    f32 alpha = particle->mAlpha;
    f32 x = particle->mVelocity.x;
    f32 y = particle->mVelocity.y;
    f32 z = particle->mVelocity.z;
    f32 scaleX = particle->mScale.x;
    f32 scaleY = particle->mScale.y;
    f32 newX = particle->mPosition.x + x;
    f32 x4 = particle->mPosition.y + y;
    f32 x5 = particle->mPosition.z + z;
    if (age <= particle->mAlphaStartFrame) {
        alphaVelocity = particle->mAlphaStartVelocity;
    } else {
        if (age <= particle->mAlphaEndFrame) goto L1F;
        alphaVelocity = particle->mAlphaEndVelocity;
    }
    alpha = alphaVelocity + alpha;
L1F:;
    bool isGravityInWorld = data->mIsGravityInWorld;
    f32 m = emitter->mMatrixSRT.m[1][3];
    f32 m2 = emitter->mMatrixSRT.m[2][3];
    f32 m3 = emitter->mMatrixRT.m[0][3];
    f32 m4 = emitter->mMatrixRT.m[1][3];
    f32 m5 = emitter->mMatrixRT.m[2][3];
    particle->mMatrixSRT.m[0][3] = emitter->mMatrixSRT.m[0][3];
    particle->mMatrixSRT.m[1][3] = m;
    particle->mMatrixSRT.m[2][3] = m2;
    particle->mMatrixRT.m[0][3] = m3;
    particle->mMatrixRT.m[1][3] = m4;
    particle->mMatrixRT.m[2][3] = m5;
    if (!isGravityInWorld) {
        velocityX = data->mGravity.x + velocityResistance * x;
        velocityY = data->mGravity.y + velocityResistance * y;
        velocityZ = data->mGravity.z + velocityResistance * z;
    } else {
        f32 gravityX = data->mGravity.x;
        f32 gravityY = data->mGravity.y;
        f32 gravityZ = data->mGravity.z;
        velocityX = velocityResistance * x + (gravityX * particle->mMatrixRT.m[0][0] + gravityY * particle->mMatrixRT.m[1][0] + gravityZ * particle->mMatrixRT.m[2][0]);
        velocityY = velocityResistance * y + (gravityX * particle->mMatrixRT.m[0][1] + gravityY * particle->mMatrixRT.m[1][1] + gravityZ * particle->mMatrixRT.m[2][1]);
        velocityZ = velocityResistance * z + (gravityX * particle->mMatrixRT.m[0][2] + gravityY * particle->mMatrixRT.m[1][2] + gravityZ * particle->mMatrixRT.m[2][2]);
    }
    bool hasTextureAnim = data->mHasTextureAnim;
    particle->mVelocity.x = velocityX;
    particle->mVelocity.y = velocityY;
    particle->mVelocity.z = velocityZ;
    particle->mPosition.x = newX;
    particle->mPosition.y = x4;
    particle->mPosition.z = x5;
    if (hasTextureAnim) nw::eft::calcTexturePattern(data, particle);
    transformVector(&particle->mWorldPosition, &particle->mMatrixSRT, &particle->mPosition);
    s32 scaleAge = particle->mAge;
    if (scaleAge > particle->mScaleStartFrame) {
        if (scaleAge > particle->mScaleEndFrame) {
            scaleX = particle->mScaleEndVelocity.x + scaleX;
            scaleY = particle->mScaleEndVelocity.y + scaleY;
        }
    } else {
        scaleX = particle->mScaleStartVelocity.x + scaleX;
        scaleY = particle->mScaleStartVelocity.y + scaleY;
    }
    bool sendsParticleMatrix = data->mSendsParticleMatrix;
    particle->mAge = scaleAge + 1;
    if (!sendsParticleMatrix) {
        if (!data->mSendsMoveDirection) {
            particle->mAlpha = alpha;
            particle->mScale.x = scaleX;
            particle->mScale.y = scaleY;
            return 0;
        }
        direction = particle->mVelocity;
        rotateVector(&direction, &particle->mMatrixSRT, &direction);
        command[27] = 0;
        (f32&)command[28] = direction.z;
        (f32&)command[29] = direction.y;
        f32 directionX = direction.x;
        particle->mAlpha = alpha;
        particle->mScale.x = scaleX;
        particle->mScale.y = scaleY;
        (f32&)command[30] = directionX;
        return 1;
    }
    particle->mAlpha = alpha;
    particle->mScale.x = scaleX;
    particle->mScale.y = scaleY;
    f32 m6 = particle->mMatrixRT.m[0][2];
    f32 m7 = particle->mMatrixRT.m[0][1];
    f32 m8 = particle->mMatrixRT.m[0][0];
    f32 m9 = particle->mMatrixRT.m[1][2];
    f32 m10 = particle->mMatrixRT.m[1][1];
    f32 m11 = particle->mMatrixRT.m[1][0];
    f32 m12 = particle->mMatrixRT.m[2][2];
    f32 m13 = particle->mMatrixRT.m[2][1];
    f32 m14 = particle->mMatrixRT.m[2][0];
    command[27] = 0;
    command[31] = 0;
    command[35] = 0;
    (f32&)command[28] = m6;
    (f32&)command[29] = m7;
    (f32&)command[30] = m8;
    (f32&)command[32] = m9;
    (f32&)command[36] = m12;
    (f32&)command[37] = m13;
    (f32&)command[38] = m14;
    (f32&)command[33] = m10;
    (f32&)command[34] = m11;
    return 3;
}

// Like moveSimpleFollowAll, with fluctuation, fields and the game's callback.
s32 nw::eft::moveComplexFollowAll(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    sead::Vector3f direction;
    s32 sentVectorNum;
    f32 alphaVelocity;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    nw::eft::EmitterData* data = emitter->mData;
    f32 x = particle->mVelocity.x;
    f32 y = particle->mVelocity.y;
    f32 z = particle->mVelocity.z;
    f32 velocityResistance = data->mVelocityResistance;
    s32 age = particle->mAge;
    f32 alpha = particle->mAlpha;
    f32 x2 = particle->mPosition.x;
    f32 oldY = particle->mPosition.y;
    f32 oldZ = particle->mPosition.z;
    f32 x3 = particle->mScale.x;
    f32 scaleY = particle->mScale.y;
    if (age <= particle->mAlphaStartFrame) {
        alphaVelocity = particle->mAlphaStartVelocity;
    } else {
        if (age <= particle->mAlphaEndFrame) goto L1F;
        alphaVelocity = particle->mAlphaEndVelocity;
    }
    alpha = alphaVelocity + alpha;
L1F:;
    f32 gravityY = data->mGravity.y;
    f32 gravityX = data->mGravity.x;
    f32 gravityZ = data->mGravity.z;
    if (!data->mIsGravityInWorld) {
        velocityX = gravityX + velocityResistance * x;
        velocityY = gravityY + velocityResistance * y;
        velocityZ = gravityZ + velocityResistance * z;
    } else {
        velocityX = velocityResistance * x + (gravityX * emitter->mMatrixRT.m[0][0] + gravityY * emitter->mMatrixRT.m[1][0] + gravityZ * emitter->mMatrixRT.m[2][0]);
        velocityY = velocityResistance * y + (gravityX * emitter->mMatrixRT.m[0][1] + gravityY * emitter->mMatrixRT.m[1][1] + gravityZ * emitter->mMatrixRT.m[2][1]);
        velocityZ = velocityResistance * z + (gravityX * emitter->mMatrixRT.m[0][2] + gravityY * emitter->mMatrixRT.m[1][2] + gravityZ * emitter->mMatrixRT.m[2][2]);
    }
    bool hasTextureAnim = data->mHasTextureAnim;
    particle->mPosition.x = x2 + x;
    particle->mPosition.y = oldY + y;
    particle->mPosition.z = oldZ + z;
    if (hasTextureAnim) nw::eft::calcTexturePattern(data, particle);
    if ((data->mFluctuationFlags & 1) != 0) nw::eft::applyFluctuation(emitter, particle);
    u16 fieldFlags = data->mFieldFlags;
    particle->mVelocity.x = velocityX;
    particle->mVelocity.y = velocityY;
    particle->mVelocity.z = velocityZ;
    if (fieldFlags != 0) {
        nw::eft::FieldRandomData* fieldData = (nw::eft::FieldRandomData*)((u8*)data + data->mFieldOffset);
        if ((fieldFlags & 1) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldRandom(emitter, particle, fieldData);
        if ((data->mFieldFlags & 2) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldMagnet(emitter, particle, (nw::eft::FieldMagnetData*)fieldData);
        if ((data->mFieldFlags & 4) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldSpin(emitter, particle, (nw::eft::FieldSpinData*)fieldData);
        if ((data->mFieldFlags & 8) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldCollision(emitter, particle, (nw::eft::FieldCollisionData*)fieldData);
        if ((data->mFieldFlags & 16) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldConvergence(emitter, particle, (nw::eft::FieldConvergenceData*)fieldData);
        if ((data->mFieldFlags & 32) != 0) nw::eft::applyFieldPosAdd(emitter, particle, (nw::eft::FieldPosAddData*)fieldData);
    }
    transformVector(&particle->mWorldPosition, &emitter->mMatrixSRT, &particle->mPosition);
    s32 scaleAge = particle->mAge;
    if (scaleAge > particle->mScaleStartFrame) {
        if (scaleAge > particle->mScaleEndFrame) {
            x3 = particle->mScaleEndVelocity.x + x3;
            scaleY = particle->mScaleEndVelocity.y + scaleY;
        }
    } else {
        x3 = particle->mScaleStartVelocity.x + x3;
        scaleY = particle->mScaleStartVelocity.y + scaleY;
    }
    nw::eft::EmitterController* controller = emitter->mController;
    particle->mAlpha = alpha;
    particle->mScale.x = x3;
    particle->mScale.y = scaleY;
    void* particleCallback = controller->mParticleCallback;
    if (particleCallback) ((void (*)(s32, s32))particleCallback)((s32)emitter, (s32)particle);
    f32 moveX = particle->mPosition.x - x2;
    f32 moveY = particle->mPosition.y - oldY;
    f32 moveZ = particle->mPosition.z - oldZ;
    bool sendsMoveDirection = data->mSendsMoveDirection;
    particle->mAge++;
    particle->mMoveDistance.x = moveX;
    particle->mMoveDistance.y = moveY;
    particle->mMoveDistance.z = moveZ;
    if (!sendsMoveDirection) {
        sentVectorNum = 0;
    } else {
        direction.x = moveX;
        direction.y = moveY;
        direction.z = moveZ;
        rotateVector(&direction, &emitter->mMatrixSRT, &direction);
        command[27] = 0;
        command[28] = bits(direction.z);
        command[29] = bits(direction.y);
        command[30] = bits(direction.x);
        sentVectorNum = 1;
    }
    return sentVectorNum;
}

// Like moveSimpleFollowNone, with fluctuation, fields and the game's callback.
s32 nw::eft::moveComplexFollowNone(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    sead::Vector3f direction;
    f32 m;
    s32 sentVectorNum;
    f32 alphaVelocity;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    nw::eft::EmitterData* data = emitter->mData;
    f32 x = particle->mVelocity.x;
    f32 y = particle->mVelocity.y;
    f32 z = particle->mVelocity.z;
    f32 velocityResistance = data->mVelocityResistance;
    s32 age = particle->mAge;
    f32 alpha = particle->mAlpha;
    f32 x2 = particle->mPosition.x;
    f32 oldY = particle->mPosition.y;
    f32 oldZ = particle->mPosition.z;
    f32 x3 = particle->mScale.x;
    f32 scaleY = particle->mScale.y;
    if (age <= particle->mAlphaStartFrame) {
        alphaVelocity = particle->mAlphaStartVelocity;
    } else {
        if (age <= particle->mAlphaEndFrame) goto L1F;
        alphaVelocity = particle->mAlphaEndVelocity;
    }
    alpha = alphaVelocity + alpha;
L1F:;
    f32 gravityY = data->mGravity.y;
    f32 gravityX = data->mGravity.x;
    f32 gravityZ = data->mGravity.z;
    if (!data->mIsGravityInWorld) {
        velocityX = gravityX + velocityResistance * x;
        velocityY = gravityY + velocityResistance * y;
        velocityZ = gravityZ + velocityResistance * z;
    } else {
        velocityX = velocityResistance * x + (gravityX * particle->mMatrixRT.m[0][0] + gravityY * particle->mMatrixRT.m[1][0] + gravityZ * particle->mMatrixRT.m[2][0]);
        velocityY = velocityResistance * y + (gravityX * particle->mMatrixRT.m[0][1] + gravityY * particle->mMatrixRT.m[1][1] + gravityZ * particle->mMatrixRT.m[2][1]);
        velocityZ = velocityResistance * z + (gravityX * particle->mMatrixRT.m[0][2] + gravityY * particle->mMatrixRT.m[1][2] + gravityZ * particle->mMatrixRT.m[2][2]);
    }
    bool hasTextureAnim = data->mHasTextureAnim;
    particle->mPosition.x = x2 + x;
    particle->mPosition.y = oldY + y;
    particle->mPosition.z = oldZ + z;
    if (hasTextureAnim) nw::eft::calcTexturePattern(data, particle);
    if ((data->mFluctuationFlags & 1) != 0) nw::eft::applyFluctuation(emitter, particle);
    u16 fieldFlags = data->mFieldFlags;
    particle->mVelocity.x = velocityX;
    particle->mVelocity.y = velocityY;
    particle->mVelocity.z = velocityZ;
    if (fieldFlags != 0) {
        nw::eft::FieldRandomData* fieldData = (nw::eft::FieldRandomData*)((u8*)data + data->mFieldOffset);
        if ((fieldFlags & 1) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldRandom(emitter, particle, fieldData);
        if ((data->mFieldFlags & 2) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldMagnet(emitter, particle, (nw::eft::FieldMagnetData*)fieldData);
        if ((data->mFieldFlags & 4) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldSpin(emitter, particle, (nw::eft::FieldSpinData*)fieldData);
        if ((data->mFieldFlags & 8) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldCollision(emitter, particle, (nw::eft::FieldCollisionData*)fieldData);
        if ((data->mFieldFlags & 16) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldConvergence(emitter, particle, (nw::eft::FieldConvergenceData*)fieldData);
        if ((data->mFieldFlags & 32) != 0) nw::eft::applyFieldPosAdd(emitter, particle, (nw::eft::FieldPosAddData*)fieldData);
    }
    transformVector(&particle->mWorldPosition, &particle->mMatrixSRT, &particle->mPosition);
    s32 scaleAge = particle->mAge;
    if (scaleAge > particle->mScaleStartFrame) {
        if (scaleAge > particle->mScaleEndFrame) {
            x3 = particle->mScaleEndVelocity.x + x3;
            scaleY = particle->mScaleEndVelocity.y + scaleY;
        }
    } else {
        x3 = particle->mScaleStartVelocity.x + x3;
        scaleY = particle->mScaleStartVelocity.y + scaleY;
    }
    nw::eft::EmitterController* controller = emitter->mController;
    particle->mAlpha = alpha;
    particle->mScale.x = x3;
    particle->mScale.y = scaleY;
    void* particleCallback = controller->mParticleCallback;
    if (particleCallback) ((void (*)(s32, s32))particleCallback)((s32)emitter, (s32)particle);
    f32 moveX = particle->mPosition.x - x2;
    f32 moveY = particle->mPosition.y - oldY;
    f32 moveZ = particle->mPosition.z - oldZ;
    bool sendsParticleMatrix = data->mSendsParticleMatrix;
    particle->mAge++;
    particle->mMoveDistance.x = moveX;
    particle->mMoveDistance.y = moveY;
    particle->mMoveDistance.z = moveZ;
    if (!sendsParticleMatrix) {
        sentVectorNum = data->mSendsMoveDirection;
        if (sentVectorNum != 0) {
            direction.x = moveX;
            direction.y = moveY;
            direction.z = moveZ;
            rotateVector(&direction, &particle->mMatrixSRT, &direction);
            command[27] = 0;
            command[28] = bits(direction.z);
            command[29] = bits(direction.y);
            command[30] = bits(direction.x);
            return 1;
        }
    } else {
        m = particle->mMatrixRT.m[0][2];
        f32 m2 = particle->mMatrixRT.m[0][1];
        f32 m3 = particle->mMatrixRT.m[0][0];
        f32 m4 = particle->mMatrixRT.m[1][2];
        f32 m5 = particle->mMatrixRT.m[1][1];
        f32 m6 = particle->mMatrixRT.m[1][0];
        f32 m7 = particle->mMatrixRT.m[2][2];
        f32 m8 = particle->mMatrixRT.m[2][1];
        f32 m9 = particle->mMatrixRT.m[2][0];
        command[27] = 0;
        command[31] = 0;
        command[35] = 0;
        (f32&)command[30] = m3;
        (f32&)command[32] = m4;
        (f32&)command[33] = m5;
        (f32&)command[34] = m6;
        (f32&)command[38] = m9;
        (f32&)command[36] = m7;
        (f32&)command[37] = m8;
        sentVectorNum = 3;
        (f32&)command[28] = m;
        (f32&)command[29] = m2;
    }
    return sentVectorNum;
}

// Like moveSimpleFollowPosition, with fluctuation, fields and the game's callback.
s32 nw::eft::moveComplexFollowPosition(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    sead::Vector3f direction;
    s32 sentVectorNum;
    f32 alphaVelocity;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    nw::eft::EmitterData* data = emitter->mData;
    f32 x = particle->mVelocity.x;
    f32 y = particle->mVelocity.y;
    f32 z = particle->mVelocity.z;
    f32 velocityResistance = data->mVelocityResistance;
    s32 age = particle->mAge;
    f32 alpha = particle->mAlpha;
    f32 x2 = particle->mPosition.x;
    f32 oldY = particle->mPosition.y;
    f32 oldZ = particle->mPosition.z;
    f32 x3 = particle->mScale.x;
    f32 scaleY = particle->mScale.y;
    if (age <= particle->mAlphaStartFrame) {
        alphaVelocity = particle->mAlphaStartVelocity;
    } else {
        if (age <= particle->mAlphaEndFrame) goto L1F;
        alphaVelocity = particle->mAlphaEndVelocity;
    }
    alpha = alphaVelocity + alpha;
L1F:;
    bool isGravityInWorld = data->mIsGravityInWorld;
    f32 m = emitter->mMatrixSRT.m[1][3];
    f32 m2 = emitter->mMatrixSRT.m[2][3];
    f32 m3 = emitter->mMatrixRT.m[0][3];
    f32 m4 = emitter->mMatrixRT.m[1][3];
    f32 m5 = emitter->mMatrixRT.m[2][3];
    particle->mMatrixSRT.m[0][3] = emitter->mMatrixSRT.m[0][3];
    particle->mMatrixSRT.m[1][3] = m;
    particle->mMatrixSRT.m[2][3] = m2;
    particle->mMatrixRT.m[0][3] = m3;
    particle->mMatrixRT.m[1][3] = m4;
    particle->mMatrixRT.m[2][3] = m5;
    if (!isGravityInWorld) {
        velocityX = data->mGravity.x + velocityResistance * x;
        velocityY = data->mGravity.y + velocityResistance * y;
        velocityZ = data->mGravity.z + velocityResistance * z;
    } else {
        f32 gravityX = data->mGravity.x;
        f32 gravityY = data->mGravity.y;
        f32 gravityZ = data->mGravity.z;
        velocityX = velocityResistance * x + (gravityX * particle->mMatrixRT.m[0][0] + gravityY * particle->mMatrixRT.m[1][0] + gravityZ * particle->mMatrixRT.m[2][0]);
        velocityY = velocityResistance * y + (gravityX * particle->mMatrixRT.m[0][1] + gravityY * particle->mMatrixRT.m[1][1] + gravityZ * particle->mMatrixRT.m[2][1]);
        velocityZ = velocityResistance * z + (gravityX * particle->mMatrixRT.m[0][2] + gravityY * particle->mMatrixRT.m[1][2] + gravityZ * particle->mMatrixRT.m[2][2]);
    }
    bool hasTextureAnim = data->mHasTextureAnim;
    particle->mPosition.x = x2 + x;
    particle->mPosition.y = oldY + y;
    particle->mPosition.z = oldZ + z;
    if (hasTextureAnim) nw::eft::calcTexturePattern(data, particle);
    if ((data->mFluctuationFlags & 1) != 0) nw::eft::applyFluctuation(emitter, particle);
    u16 fieldFlags = data->mFieldFlags;
    particle->mVelocity.x = velocityX;
    particle->mVelocity.y = velocityY;
    particle->mVelocity.z = velocityZ;
    if (fieldFlags != 0) {
        nw::eft::FieldRandomData* fieldData = (nw::eft::FieldRandomData*)((u8*)data + data->mFieldOffset);
        if ((fieldFlags & 1) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldRandom(emitter, particle, fieldData);
        if ((data->mFieldFlags & 2) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldMagnet(emitter, particle, (nw::eft::FieldMagnetData*)fieldData);
        if ((data->mFieldFlags & 4) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldSpin(emitter, particle, (nw::eft::FieldSpinData*)fieldData);
        if ((data->mFieldFlags & 8) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldCollision(emitter, particle, (nw::eft::FieldCollisionData*)fieldData);
        if ((data->mFieldFlags & 16) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldConvergence(emitter, particle, (nw::eft::FieldConvergenceData*)fieldData);
        if ((data->mFieldFlags & 32) != 0) nw::eft::applyFieldPosAdd(emitter, particle, (nw::eft::FieldPosAddData*)fieldData);
    }
    transformVector(&particle->mWorldPosition, &particle->mMatrixSRT, &particle->mPosition);
    s32 scaleAge = particle->mAge;
    if (scaleAge > particle->mScaleStartFrame) {
        if (scaleAge > particle->mScaleEndFrame) {
            x3 = particle->mScaleEndVelocity.x + x3;
            scaleY = particle->mScaleEndVelocity.y + scaleY;
        }
    } else {
        x3 = particle->mScaleStartVelocity.x + x3;
        scaleY = particle->mScaleStartVelocity.y + scaleY;
    }
    nw::eft::EmitterController* controller = emitter->mController;
    particle->mAlpha = alpha;
    particle->mScale.x = x3;
    particle->mScale.y = scaleY;
    void* particleCallback = controller->mParticleCallback;
    if (particleCallback) ((void (*)(s32, s32))particleCallback)((s32)emitter, (s32)particle);
    f32 moveX = particle->mPosition.x - x2;
    f32 moveY = particle->mPosition.y - oldY;
    f32 moveZ = particle->mPosition.z - oldZ;
    bool sendsParticleMatrix = data->mSendsParticleMatrix;
    particle->mAge++;
    particle->mMoveDistance.x = moveX;
    particle->mMoveDistance.y = moveY;
    particle->mMoveDistance.z = moveZ;
    if (!sendsParticleMatrix) {
        sentVectorNum = data->mSendsMoveDirection;
        if (sentVectorNum != 0) {
            direction.x = moveX;
            direction.y = moveY;
            direction.z = moveZ;
            rotateVector(&direction, &particle->mMatrixSRT, &direction);
            command[27] = 0;
            command[28] = bits(direction.z);
            command[29] = bits(direction.y);
            command[30] = bits(direction.x);
            return 1;
        }
    } else {
        f32 m6 = particle->mMatrixRT.m[0][2];
        f32 m7 = particle->mMatrixRT.m[0][1];
        f32 m8 = particle->mMatrixRT.m[0][0];
        f32 m9 = particle->mMatrixRT.m[1][2];
        f32 m10 = particle->mMatrixRT.m[1][1];
        f32 m11 = particle->mMatrixRT.m[1][0];
        f32 m12 = particle->mMatrixRT.m[2][2];
        f32 m13 = particle->mMatrixRT.m[2][1];
        f32 m14 = particle->mMatrixRT.m[2][0];
        command[27] = 0;
        command[31] = 0;
        command[35] = 0;
        (f32&)command[28] = m6;
        (f32&)command[29] = m7;
        (f32&)command[30] = m8;
        (f32&)command[32] = m9;
        (f32&)command[33] = m10;
        (f32&)command[34] = m11;
        (f32&)command[38] = m14;
        (f32&)command[36] = m12;
        (f32&)command[37] = m13;
        sentVectorNum = 3;
    }
    return sentVectorNum;
}

u32* nw::eft::writeRotateNoneColorAnim(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::calcColorAnim(emitter->mData, particle);
    f32 g = particle->mColor.g;
    f32 b = particle->mColor.b;
    f32 g2 = emitterSet->mColor.g;
    f32 b2 = emitterSet->mColor.b;
    f32 x5 = particle->mColor.r * emitterSet->mColor.r;
    command[1] = 0;
    command[2] = 0;
    command[3] = 0x3F800000;
    command[5] = 0;
    command[6] = 0x3F800000;
    command[7] = 0;
    command[9] = 0x3F800000;
    command[10] = 0;
    command[11] = 0;
    (f32&)*command = x5;
    (f32&)command[4] = g * g2;
    (f32&)command[8] = b * b2;
    return &command[12];
}

u32* nw::eft::writeRotateXYZColorAnim(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 angleX = particle->mAngularVelocity[0] + particle->mRotation[0];
    s32 angleZ = particle->mRotation[2] + particle->mAngularVelocity[2];
    s32 angleY = particle->mAngularVelocity[1] + particle->mRotation[1];
    nn::math::SinCosSample* sampleX = &sSinCosTable[((u32)angleX >> 0x18)];
    f32 cos = sampleX->mCos;
    f32 cosDelta = sampleX->mCosDelta;
    f32 sin = sampleX->mSin;
    f32 sinDelta = sampleX->mSinDelta;
    nn::math::SinCosSample* sampleZ = &sSinCosTable[((u32)angleZ >> 0x18)];
    particle->mRotation[0] = angleX;
    f32 rateX = (f32)(u32)(angleX & 0xFFFFFF) * 5.9604645e-8f;
    f32 rateZ = (f32)(u32)(angleZ & 0xFFFFFF) * 5.9604645e-8f;
    f32 rateY = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
    f32 sin2 = sampleZ->mSin;
    f32 sinDelta2 = sampleZ->mSinDelta;
    nn::math::SinCosSample* sampleY = &sSinCosTable[((u32)angleY >> 0x18)];
    f32 cos2 = sampleZ->mCos;
    f32 cosDelta2 = sampleZ->mCosDelta;
    particle->mRotation[1] = angleY;
    f32 cosX = cos + cosDelta * rateX;
    f32 sinZ = sin2 + sinDelta2 * rateZ;
    f32 sinX = sin + sinDelta * rateX;
    f32 cosZ = cos2 + cosDelta2 * rateZ;
    f32 sinY = sampleY->mSin + sampleY->mSinDelta * rateY;
    f32 cos3 = sampleY->mCos;
    f32 cosDelta3 = sampleY->mCosDelta;
    particle->mRotation[2] = angleZ;
    f32 x9 = cos3 + cosDelta3 * rateY;
    nw::eft::calcColorAnim(data, particle);
    f32 blue = particle->mColor.b * emitterSet->mColor.b;
    f32 green = particle->mColor.g * emitterSet->mColor.g;
    (f32&)*command = particle->mColor.r * emitterSet->mColor.r;
    (f32&)command[1] = sinX * sinZ + cosX * cosZ * sinY;
    (f32&)command[2] = sinX * sinY * cosZ - cosX * sinZ;
    (f32&)command[3] = x9 * cosZ;
    (f32&)command[4] = green;
    (f32&)command[5] = sinY * (cosX * sinZ) - sinX * cosZ;
    (f32&)command[6] = cosX * cosZ + sinX * sinY * sinZ;
    (f32&)command[7] = x9 * sinZ;
    (f32&)command[8] = blue;
    (f32&)command[11] = -sinY;
    (f32&)command[9] = cosX * x9;
    (f32&)command[10] = sinX * x9;
    return &command[12];
}

u32* nw::eft::writeRotateXColorAnim(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleX = particle->mRotation[0] + particle->mAngularVelocity[0];
    nw::eft::EmitterData* data = emitter->mData;
    particle->mRotation[0] = angleX;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleX >> 0x18)];
    f32 rate = (f32)(u32)(angleX & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinX = sample->mSin + sample->mSinDelta * rate;
    f32 cosX = sample->mCos + sample->mCosDelta * rate;
    nw::eft::calcColorAnim(data, particle);
    f32 green = particle->mColor.g * emitterSet->mColor.g;
    f32 blue = particle->mColor.b * emitterSet->mColor.b;
    (f32&)*command = particle->mColor.r * emitterSet->mColor.r;
    command[1] = 0;
    command[3] = 0x3F800000;
    command[2] = 0;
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

u32* nw::eft::writeRotateYColorAnim(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleY = particle->mRotation[1] + particle->mAngularVelocity[1];
    nw::eft::EmitterData* data = emitter->mData;
    particle->mRotation[1] = angleY;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleY >> 0x18)];
    f32 rate = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinY = sample->mSin + sample->mSinDelta * rate;
    f32 cosY = sample->mCos + sample->mCosDelta * rate;
    nw::eft::calcColorAnim(data, particle);
    f32 green = particle->mColor.g * emitterSet->mColor.g;
    f32 blue = particle->mColor.b * emitterSet->mColor.b;
    (f32&)*command = particle->mColor.r * emitterSet->mColor.r;
    (f32&)command[1] = sinY;
    command[2] = 0;
    (f32&)command[3] = cosY;
    (f32&)command[4] = green;
    command[5] = 0;
    command[6] = 0x3F800000;
    command[7] = 0;
    (f32&)command[8] = blue;
    (f32&)command[9] = cosY;
    command[10] = 0;
    (f32&)command[11] = -sinY;
    return &command[12];
}

u32* nw::eft::writeRotateZColorAnim(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 angleZ = particle->mRotation[2] + particle->mAngularVelocity[2];
    nw::eft::EmitterData* data = emitter->mData;
    particle->mRotation[2] = angleZ;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nn::math::SinCosSample* sample = &sSinCosTable[((u32)angleZ >> 0x18)];
    f32 rate = (f32)(u32)(angleZ & 0xFFFFFF) * 5.9604645e-8f;
    f32 sinZ = sample->mSin + sample->mSinDelta * rate;
    f32 cosZ = sample->mCos + sample->mCosDelta * rate;
    nw::eft::calcColorAnim(data, particle);
    f32 green = particle->mColor.g * emitterSet->mColor.g;
    f32 blue = particle->mColor.b * emitterSet->mColor.b;
    (f32&)*command = particle->mColor.r * emitterSet->mColor.r;
    command[1] = 0;
    (f32&)command[2] = -sinZ;
    (f32&)command[3] = cosZ;
    (f32&)command[4] = green;
    command[5] = 0;
    (f32&)command[8] = blue;
    (f32&)command[6] = cosZ;
    (f32&)command[7] = sinZ;
    command[9] = 0x3F800000;
    command[10] = 0;
    command[11] = 0;
    return &command[12];
}

// The particles start at random places on the box's sides and fly away from its center.
// The particles start at random places on the box's sides and fly away from its center.
// (The game leaves the direction of one that starts right at the center unset; it is 0 here.)
void nw::eft::emitBox(nw::eft::EmitterInstance* emitter)
{
    f32 directionY = 0.0f;
    f32 directionZ = 0.0f;
    f32 directionX = 0.0f;
    f32 x10;
    f32 y;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 sizeX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 sizeY = data->mVolumeSize.y * emitterSet->mVolumeScale.y;
        f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        emitterSet = (nw::eft::EmitterSet*)emitter;
        nw::eft::EmitterController* randomState = &emitterSet->mControllers[3];
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                particle->mMatrixSRT.m[2][1] = 0.0f;
                s32 axisRandom = randomState->mIntervalRatio;
                s32 sideRandom = axisRandom * 0x41C64E6D + 0x3039;
                randomState->mIntervalRatio = sideRandom * 0x41C64E6D + 0x3039;
                u16 randomIndex = field<u16>(randomState, 0x0);
                sead::Vector3f* sEmitterRandomVectors2 = sEmitterRandomVectors;
                field<u16>(randomState, 0x0) = randomIndex + 1;
                sead::Vector3f* randomVector = &sEmitterRandomVectors2[(randomIndex & ~0xFE00)];
                if ((u32)axisRandom >= 0x55555555) {
                    if ((u32)axisRandom >= (u32)(s32)(s32)0xAAAAAAAA) {
                        f32 x9 = randomVector->y * sizeY;
                        x10 = randomVector->z * sizeZ;
                        if ((u32)sideRandom < 0x7FFFFFFF) {
                            (f32&)particle->mSystem = sizeX;
                        } else {
                            (f32&)particle->mSystem = -sizeX;
                        }
                        (f32&)particle->mEmitterNum = x9;
                    } else {
                        f32 x11 = randomVector->x * sizeX;
                        x10 = randomVector->z * sizeZ;
                        if ((u32)sideRandom < 0x7FFFFFFF) {
                            (f32&)particle->mEmitterNum = sizeY;
                        } else {
                            (f32&)particle->mEmitterNum = -sizeY;
                        }
                        (f32&)particle->mSystem = x11;
                    }
                    (f32&)particle->mCreatedEmitterNum = x10;
                } else {
                    f32 x12 = randomVector->x;
                    y = randomVector->y;
                    if ((u32)sideRandom >= 0x7FFFFFFF) {
                        (f32&)particle->mCreatedEmitterNum = -sizeZ;
                        (f32&)particle->mSystem = x12 * sizeX;
                        (f32&)particle->mEmitterNum = y * sizeY;
                    } else {
                        (f32&)particle->mCreatedEmitterNum = sizeZ;
                        (f32&)particle->mSystem = x12 * sizeX;
                        (f32&)particle->mEmitterNum = y * sizeY;
                    }
                }
                f32 posX = flt((s32)particle->mSystem);
                f32 posY = flt(particle->mEmitterNum);
                f32 posZ = flt(particle->mCreatedEmitterNum);
                f32 length = __builtin_sqrtf(posX * posX + posY * posY + posZ * posZ);
                if (length > 0.0f) {
                    f32 inverseLength = 1.0f / length;
                    directionY = flt(particle->mEmitterNum) * inverseLength;
                    directionZ = posZ * inverseLength;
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

// The particles start at random places on a line along the emitter's Z axis.
void nw::eft::emitLine(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 emissionNum = data->mEmissionNum * emitter->mController->mEmissionRatio >> 8;
    if (emissionNum != 0) {
        f32 outwardSpeed = data->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 length = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        for (s32 i = 0; i < emissionNum; i++) {
            emitterSet = (nw::eft::EmitterSet*)sEmitterCalcSystem->allocParticle();
            nw::eft::EmitterSet* particle = emitterSet;
            if (particle) {
                s32 random = emitter->mRandom;
                particle->mMatrixSRT.m[1][2] = flt((s32)data);
                particle->mMatrixSRT.m[2][1] = 0.0f;
                (f32&)particle->mEmitters[4] = outwardSpeed;
                (f32&)particle->mSystem = 0.0f;
                (f32&)particle->mEmitterNum = 0.0f;
                (f32&)particle->mEmitters[2] = 0.0f;
                (f32&)particle->mEmitters[3] = 0.0f;
                emitter->mRandom = random * 0x41C64E6D + 0x3039;
                (f32&)particle->mCreatedEmitterNum = (f32)(u32)random * 2.3283064e-10f * length;
                nw::eft::initializeParticle(emitter, (nw::eft::PtclInstance*)particle);
            }
        }
    }
}
