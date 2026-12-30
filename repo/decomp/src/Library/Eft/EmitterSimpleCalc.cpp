#include "Library/Eft/EmitterSimpleCalc.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterComplexCalc.hpp"
#include "Library/Eft/EmitterVolume.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/LiveActor/SensorTypeByName.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nw/CompactCombinerCommand.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u32 sParticleBlendFuncs[4];
extern u32 sParticleDepthColorMasks[3];
extern u32 sParticleAlphaTests[3];
extern u32 sParticleDepthBufferReads[3];
extern u32 sParticleDepthBufferWrites[3];
extern u32 sParticleColorBufferReads[3];
extern void* sSimpleMoveFunctions[3];

u32* nw::eft::EmitterSimpleCalc::makeRenderStateCommand(u32* command, nw::eft::EmitterInstance* emitter)
{
    u32* fogCommand;
    u32* stateCommand;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    al::multMtx(&emitter->mMatrixRT, emitterSet->mMatrixRT, data->mMatrixRT);
    al::multMtx(&emitter->mMatrixSRT, emitterSet->mMatrixSRT, data->mMatrixSRT);
    f32 billboardValue = (f32)(u32)data->mBillboardType;
    f32 red = data->mConstantColor.x * emitterSet->mColor.r;
    f32 green = data->mConstantColor.y * emitterSet->mColor.g;
    f32 blue = data->mConstantColor.z * emitterSet->mColor.b;
    s32 fogMode = 0;
    if (!data->mSendsEmitterMatrix) {
        *command = (s32)(s32)0x80000004;
        command[1] = 0xF02C0;
        s32 billboardType = data->mBillboardType;
        f32 centerX = data->mRotationCenter.x;
        f32 centerY = data->mRotationCenter.y;
        command[2] = fogMode;
        (f32&)command[4] = billboardValue;
        (f32&)command[5] = centerY;
        (f32&)command[6] = centerX;
        if (billboardType == 3) {
            command[3] = 0x7F02C1;
            command[7] = 0x40400000;
        } else {
            if (billboardType != 4) {
                command[3] = (s32)data_003F02C1;
                stateCommand = &command[8];
                goto L4E;
            }
            command[3] = 0x7F02C1;
            command[7] = 0x40A00000;
            (f32&)command[8] = emitter->mMatrixRT.m[2][1];
            (f32&)command[9] = emitter->mMatrixRT.m[1][1];
            (f32&)command[10] = emitter->mMatrixRT.m[0][1];
        }
        stateCommand = &command[12];
    } else {
        f32 x14 = data->mRotationCenter.x;
        f32 y2 = data->mRotationCenter.y;
        command[3] = 0xFF02C1;
        command[2] = fogMode;
        *command = (s32)(s32)0x80000004;
        command[1] = 0xF02C0;
        stateCommand = &command[20];
        (f32&)command[4] = billboardValue;
        (f32&)command[5] = y2;
        (f32&)command[6] = x14;
        command[7] = fogMode;
        (f32&)command[8] = emitter->mMatrixRT.m[0][2];
        (f32&)command[9] = emitter->mMatrixRT.m[0][1];
        (f32&)command[10] = emitter->mMatrixRT.m[0][0];
        command[11] = fogMode;
        (f32&)command[12] = emitter->mMatrixRT.m[1][2];
        (f32&)command[13] = emitter->mMatrixRT.m[1][1];
        (f32&)command[14] = emitter->mMatrixRT.m[1][0];
        command[15] = fogMode;
        (f32&)command[16] = emitter->mMatrixRT.m[2][2];
        (f32&)command[17] = emitter->mMatrixRT.m[2][1];
        (f32&)command[18] = emitter->mMatrixRT.m[2][0];
    }
L4E:;
    *stateCommand = 1;
    stateCommand[1] = 0xF0111;
    stateCommand[2] = 1;
    stateCommand[3] = 0xF0111 & ~1;
    u32* textureCommand = &stateCommand[4];
    nn::gr::Texture* texture = data->mTexture;
    if (texture != sEmitterLastTexture) {
        *textureCommand = 0x11001;
        textureCommand[1] = 0xF0080;
        textureCommand[2] = field<s32>(texture, 0xAC);
        textureCommand[3] = 0xF0082;
        textureCommand[4] = field<s32>(texture, 0xA8);
        textureCommand[5] = 0xF0083;
        textureCommand[6] = field<s32>(texture, 0xB0);
        textureCommand[7] = 0xF0084;
        textureCommand[8] = texture->mUnit0.mAddress >> 3;
        textureCommand[9] = 0xF0085;
        textureCommand[10] = texture->mUnit0.mFormat;
        textureCommand[11] = 0xF008E;
        textureCommand = &textureCommand[12];
        sEmitterLastTexture = data->mTexture;
    }
    s32 blendType = data->mBlendType;
    if (blendType != sEmitterLastBlendType) {
        *textureCommand = sParticleBlendFuncs[blendType];
        textureCommand[1] = 0xF0101;
        textureCommand = &textureCommand[2];
        sEmitterLastBlendType = blendType;
    }
    s32 depthTestType = data->mDepthTestType;
    s32 constantColor = (u8)toUInt(red) | (u8)toUInt(green) << 8 | (u8)toUInt(blue) << 16;
    if (depthTestType != sEmitterLastDepthTestType) {
        s32 alphaTestType = data->mDepthTestType;
        *textureCommand = sParticleDepthColorMasks[depthTestType];
        textureCommand[1] = 0xF0107;
        s32 colorReadType = data->mDepthTestType;
        u32 alphaTest = sParticleAlphaTests[alphaTestType];
        textureCommand[3] = 0x30104;
        textureCommand[2] = alphaTest;
        s32 depthReadType = data->mDepthTestType;
        textureCommand[4] = sParticleColorBufferReads[colorReadType];
        textureCommand[5] = 0x10112;
        s32 depthWriteType = data->mDepthTestType;
        u32 depthBufferRead = sParticleDepthBufferReads[depthReadType];
        textureCommand[7] = 0x10114;
        textureCommand[6] = depthBufferRead;
        s32 lastDepthTestType = data->mDepthTestType;
        textureCommand[8] = sParticleDepthBufferWrites[depthWriteType];
        textureCommand[9] = 0x10115;
        textureCommand = &textureCommand[10];
        sEmitterLastDepthTestType = lastDepthTestType;
    }
    *textureCommand = 1;
    textureCommand[1] = 0xF0111;
    u32* combinerCommand = &textureCommand[4];
    textureCommand[2] = 1;
    textureCommand[3] = 0xF0111 & ~1;
    s32 combinerType = data->mCombinerType;
    if (combinerType == sEmitterLastCombinerType) {
        *combinerCommand = constantColor;
        combinerCommand[1] = 0xF00C3;
        fogCommand = &combinerCommand[2];
    } else {
        s32 lastCombinerType = data->mCombinerType;
        nw::eft::CompactCombinerCommand* combinerCommands = &sCompactCombinerCommands[combinerType];
        *combinerCommand = combinerCommands->mCommand[0];
        combinerCommand[1] = combinerCommands->mCommand[1];
        combinerCommand[2] = combinerCommands->mCommand[2];
        u32 combinerWord = combinerCommands->mCommand[3];
        combinerCommand[4] = constantColor;
        combinerCommand[3] = combinerWord;
        combinerCommand[5] = combinerCommands->mCommand[5];
        combinerCommand[6] = combinerCommands->mCommand[6];
        combinerCommand[7] = combinerCommands->mCommand[7];
        combinerCommand[8] = combinerCommands->mCommand[8];
        combinerCommand[9] = combinerCommands->mCommand[9];
        fogCommand = &combinerCommand[10];
        sEmitterLastCombinerType = lastCombinerType;
    }
    if ((s32)(data->mFlags & 128) != 0) fogMode = sEmitterFogMode;
    *fogCommand = fogMode;
    fogCommand[1] = 0x500E0;
    return &fogCommand[2];
}

u32* nw::eft::EmitterSimpleCalc::calcAndDraw(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum)
{
    nw::eft::PtclInstance* firstParticle;
    s32 batchNum;
    s32 particleNum;
    u32* stateEnd;
    nw::eft::PtclInstance* particle;
    u32* vertexCommand;
    s32 isEmitting;
    s32 attributeEnd;
    f32 y;
    f32 z;
    s32 frame;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::System* system = sEmitterCalcSystem;
    f32 fade = emitter->mFade;
    f32 fadeSpeed = emitter->mData->mFadeSpeed;
    if (emitterSet->mIsFade == 0) {
        f32 newFade = fade + fadeSpeed;
        isEmitting = 1;
        emitter->mFade = newFade;
        if (newFade > 1.0f) newFade = 1.0f;
        emitter->mFade = newFade;
    } else {
        isEmitting = !data->mStopsEmittingInFade ? 1 : 0;
        emitter->mFade = fade - fadeSpeed;
        if (fade - fadeSpeed <= 0.0f) goto L17;
    }
    frame = emitter->mFrame - emitterSet->mStartFrame;
    if (data->mEmissionEndFrame <= frame || isEmitting == 0) {
        if (!emitter->mParticles) goto L17;
    } else if (data->mEmissionStartFrame <= frame) {
        s32 intervalTimer = emitter->mIntervalTimer;
        if (emitter->mInterval * emitter->mController->mIntervalRatio >> 8 > intervalTimer) {
            emitter->mIntervalTimer = intervalTimer + 1;
        } else {
            s32 emissionPointNum = emitterSet->mEmissionPointNum;
            emitter->mIntervalTimer = 0;
            if (emissionPointNum > 0) {
                s32 i = 0;
                do {
                    nw::eft::PtclInstance* oldParticles = emitter->mParticles;
                    ((void (*)(s32))sEmissionFunctions[data->mVolumeType])((s32)emitter);
                    nw::eft::PtclInstance* newParticle = emitter->mParticles;
                    if (newParticle != oldParticles) {
                        s32 pointIndex = i * 3;
                        do {
                            sead::Vector3f* emissionPoints = emitterSet->mEmissionPoints;
                            newParticle->mPosition.x = field<f32>(emissionPoints, pointIndex * 4) + newParticle->mPosition.x;
                            newParticle->mPosition.y = field<f32>(emissionPoints, pointIndex * 4 + 0x4) + newParticle->mPosition.y;
                            newParticle->mPosition.z = field<f32>(emissionPoints, pointIndex * 4 + 0x8) + newParticle->mPosition.z;
                            newParticle = newParticle->mNext;
                        } while (newParticle != oldParticles);
                    }
                    i++;
                } while (emitterSet->mEmissionPointNum > i);
            } else {
                ((void (*)(s32))sEmissionFunctions[data->mVolumeType])((s32)emitter);
            }
            s32 random = emitter->mRandom;
            s32 randomInterval = data->mRandomInterval;
            emitter->mRandom = random * 0x41C64E6D + 0x3039;
            emitter->mInterval = random * (randomInterval >> 0x1F) + (randomInterval * 0 + (s32)(((s64)((u64)(u32)random * (u32)randomInterval)) >> 32)) + data->mInterval;
        }
    }
    firstParticle = emitter->mParticles;
    emitter->mFrame++;
    if (!firstParticle) goto LA0;
    stateEnd = makeRenderStateCommand(sEmitterCalcRenderer->useParticleShader(command), emitter);
    particle = emitter->mParticles;
    vertexCommand = stateEnd;
    batchNum = 0;
    particleNum = 0;
    if (particle) {
        do {
            if (particle->mLife > particle->mAge) {
                vertexCommand[1] = 0xF02C0;
                *vertexCommand = batchNum * 9 + 8 | (s32)0x80000000;
                s32 directionNum = ((s32 (*)(s32, s32, s32))sSimpleMoveFunctions[data->mFollowType])((s32)vertexCommand, (s32)emitter, (s32)particle);
                f32 scaleX = particle->mScale.x * emitterSet->mParticleScale.x;
                f32 scaleY = particle->mScale.y * emitterSet->mParticleScale.y;
                f32 alpha = particle->mAlpha * emitterSet->mColor.a * emitter->mFade;
                if (directionNum <= 0) {
                    f32 x21 = particle->mWorldPosition.x;
                    y = particle->mTextureScale.y;
                    s32 vertexStart = bits(sBillboardVertexStarts[data->mBillboardType]);
                    f32 x22 = particle->mTextureScale.x;
                    f32 y2 = particle->mWorldPosition.y;
                    z = particle->mWorldPosition.z;
                    f32 x23 = particle->mTextureOffset.x;
                    f32 y3 = particle->mTextureOffset.y;
                    vertexCommand[3] = 0x17F02C1;
                    (f32&)vertexCommand[7] = scaleY;
                    (f32&)vertexCommand[8] = scaleX;
                    (f32&)vertexCommand[9] = alpha;
                    vertexCommand[2] = vertexStart;
                    (f32&)vertexCommand[4] = z;
                    (f32&)vertexCommand[5] = y2;
                    (f32&)vertexCommand[6] = x21;
                    (f32&)vertexCommand[11] = y;
                    (f32&)vertexCommand[12] = x22;
                    (f32&)vertexCommand[13] = y3;
                    (f32&)vertexCommand[14] = x23;
                    attributeEnd = ((s32 (*)(s32, s32, s32))sRotationColorFunctions[data->mRotationType])((s32)&vertexCommand[15], (s32)emitter, (s32)particle);
                } else {
                    f32 z2 = particle->mWorldPosition.z;
                    s32 directionVertexStart = bits(sParticleVertexStarts[batchNum]);
                    f32 y4 = particle->mWorldPosition.y;
                    f32 x28 = particle->mWorldPosition.x;
                    f32 y5 = particle->mTextureScale.y;
                    f32 x29 = particle->mTextureScale.x;
                    f32 y6 = particle->mTextureOffset.y;
                    f32 x30 = particle->mTextureOffset.x;
                    (f32&)vertexCommand[7] = scaleY;
                    (f32&)vertexCommand[8] = scaleX;
                    vertexCommand[2] = directionVertexStart;
                    vertexCommand[3] = 0xF02C1 | (directionNum << 0x16) + 0x1700000;
                    (f32&)vertexCommand[9] = alpha;
                    (f32&)vertexCommand[4] = z2;
                    (f32&)vertexCommand[14] = x30;
                    (f32&)vertexCommand[5] = y4;
                    (f32&)vertexCommand[6] = x28;
                    (f32&)vertexCommand[11] = y5;
                    (f32&)vertexCommand[12] = x29;
                    (f32&)vertexCommand[13] = y6;
                    attributeEnd = ((s32 (*)(s32, s32, s32))sRotationColorFunctions[data->mRotationType])((s32)&vertexCommand[15], (s32)emitter, (s32)particle) + (directionNum << 4);
                }
                batchNum++;
                vertexCommand = (u32*)(attributeEnd + 4);
                if (batchNum == 8) {
                    vertexCommand[2] = 0;
                    vertexCommand[3] = 0xF0228 | 0xF0228 >> 16;
                    vertexCommand[6] = 0;
                    vertexCommand[7] = 0x8025E;
                    vertexCommand[4] = 1;
                    vertexCommand[5] = 0xF0231;
                    batchNum = 0;
                    vertexCommand[8] = 0;
                    vertexCommand[9] = 0x8025E;
                    *vertexCommand = 0x30;
                    vertexCommand[1] = 0xF0228;
                    vertexCommand = &vertexCommand[10];
                }
                particle = particle->mNext;
                particleNum++;
            } else {
                nw::eft::PtclInstance* headParticle = emitter->mParticles;
                particle->mData = NULL;
                nw::eft::PtclInstance* next = particle->mNext;
                if (headParticle != particle) {
                    if (next) next->mPrev = particle->mPrev;
                    particle->mPrev->mNext = particle->mNext;
                } else {
                    emitter->mParticles = next;
                    if (next) next->mPrev = NULL;
                }
                particle = particle->mNext;
            }
        } while (particle);
        if (batchNum != 0) {
            vertexCommand[1] = 0xF0228;
            *vertexCommand = batchNum * 6;
            vertexCommand[2] = 0;
            vertexCommand[3] = 0xF0228 | 0xF0228 >> 16;
            vertexCommand[4] = 1;
            vertexCommand[5] = 0xF0231;
            vertexCommand[6] = 0;
            vertexCommand[7] = 0x8025E;
            u32* lastCommand = &vertexCommand[8];
            vertexCommand = &vertexCommand[10];
            *lastCommand = 0;
            lastCommand[1] = 0x8025E;
        }
    }
    *outParticleNum = particleNum;
    return vertexCommand;
L17:;
    system->killEmitter(emitter);
LA0:;
    *outParticleNum = 0;
    return command;
}
