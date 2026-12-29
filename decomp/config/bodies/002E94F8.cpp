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
