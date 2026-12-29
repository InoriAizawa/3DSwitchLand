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
