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
