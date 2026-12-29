#include "Library/Eft/EmitterCompactCalc.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterSetBackup.hpp"
#include "Library/Eft/EmitterVolume.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/Eft/Resource.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nw/CompactCombinerCommand.hpp"
#include "Library/Nw/ResEmitterSet.hpp"
#include "Library/Nw/ResEmitterSetData.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern f32 sCompactGravityScale;
extern u32 sCompactBlendFuncs[4];
extern u32 sCompactDepthColorMasks[3];
extern u32 sCompactAlphaTests[3];
extern u32 sCompactDepthBufferReads[3];
extern u32 sCompactDepthBufferWrites[3];
extern u32 sCompactColorBufferReads[3];
extern s32 sCompactRandomSeed;

// A random number from 0 to 1.
f32 nw::eft::getRandomRate()
{
    s32 seed = sCompactRandomSeed * 0xFD43FD + 0xC39EC3;
    sCompactRandomSeed = seed;
    f32 rate = (f32)(seed & 0xFFFFFFF) * 3.7252903e-9f;
    while (rate < 0.0f) {
        rate += 1.0f;
    }
    while (rate > 1.0f) {
        rate -= 1.0f;
    }
    return rate;
}

// Puts the effect editor's emitters in the place of the loaded ones and starts the running effects again.
void nw::eft::Resource::bindEmitterSet(s32 emitterSetId, nw::eft::EmitterSetBackup* backup, nw::eft::ResEmitter* emitters, s32 emitterNum, const sead::SafeString& name, s32 userData)
{
    nw::eft::EmitterData* oldEmitters[9];
    nw::eft::ResEmitterSet* resEmitterSet = &mEmitterSets[emitterSetId];
    s32 oldEmitterNum = resEmitterSet->mEmitterNum;
    if (oldEmitterNum > 0) {
        s32 readNum = oldEmitterNum & 1;
        s32 index = 0;
        if (readNum == 1) {
            index = 1;
            oldEmitters[0] = resEmitterSet->mEmitters->mData;
        }
        while (readNum < oldEmitterNum) {
            readNum += 2;
            oldEmitters[index] = resEmitterSet->mEmitters[index].mData;
            oldEmitters[index + 1] = resEmitterSet->mEmitters[index + 1].mData;
            index += 2;
        }
    }
    backup->mData = resEmitterSet->mData;
    backup->mEmitterSetId = emitterSetId;
    backup->mResourceId = mResourceId;
    backup->mName = resEmitterSet->mName;
    backup->mEmitterNum = resEmitterSet->mEmitterNum;
    backup->mEmitters = resEmitterSet->mEmitters;
    backup->mUserData = resEmitterSet->mUserData;
    resEmitterSet->mEmitters = emitters;
    resEmitterSet->mEmitterNum = emitterNum;
    vcall<void>(&name, 0x8);
    (f32&)resEmitterSet->mName = flt((s32)name.mStringTop);
    resEmitterSet->mUserData = userData;
    mSystem->recreateEmitterSets((nw::eft::EmitterData**)oldEmitters, oldEmitterNum, mResourceId, emitterSetId, false);
}

// Also works out the emitter's matrices; only what differs from the last emitter is sent.
u32* nw::eft::EmitterCompactCalc::makeRenderStateCommand(u32* command, nw::eft::EmitterInstance* emitter)
{
    u32* result;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    al::multMtx(&emitter->mMatrixRT, emitterSet->mMatrixRT, data->mMatrixRT);
    al::multMtx(&emitter->mMatrixSRT, emitterSet->mMatrixSRT, data->mMatrixSRT);
    *command = 1;
    command[1] = 0xF0111;
    command[2] = 1;
    command[3] = 0xF0111 & ~1;
    u32* next = &command[4];
    f32 red = data->mConstantColor.x * emitterSet->mColor.r;
    f32 green = data->mConstantColor.y * emitterSet->mColor.g;
    f32 blue = data->mConstantColor.z * emitterSet->mColor.b;
    nn::gr::Texture* texture = data->mTexture;
    if (texture != sEmitterLastTexture) {
        *next = 0x11001;
        next[1] = 0xF0080;
        next[2] = field<s32>(texture, 0xAC);
        next[3] = 0xF0082;
        next[4] = field<s32>(texture, 0xA8);
        next[5] = 0xF0083;
        next[6] = field<s32>(texture, 0xB0);
        next[7] = 0xF0084;
        next[8] = texture->mUnit0.mAddress >> 3;
        next[9] = 0xF0085;
        next[10] = texture->mUnit0.mFormat;
        next[11] = 0xF008E;
        next = &next[12];
        sEmitterLastTexture = data->mTexture;
    }
    s32 blendType = data->mBlendType;
    if (blendType != sEmitterLastBlendType) {
        *next = sCompactBlendFuncs[blendType];
        next[1] = 0xF0101;
        next = &next[2];
        sEmitterLastBlendType = blendType;
    }
    s32 depthTestType = data->mDepthTestType;
    s32 constantColor = (u8)toUInt(red) | (u8)toUInt(green) << 8 | (u8)toUInt(blue) << 16;
    if (depthTestType != sEmitterLastDepthTestType) {
        u32 depthColorMask = sCompactDepthColorMasks[depthTestType];
        next[1] = 0xF0107;
        *next = depthColorMask;
        s32 depthTestType2 = data->mDepthTestType;
        u32 alphaTest = sCompactAlphaTests[depthTestType];
        next[3] = 0x30104;
        next[2] = alphaTest;
        u32 colorBufferRead = sCompactColorBufferReads[depthTestType2];
        s32 depthTestType3 = data->mDepthTestType;
        next[5] = 0x10112;
        next[4] = colorBufferRead;
        s32 depthTestType4 = data->mDepthTestType;
        next[6] = sCompactDepthBufferReads[depthTestType3];
        next[7] = 0x10114;
        s32 depthTestType5 = data->mDepthTestType;
        next[8] = sCompactDepthBufferWrites[depthTestType4];
        next[9] = 0x10115;
        next = &next[10];
        sEmitterLastDepthTestType = depthTestType5;
    }
    *next = 1;
    next[1] = 0xF0111;
    next[2] = 1;
    next[3] = 0xF0111 & ~1;
    u32* combinerCommand = &next[4];
    s32 combinerType = data->mCombinerType;
    if (combinerType == sEmitterLastCombinerType) {
        *combinerCommand = constantColor;
        combinerCommand[1] = 0xF00C3;
        result = &combinerCommand[2];
    } else {
        s32 combinerType2 = data->mCombinerType;
        nw::eft::CompactCombinerCommand* combinerTable = &sCompactCombinerCommands[combinerType];
        *combinerCommand = combinerTable->mCommand[0];
        combinerCommand[1] = combinerTable->mCommand[1];
        combinerCommand[2] = combinerTable->mCommand[2];
        u32 command2 = combinerTable->mCommand[3];
        combinerCommand[4] = constantColor;
        combinerCommand[3] = command2;
        combinerCommand[5] = combinerTable->mCommand[5];
        combinerCommand[6] = combinerTable->mCommand[6];
        combinerCommand[7] = combinerTable->mCommand[7];
        combinerCommand[8] = combinerTable->mCommand[8];
        combinerCommand[9] = combinerTable->mCommand[9];
        result = &combinerCommand[10];
        sEmitterLastCombinerType = combinerType2;
    }
    if ((s32)(data->mFlags & 128) == 0) {
        *result = 0;
        result[1] = 0x500E0;
        return &result[2];
    }
    *result = sEmitterFogMode;
    result[1] = 0x500E0;
    return &result[2];
}

u32* nw::eft::EmitterCompactCalc::calcAndDraw(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum)
{
    return calcAndDrawBody(command, emitter, outParticleNum);
}

u32* nw::eft::EmitterCompactCalc::calcAndDrawBody(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum)
{
    sead::Vector4f alphaAnim;
    sead::Vector4f emitterVelocity;
    sead::Vector4f time;
    sead::Vector4f rotateZ;
    sead::Vector4f scaleParam;
    sead::Vector4f scaleAnim;
    sead::Vector4f endColor;
    sead::Vector4f colorAnim;
    sead::Vector4f color;
    sead::Vector4f gravity;
    sead::Vector4f spreadVector;
    sead::Vector4f peakColor;
    s32 endFrame;
    s32 particleLife2;
    s32 lastEmissionFrame;
    s32 lastFrame;
    u32* result;
    s32 currentFrame;
    s32 loopFrame;
    f32 emitterVelocity2;
    f32 x17;
    f32 x18;
    f32 y;
    f32 z;
    s32 nextStopState;
    f32 x;
    s32 frame = emitter->mFrame;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;
    if (frame == 0) {
        s32 randomSeed = data->mRandomSeed;
        emitter->mVertexSetIndex = randomSeed;
        if (randomSeed == 0) {
            randomSeed = emitter->mRandom;
            emitter->mVertexSetIndex = randomSeed;
            emitter->mRandom = randomSeed * 0x41C64E6D + 0x3039;
        }
        s32 v = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)randomSeed)) >> 32) >> 1;
        emitter->mVertexSetIndex = randomSeed + (v - (v << 2));
    }
    f32 fade = emitter->mFade;
    if (emitterSet->mIsFade == 0) {
        x = fade + data->mFadeSpeed;
        emitter->mFade = x;
        if (x > 1.0f) x = 1.0f;
        emitter->mFade = x;
    } else {
        if (emitter->mStopFrame == -1 && data->mStopsEmittingInFade) {
            if (data->mEmissionEndFrame == 0x7FFFFFFF) {
                emitter->mStopFrame = emitter->mLoopFrame;
            } else {
                emitter->mStopFrame = frame;
            }
            emitter->mRestLife = data->mParticleLife;
        }
        f32 x2 = fade - data->mFadeSpeed;
        s32 v2 = emitter->mRestLife - 1;
        emitter->mFade = x2;
        emitter->mRestLife = v2;
        if (x2 <= 0.0f || (data->mFadeSpeed == 0.0f && v2 < 0)) {
            sEmitterCalcSystem->killEmitter(emitter);
            *outParticleNum = 0;
            result = command;
            return result;
        }
    }
    emitter->mLoopFrame++;
    emitter->mFrame = frame + 1;
    u32* next = makeRenderStateCommand(command, emitter);
    s32 drawnParticleNum = 0;
    s32 emissionEndFrame = data->mEmissionEndFrame;
    if (emissionEndFrame == 0x7FFFFFFF) {
        s32 particleLife = data->mParticleLife;
        s32 interval = data->mInterval;
        s32 stopState = emitter->mStopState;
        s32 cycleLength = interval * ((particleLife << 1) / interval + 2);
        if (particleLife > cycleLength) cycleLength = particleLife;
        s32 v6 = stopState;
        s32 v7 = 1;
        s32 v8 = cycleLength << 1;
        lastEmissionFrame = cycleLength - 1;
        if (v6 != v7) {
            v6 = stopState;
            v7 = 2;
        }
        endFrame = lastEmissionFrame;
        lastFrame = v8 - 2;
        if (v6 == v7) {
            s32 stopFrame = emitter->mStopFrame;
            if (stopFrame < lastEmissionFrame) lastEmissionFrame = stopFrame;
        }
    } else {
        s32 stopFrame2 = emitter->mStopFrame;
        lastEmissionFrame = emissionEndFrame;
        s32 emissionStartFrame = data->mEmissionStartFrame;
        if (stopFrame2 != -1) {
            endFrame = lastEmissionFrame;
            particleLife2 = data->mParticleLife;
            if (lastEmissionFrame <= stopFrame2) goto L68;
        } else {
            endFrame = lastEmissionFrame;
            particleLife2 = data->mParticleLife;
            if (stopFrame2 <= -1) goto L68;
        }
        lastEmissionFrame = stopFrame2;
    L68:;
        lastFrame = emissionStartFrame + emissionEndFrame + particleLife2;
        if (emitter->mFrame > lastFrame) {
            sEmitterCalcSystem->killEmitter(emitter);
            *outParticleNum = 0;
            result = next;
            return result;
        }
    }
    s32 emissionInterval = data->mInterval + 1;
    if (emissionInterval > lastEmissionFrame) emissionInterval = lastEmissionFrame;
    if (emissionEndFrame == 0x7FFFFFFF) {
        loopFrame = emitter->mLoopFrame;
        currentFrame = loopFrame;
        if (loopFrame > lastEmissionFrame) loopFrame = lastEmissionFrame;
    } else {
        s32 emissionStartFrame2 = data->mEmissionStartFrame;
        s32 v14 = emitter->mLoopFrame - emissionStartFrame2;
        currentFrame = v14;
        loopFrame = v14 > lastEmissionFrame - emissionStartFrame2 ? lastEmissionFrame - emissionStartFrame2 : v14;
    }
    f32 x7 = (f32)currentFrame;
    s32 v15 = loopFrame / emissionInterval;
    s32 emissionCount = loopFrame >= 0 ? v15 + 1 : v15;
    s32 particleLife3 = data->mParticleLife;
    s32 emissionNum = data->mEmissionNum;
    s32 v17 = loopFrame - particleLife3;
    if (v17 < 0) v17 = 0;
    s32 startVertex = emissionNum * (v17 / emissionInterval);
    time.x = x7;
    time.y = (f32)particleLife3;
    time.z = (f32)emissionInterval;
    time.w = 1.0f / (f32)emissionNum;
    f32 randomScaleRatio = data->mRandomScaleRatio;
    f32 x8 = data->mOutwardSpeed * emitter->mEmitterSet->mOutwardSpeedRatio;
    f32 x9 = data->mParticleScale.y * emitterSet->mParticleScale.y * (emitterSet->mEmissionScale.y * 288.0f);
    scaleParam.x = data->mParticleScale.x * emitterSet->mParticleScale.x * (emitterSet->mEmissionScale.x * 288.0f);
    scaleParam.y = x9;
    scaleParam.z = randomScaleRatio;
    scaleParam.w = x8;
    f32 x10 = emitterSet->mEmissionScale.x;
    f32 x11 = emitterSet->mParticleScale.x * 288.0f;
    f32 x12 = (f32)data->mScaleEndPercent * 0.01f;
    f32 x13 = data->mScaleStartChange.x * x10 * x11;
    f32 x14 = data->mScaleEndChange.x * x10 * x11;
    scaleAnim.x = (f32)data->mScaleStartPercent * 0.01f;
    scaleAnim.y = x12;
    scaleAnim.z = x13;
    scaleAnim.w = x14;
    f32 x15 = data->mDirectionSpeed * emitterSet->mDirectionSpeedRatio;
    if (!emitterSet->mHasDirection) {
        emitterVelocity2 = data->mDirection.x * x15;
        x17 = data->mDirection.y * x15;
        x18 = data->mDirection.z * x15;
        emitterVelocity.w = data->mRandomSpeedRatio * emitterSet->mRandomSpeedRatio;
    } else {
        emitterVelocity2 = emitterSet->mDirection.x * x15;
        x17 = emitterSet->mDirection.y * x15;
        x18 = emitterSet->mDirection.z * x15;
        emitterVelocity.w = data->mRandomSpeedRatio * emitterSet->mRandomSpeedRatio;
    }
    f32 x19 = emitterSet->mAddedVelocity.x;
    y = emitterSet->mAddedVelocity.y;
    z = emitterSet->mAddedVelocity.z;
    f32 x20 = x19 * emitterSet->mMatrixRT.m[0][1];
    f32 x21 = x19 * emitterSet->mMatrixRT.m[0][2];
    f32 x22 = y * emitterSet->mMatrixRT.m[1][1] + z * emitterSet->mMatrixRT.m[2][1];
    f32 x23 = y * emitterSet->mMatrixRT.m[1][2] + z * emitterSet->mMatrixRT.m[2][2];
    emitterVelocity.x = emitterVelocity2 + x19 * emitterSet->mMatrixRT.m[0][0] + (y * emitterSet->mMatrixRT.m[1][0] + z * emitterSet->mMatrixRT.m[2][0]);
    emitterVelocity.y = x17 + x20 + x22;
    emitterVelocity.z = x18 + x21 + x23;
    f32 z2 = data->mRandomVelocity.z;
    f32 velocityResistance = data->mVelocityResistance;
    copy<2>(&spreadVector, &data->mRandomVelocity);
    spreadVector.z = z2;
    spreadVector.w = velocityResistance;
    if (!data->mIsGravityInWorld) {
        f32 sCompactGravityScale2 = sCompactGravityScale;
        gravity.x = data->mGravity.x * sCompactGravityScale2;
        gravity.y = data->mGravity.y * sCompactGravityScale2;
        gravity.z = data->mGravity.z * sCompactGravityScale2;
    } else {
        f32 x24 = data->mGravity.x;
        f32 y2 = data->mGravity.y;
        f32 z3 = data->mGravity.z;
        f32 sCompactGravityScale3 = sCompactGravityScale;
        f32 x25 = (x24 * emitter->mMatrixRT.m[0][0] + y2 * emitter->mMatrixRT.m[1][0] + z3 * emitter->mMatrixRT.m[2][0]) * sCompactGravityScale3;
        f32 x26 = (x24 * emitter->mMatrixRT.m[0][1] + y2 * emitter->mMatrixRT.m[1][1] + z3 * emitter->mMatrixRT.m[2][1]) * sCompactGravityScale3;
        gravity.z = (x24 * emitter->mMatrixRT.m[0][2] + y2 * emitter->mMatrixRT.m[1][2] + z3 * emitter->mMatrixRT.m[2][2]) * sCompactGravityScale3;
        gravity.x = x25;
        gravity.y = x26;
    }
    gravity.w = (f32)data->mRandomParticleLife / (f32)data->mParticleLife;
    color.x = data->mColors[0].r;
    color.y = data->mColors[0].g;
    color.z = data->mColors[0].b;
    f32 x27 = data->mAlpha * emitter->mFade;
    color.w = x27;
    if ((s32)(data->mFlags & 0x100) == 0) {
        peakColor.x = data->mColors[0].r;
        peakColor.y = data->mColors[0].g;
        peakColor.z = data->mColors[0].b;
        peakColor.w = (f32)data->mColorPeakPercent * 0.01f;
        endColor.x = data->mColors[0].r;
        endColor.y = data->mColors[0].g;
        endColor.z = data->mColors[0].b;
        endColor.w = 1.0f / ((f32)(data->mColorEndPercent - data->mColorPeakPercent) * 0.01f);
    } else {
        peakColor.x = data->mColors[1].r;
        peakColor.y = data->mColors[1].g;
        peakColor.z = data->mColors[1].b;
        peakColor.w = (f32)data->mColorPeakPercent * 0.01f;
        endColor.x = data->mColors[2].r;
        endColor.y = data->mColors[2].g;
        endColor.z = data->mColors[2].b;
        endColor.w = 1.0f / ((f32)(data->mColorEndPercent - data->mColorPeakPercent) * 0.01f);
    }
    s32 colorStartPercent = data->mColorStartPercent;
    colorAnim.x = (f32)colorStartPercent * 0.01f;
    colorAnim.y = 1.0f / ((f32)(data->mColorPeakPercent - colorStartPercent) * 0.01f);
    colorAnim.z = (f32)data->mColorRepeatNum;
    colorAnim.w = 0.0f;
    f32 fade2 = emitter->mFade;
    f32 x28 = (f32)data->mAlphaStartPercent * 0.01f;
    f32 x29 = (f32)data->mAlphaEndPercent * 0.01f;
    f32 x30 = data->mAlphaStartChange * fade2;
    f32 x31 = data->mAlphaEndChange * fade2;
    alphaAnim.x = x28;
    alphaAnim.y = x29;
    alphaAnim.z = x30;
    alphaAnim.w = x31;
    if (x28 < 0.02f) {
        alphaAnim.x = 0.0f;
        color.w = x27 + x30;
        alphaAnim.z = 0.0f;
    }
    s32 rotationType = data->mRotationType;
    if (rotationType == 3 || rotationType == 8 || rotationType == 0xD) {
        rotateZ.x = -((f32)(u32)data->mParticleRotation[2] * 1.4629181e-9f);
        rotateZ.y = (f32)(u32)data->mRandomParticleRotation[2] * 1.4629181e-9f * -255.0f;
        rotateZ.z = -((f32)(u32)data->mAngularVelocity[2] * 1.4629181e-9f);
        rotateZ.w = (f32)(u32)data->mRandomAngularVelocity[2] * 1.4629181e-9f * -255.0f;
    } else {
        rotateZ.x = 0.0f;
        rotateZ.y = 0.0f;
        rotateZ.z = 0.0f;
        rotateZ.w = 0.0f;
    }
    if (data->mEmissionEndFrame == 0x7FFFFFFF) {
        s32 stopFrame3 = emitter->mStopFrame;
        if (stopFrame3 != -1) {
            s32 stopState2 = emitter->mStopState;
            if (stopState2 == 0) {
                nextStopState = stopFrame3 < endFrame ? 1 : 3;
            } else if (stopState2 == 1) {
                if (emitter->mLoopFrame <= endFrame) goto L210;
                nextStopState = 2;
            } else {
                if (stopState2 != 3 || emitter->mLoopFrame >= endFrame) goto L210;
                nextStopState = 4;
            }
            emitter->mStopState = nextStopState;
        }
    }
L210:;
    s32 particleNum = emissionNum * emissionCount - startVertex;
    if (emissionNum * emissionCount - startVertex > 0) {
        drawnParticleNum = particleNum;
        u32* drawCommand = sEmitterCalcRenderer->mCompactRenderer.begin(next);
        if (emitter->mStopState != 4) drawCommand = sEmitterCalcRenderer->mCompactRenderer.draw(drawCommand, emitter->mMatrixSRT, time, scaleParam, scaleAnim, emitterVelocity, spreadVector, gravity, color, peakColor, endColor, colorAnim, alphaAnim, rotateZ, emissionNum * emissionCount, startVertex, emitter->mVertexSetIndex);
        if (data->mEmissionEndFrame == 0x7FFFFFFF && emitter->mFrame > endFrame) {
            s32 stopState3 = emitter->mStopState;
            if (stopState3 != 2) {
                f32 x36 = time.x;
                s32 v23 = emissionInterval;
                f32 x37 = !(x36 > (f32)endFrame) ? x36 + (f32)endFrame : x36 - (f32)endFrame;
                s32 v24 = stopState3;
                s32 v25 = 3;
                if (v24 != v25) {
                    v24 = stopState3;
                    v25 = 4;
                }
                time.x = x37;
                if (v24 == v25) endFrame = emitter->mStopFrame - endFrame;
                s32 v26 = toInt(x37);
                if (v26 > endFrame) v26 = endFrame;
                s32 v27 = v26 / v23;
                s32 emissionNum2 = data->mEmissionNum;
                if (v26 >= 0) v27++;
                s32 endVertex = emissionNum2 * v27;
                s32 v29 = endFrame / emissionInterval * emissionNum2;
                drawnParticleNum = (s32)(v29 + ((u32)v29 >> 0x1F)) >> 1;
                if (endVertex >= 1) drawCommand = sEmitterCalcRenderer->mCompactRenderer.draw(drawCommand, emitter->mMatrixSRT, time, scaleParam, scaleAnim, emitterVelocity, spreadVector, gravity, color, peakColor, endColor, colorAnim, alphaAnim, rotateZ, endVertex, 0, emitter->mVertexSetIndex);
                s32 loopFrame2 = emitter->mLoopFrame;
                if (loopFrame2 > lastFrame) emitter->mLoopFrame = loopFrame2 - lastFrame;
            }
        }
        next = sEmitterCalcRenderer->mCompactRenderer.end(drawCommand);
    }
    *outParticleNum = drawnParticleNum;
    result = next;
    return result;
}

void nw::eft::EditorEmitterSet::bind(s32 backupIndex, nw::eft::Resource* resource, s32 emitterSetId)
{
    s32 emitterNum = 0;
    s32 index = emitterNum;
    for (s32 j = 32; j != 0; j--) {
        void* emitter = mEmitters[index];
        index++;
        if (emitter) emitterNum++;
    }
    resource->bindEmitterSet(emitterSetId, &mBackups[backupIndex], &mResEmitters[0], emitterNum, mName, mUserData);
}

void nw::eft::EditorEmitterSet::unbind(nw::eft::Resource* resource)
{
    for (s32 i = 0; (u32)i < 2; i++) {
        s32 backup = (s32)((u8*)this + i * 28);
        if (field<s32>(backup, 0x270) != 0) {
            nw::eft::System* system = mSystem;
            if (system) {
                nw::eft::Resource* boundResource = system->mResources[field<s32>(backup, 0x274)];
                if (boundResource == resource) {
                    boundResource->unbindEmitterSet((nw::eft::EmitterSetBackup*)(backup + 0x270), false, false);
                    nw::eft::ResEmitterSetData* data = mBackups[1].mData;
                    s32 iconName = (s32)(!data ? (void*)"ptcl_set.png" : field<s32>(data, 0x4) != unk3C4 ? (void*)"ptcl_set_bind_error.png" : (void*)"ptcl_set_bind.png");
                    const char* p = mName.cstr();
                    mEditorText.format("DispName =%s,Icon=%s,Order=%d,Class=PTCLEmitterSet", p, iconName, mOrder);
                }
            }
        }
    }
}

void nw::eft::EditorEmitterSet::setOrder(s32 order)
{
    mOrder = order;
    nw::eft::ResEmitterSetData* data = mBackups[1].mData;
    s32 iconName = (s32)(!data ? (void*)"ptcl_set.png" : field<s32>(data, 0x4) != unk3C4 ? (void*)"ptcl_set_bind_error.png" : (void*)"ptcl_set_bind.png");
    const char* p = mName.cstr();
    mEditorText.format("DispName =%s,Icon=%s,Order=%d,Class=PTCLEmitterSet", p, iconName, mOrder);
}

void nw::eft::fillRandomVertices(sead::Vector4f* vertices)
{
    f32 x17;
    f32 y2;
    f32 x18;
    f32 y;
    for (s32 i = 0; (u32)i < 3; i++) {
        s32 j = 0;
        sead::Vector4f* vertexSet = &vertices[i * 1024];
        do {
            sead::Vector4f* vertex = &vertexSet[j];
            vertex->x = nw::eft::getRandomRate() * 2.0f - 1.0f;
            vertex->y = nw::eft::getRandomRate() * 2.0f - 1.0f;
            f32 x5 = nw::eft::getRandomRate();
            f32 x8 = vertex->x;
            f32 x9 = x5 * 2.0f - 1.0f;
            y = vertex->y;
            vertex->z = x9;
            vertex->w = (f32)(u32)(0x3FF - j);
            if (__builtin_sqrtf(x8 * x8 + y * y + x9 * x9) > 1.0f) {
                do {
                    vertex->x = nw::eft::getRandomRate() * 2.0f - 1.0f;
                    vertex->y = nw::eft::getRandomRate() * 2.0f - 1.0f;
                    f32 x14 = nw::eft::getRandomRate();
                    x17 = vertex->x;
                    y2 = vertex->y;
                    x18 = x14 * 2.0f - 1.0f;
                    vertex->z = x18;
                } while (__builtin_sqrtf(x17 * x17 + y2 * y2 + x18 * x18) > 1.0f);
            }
            field<f32>(vertex, 0xC000) = nw::eft::getRandomRate() * 2.0f - 1.0f;
            field<f32>(vertex, 0xC004) = nw::eft::getRandomRate() * 2.0f - 1.0f;
            field<f32>(vertex, 0xC008) = nw::eft::getRandomRate() * 2.0f - 1.0f;
            field<f32>(vertex, 0xC00C) = nw::eft::getRandomRate();
            field<f32>(vertex, 0x18000) = nw::eft::getRandomRate();
            field<f32>(vertex, 0x18004) = nw::eft::getRandomRate();
            field<f32>(vertex, 0x18008) = nw::eft::getRandomRate();
            j++;
            field<f32>(vertex, 0x1800C) = nw::eft::getRandomRate();
        } while ((u32)j < 0x400);
    }
    s32 k = 0;
    s32 m = 0x400;
    do {
        s32 index = k;
        s32 indexEntry = (s32)((u8*)vertices + k * 2 + 0x24000);
        m--;
        k++;
        field<u16>(indexEntry, 0x0) = index;
    } while (m != 0);
    flushDataCache(vertices, 0x24800);
}

void func_002EF928(s32* a0)
{
    *a0 = 0;
}

void nw::eft::CompactRenderer::initShader(nn::gr::ShaderBinary* shaderBinary, s32 vertexShaderIndex, s32 geometryShaderIndex)
{
    mShader.setupBinary(shaderBinary, vertexShaderIndex, geometryShaderIndex);
    mShader.mPrimitiveMode = 3;
    mShader.searchBindSymbol(&mUserSymbol, "user");
    mShader.searchBindSymbol(&mProjSymbol, "proj");
    mShader.searchBindSymbol(&mViewSymbol, "view");
    mShader.searchBindSymbol(&mTimeSymbol, "time");
    mShader.searchBindSymbol(&mScaleParamSymbol, "scaleParam");
    mShader.searchBindSymbol(&mScaleAnimSymbol, "scaleAnm");
    mShader.searchBindSymbol(&mEmitterVelocitySymbol, "emitterVel");
    mShader.searchBindSymbol(&mSpreadVectorSymbol, "spreadVec");
    mShader.searchBindSymbol(&mGravitySymbol, "gravity");
    mShader.searchBindSymbol(&mColorSymbol, "color");
    mShader.searchBindSymbol(&mAlphaAnimSymbol, "alphaAnm");
    mShader.searchBindSymbol(&mRotateZSymbol, "rotateZ");
    mShader.searchBindSymbol(&mPeakColorSymbol, "colorPk");
    mShader.searchBindSymbol(&mEndColorSymbol, "colorEd");
    mShader.searchBindSymbol(&mColorAnimSymbol, "colorAnm");
    mShader.searchBindSymbol(&mPointViewportSymbol, "dmp_Point.viewport");
    mShader.searchBindSymbol(&mPointDistanceAttenuationSymbol, "dmp_Point.distanceAttenuation");
}

void nw::eft::CompactRenderer::initVertices()
{
    nn::gr::BindSymbol uv0Symbol;
    nn::gr::BindSymbol uv1Symbol;
    nn::gr::BindSymbol positionSymbol;
    positionSymbol.mName = NULL;
    positionSymbol.mShaderType = 0;
    uv0Symbol.mShaderType = 0;
    uv1Symbol.mShaderType = 0;
    positionSymbol.mSymbolType = 1;
    uv0Symbol.mSymbolType = 1;
    uv1Symbol.mSymbolType = 1;
    positionSymbol.mStart = 0xFF;
    uv0Symbol.mStart = 0xFF;
    uv1Symbol.mStart = 0xFF;
    positionSymbol.mEnd = 0xFF;
    uv0Symbol.mEnd = 0xFF;
    uv0Symbol.mName = NULL;
    uv1Symbol.mEnd = 0xFF;
    uv1Symbol.mName = NULL;
    nw::eft::fillRandomVertices(&mPositions[0]);
    for (s32 i = 0; (u32)i < 3; i++) {
        mShader.searchBindSymbol(&positionSymbol, "Position");
        s32 vertexSet = (s32)((u8*)this + i * 16384);
        nn::gr::Vertex* vertex = &mVertices[i];
        vertex->enableAttribute(positionSymbol, nngxGetPhysicalAddr((void*)(vertexSet + 0x129E4)), 0xF);
        mShader.searchBindSymbol(&uv0Symbol, "Uv0");
        vertex->enableAttribute(uv0Symbol, nngxGetPhysicalAddr((void*)(vertexSet + 0x1E9E4)), 0xF);
        mShader.searchBindSymbol(&uv1Symbol, "Uv1");
        vertex->enableAttribute(uv1Symbol, nngxGetPhysicalAddr((void*)(vertexSet + 0x2A9E4)), 0xF);
    }
    mIndexStream.mAddress = nngxGetPhysicalAddr((void*)mIndices);
    mIndexStream.mCount = 0x400;
}

u32* nw::eft::CompactRenderer::draw(u32* command, const sead::Matrix34f& emitterMatrix, const sead::Vector4f& time, const sead::Vector4f& scaleParam, const sead::Vector4f& scaleAnim, const sead::Vector4f& emitterVelocity, const sead::Vector4f& spreadVector, const sead::Vector4f& gravity, const sead::Vector4f& color, const sead::Vector4f& peakColor, const sead::Vector4f& endColor, const sead::Vector4f& colorAnim, const sead::Vector4f& alphaAnim, const sead::Vector4f& rotateZ, s32 endVertex, s32 startVertex, s32 vertexSetIndex)
{
    *command = mUserSymbol.mStart | (s32)0x80000000;
    command[1] = 0xF02C0;
    nn::gr::writeUniformMatrix34(&command[2], emitterMatrix, 0xBF02C1);
    f32 z = time.z;
    f32 w = time.w;
    command[16] = (s32)(s32)0x8000001C;
    command[17] = (s32)(s32)0x804F02C0;
    f32 w2 = scaleParam.w;
    f32 z2 = scaleParam.z;
    f32 y = scaleParam.y;
    f32 x5 = scaleParam.x;
    f32 x6 = scaleAnim.x;
    f32 y2 = scaleAnim.y;
    f32 z3 = scaleAnim.z;
    f32 w3 = scaleAnim.w;
    f32 x7 = emitterVelocity.x;
    f32 y3 = emitterVelocity.y;
    f32 z4 = emitterVelocity.z;
    f32 w4 = emitterVelocity.w;
    f32 x8 = time.x;
    f32 y4 = time.y;
    (f32&)command[18] = w;
    (f32&)command[19] = z;
    (f32&)command[20] = y4;
    (f32&)command[21] = x8;
    command[22] = (s32)(s32)0x8000001D;
    command[23] = (s32)(s32)0x804F02C0;
    (f32&)command[27] = x5;
    (f32&)command[24] = w2;
    (f32&)command[25] = z2;
    (f32&)command[26] = y;
    command[28] = (s32)(s32)0x8000001E;
    command[29] = (s32)(s32)0x804F02C0;
    (f32&)command[30] = w3;
    (f32&)command[31] = z3;
    (f32&)command[32] = y2;
    (f32&)command[33] = x6;
    command[34] = (s32)(s32)0x8000001F;
    command[35] = (s32)(s32)0x804F02C0;
    (f32&)command[36] = w4;
    (f32&)command[37] = z4;
    (f32&)command[38] = y3;
    (f32&)command[39] = x7;
    f32 x9 = spreadVector.x;
    f32 y5 = spreadVector.y;
    f32 z5 = spreadVector.z;
    f32 w5 = spreadVector.w;
    command[40] = (s32)(s32)0x80000020;
    command[41] = (s32)(s32)0x804F02C0;
    (f32&)command[42] = w5;
    (f32&)command[43] = z5;
    (f32&)command[44] = y5;
    (f32&)command[45] = x9;
    f32 x10 = gravity.x;
    f32 y6 = gravity.y;
    f32 z6 = gravity.z;
    f32 w6 = gravity.w;
    command[46] = (s32)(s32)0x80000021;
    command[47] = (s32)(s32)0x804F02C0;
    (f32&)command[48] = w6;
    (f32&)command[49] = z6;
    (f32&)command[50] = y6;
    (f32&)command[51] = x10;
    f32 x11 = color.x;
    f32 y7 = color.y;
    f32 z7 = color.z;
    f32 w7 = color.w;
    command[52] = (s32)(s32)0x80000022;
    command[53] = (s32)(s32)0x804F02C0;
    (f32&)command[54] = w7;
    (f32&)command[55] = z7;
    (f32&)command[56] = y7;
    (f32&)command[57] = x11;
    f32 x12 = alphaAnim.x;
    f32 y8 = alphaAnim.y;
    f32 z8 = alphaAnim.z;
    f32 w8 = alphaAnim.w;
    command[58] = (s32)(s32)0x80000023;
    command[59] = (s32)(s32)0x804F02C0;
    (f32&)command[60] = w8;
    (f32&)command[61] = z8;
    (f32&)command[62] = y8;
    (f32&)command[63] = x12;
    f32 x13 = rotateZ.x;
    f32 y9 = rotateZ.y;
    f32 z9 = rotateZ.z;
    f32 w9 = rotateZ.w;
    command[64] = (s32)(s32)0x80000024;
    command[65] = (s32)(s32)0x804F02C0;
    (f32&)command[66] = w9;
    (f32&)command[67] = z9;
    (f32&)command[68] = y9;
    (f32&)command[69] = x13;
    f32 x14 = peakColor.x;
    f32 y10 = peakColor.y;
    f32 z10 = peakColor.z;
    f32 w10 = peakColor.w;
    command[70] = (s32)(s32)0x80000025;
    command[71] = (s32)(s32)0x804F02C0;
    (f32&)command[72] = w10;
    (f32&)command[73] = z10;
    (f32&)command[74] = y10;
    (f32&)command[75] = x14;
    command[76] = (s32)(s32)0x80000026;
    command[77] = (s32)(s32)0x804F02C0;
    command[78] = bits(endColor.w);
    f32 y11 = endColor.y;
    f32 x15 = endColor.x;
    f32 w11 = colorAnim.w;
    f32 z11 = colorAnim.z;
    f32 y12 = colorAnim.y;
    f32 x16 = colorAnim.x;
    (f32&)command[79] = endColor.z;
    (f32&)command[80] = y11;
    (f32&)command[81] = x15;
    command[82] = (s32)(s32)0x80000027;
    command[83] = (s32)(s32)0x804F02C0;
    (f32&)command[84] = w11;
    (f32&)command[87] = x16;
    (f32&)command[85] = z11;
    (f32&)command[86] = y12;
    mIndexStream.mCount = endVertex - startVertex;
    nn::gr::Vertex* vertex = &mVertices[vertexSetIndex];
    mIndexStream.mAddress = nngxGetPhysicalAddr((u8*)this + -endVertex * 2 + 0x371E4);
    if ((u32)mIndexStream.mCount >= 0x400) mIndexStream.mCount = 0x3FF;
    s32 enableCommandNum = vertex->mEnableCommandNum;
    if (enableCommandNum == 0) {
        enableCommandNum = (s32)((u8*)vertex->makeEnableCommand(&vertex->mEnableCommand[0]) + -(s32)vertex - 0x4) >> 2;
        vertex->mEnableCommandNum = enableCommandNum;
    }
    memcpy(&command[88], (void*)vertex->mEnableCommand, enableCommandNum << 2);
    return vertex->makeDrawCommand(&command[vertex->mEnableCommandNum + 88], mIndexStream);
}

void nw::eft::CompactRenderer::init(nw::eft::Renderer* renderer, nn::gr::ShaderBinary* shaderBinary, s32 vertexShaderIndex, s32 geometryShaderIndex)
{
    mRenderer = renderer;
    initShader(shaderBinary, vertexShaderIndex, geometryShaderIndex);
    initVertices();
    mShaderCommandSize = (s32)((u8*)mShader.makeFullCommand(&mShaderCommand[0]) + -(s32)this - 0x388A0);
    mResetCommand[0] = 0;
    mResetCommand[1] = 0xF0201;
    mResetCommand[2] = 0;
    mResetCommand[3] = 0xF0201 ^ 0x398A0 >> 16;
    __aeabi_memclr(&mResetCommand[4], 0x98);
    mResetCommand[5] = (s32)(s32)0x823F0203;
    u32* stateCommand = &mResetCommand[42];
    s32 i = 0;
    s32 j = 0xC;
    do {
        j--;
        stateCommand[1] = (s32)(s32)0x803F0232;
        stateCommand[2] = 0;
        stateCommand[3] = 0;
        stateCommand[4] = 0;
        *stateCommand = i;
        i++;
        stateCommand[5] = 0;
        stateCommand = &stateCommand[6];
    } while (j != 0);
    mResetCommandSize = (s32)this - (s32)this + 0x1C8;
}

u32* nw::eft::CompactRenderer::begin(u32* command)
{
    u32* next = command;
    nw::eft::Renderer* renderer = mRenderer;
    if (renderer->mShaderType != 2) {
        renderer->mShaderType = 2;
        *next = mPointViewportSymbol.mStart | (s32)0x80000000;
        next[1] = (s32)(s32)0x804F0290;
        next[2] = bits(sPointViewport.w);
        next[3] = bits(sPointViewport.z);
        next[4] = bits(sPointViewport.y);
        next[5] = bits(sPointViewport.x);
        memcpy(&next[6], (void*)mShaderCommand, mShaderCommandSize);
        void* resetCommand = (u8*)next + (mShaderCommandSize & ~3) + 0x18;
        memcpy(resetCommand, (void*)mResetCommand, mResetCommandSize);
        next = (u32*)((u8*)resetCommand + (mResetCommandSize & ~3));
    }
    return next;
}

u32* nw::eft::CompactRenderer::end(u32* command)
{
    memcpy(command, (void*)mResetCommand, mResetCommandSize);
    return (u32*)((u8*)command + (mResetCommandSize & ~3));
}
