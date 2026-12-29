#include "Library/Eft/EmitterComplexCalc.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterSimpleCalc.hpp"
#include "Library/Eft/EmitterVolume.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/Eft/PtclStripeCtor.hpp"
#include "Library/LiveActor/SensorTypeByName.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/CompactCombinerCommand.hpp"
#include "Library/Nw/FieldRandomData.hpp"
#include "Library/Nw/StripeHistory.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sChildMoveGuard;
extern u32 sChildBlendFuncs[4];
extern u32 sChildDepthColorMasks[3];
extern u32 sChildAlphaTests[3];
extern u32 sChildDepthBufferReads[3];
extern u32 sChildDepthBufferWrites[3];
extern u32 sChildColorBufferReads[3];
extern void* sChildRotationFunctions[5];
extern void* sComplexMoveFunctions[3];
extern sead::Vector3f sChildMove;

void nw::eft::System::freeStripe(nw::eft::PtclStripe* stripe)
{
    s32 groupId = stripe->mGroupId;
    field<s32>(stripe, (0x2610 | 0x2610 >> 0xB)) = 0;
    s32 groupSlot = (s32)((u8*)this + groupId * 4);
    nw::eft::PtclStripe* next = stripe->mNext;
    if ((u32)field<s32>(groupSlot, 0x428) != (u32)(s32)stripe) {
        if (next) next->mPrev = stripe->mPrev;
        stripe->mPrev->mNext = stripe->mNext;
        return;
    }
    field<s32>(groupSlot, 0x428) = (s32)next;
    if (next) next->mPrev = NULL;
}

u32* nw::eft::EmitterComplexCalc::calcAndDrawChildren(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum)
{
    f32 m;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    u32* firstCommand = makeChildRenderStateCommand(command, emitter);
    nw::eft::PtclInstance* child = emitter->mChildren;
    u32* currentCommand = firstCommand;
    s32 quadNum = 0;
    s32 childNum = 0;
    if (child) {
        do {
            if (child->mAge < child->mLife) {
                if ((data->mChildFlags & 64) != 0) {
                    copyMatrix(&child->mMatrixSRT, &emitter->mMatrixSRT);
                    copyMatrix(&child->mMatrixRT, &emitter->mMatrixRT);
                }
                f32 prevX = child->mPosition.x;
                f32 prevY = child->mPosition.y;
                f32 prevZ = child->mPosition.z;
                if ((data->mChildFlags & 0x100) == 0) {
                    f32 newVelocityY = child->mVelocity.y + data->mChildGravity.y;
                    f32 newVelocityZ = child->mVelocity.z + data->mChildGravity.z;
                    child->mVelocity.x += data->mChildGravity.x;
                    child->mVelocity.y = newVelocityY;
                    child->mVelocity.z = newVelocityZ;
                } else {
                    f32 gravityX = data->mChildGravity.x;
                    f32 gravityY = data->mChildGravity.y;
                    f32 gravityZ = data->mChildGravity.z;
                    f32 worldVelocityY = child->mVelocity.y + (gravityX * child->mMatrixRT.m[0][1] + gravityY * child->mMatrixRT.m[1][1] + gravityZ * child->mMatrixRT.m[2][1]);
                    f32 worldVelocityZ = child->mVelocity.z + (gravityX * child->mMatrixRT.m[0][2] + gravityY * child->mMatrixRT.m[1][2] + gravityZ * child->mMatrixRT.m[2][2]);
                    child->mVelocity.x = child->mVelocity.x + (gravityX * child->mMatrixRT.m[0][0] + gravityY * child->mMatrixRT.m[1][0] + gravityZ * child->mMatrixRT.m[2][0]);
                    child->mVelocity.y = worldVelocityY;
                    child->mVelocity.z = worldVelocityZ;
                }
                child->mVelocity.setMul(child->mVelocity, data->mChildVelocityResistance);
                child->mPosition.setAdd(child->mPosition, child->mVelocity);
                if ((data->mChildFlags & 0x800) != 0) {
                    nw::eft::FieldRandomData* fieldData = (nw::eft::FieldRandomData*)((u8*)data + data->mFieldOffset);
                    if ((data->mFieldFlags & 1) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldRandom(emitter, child, fieldData);
                    if ((data->mFieldFlags & 2) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldMagnet(emitter, child, (nw::eft::FieldMagnetData*)fieldData);
                    if ((data->mFieldFlags & 4) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldSpin(emitter, child, (nw::eft::FieldSpinData*)fieldData);
                    if ((data->mFieldFlags & 8) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldCollision(emitter, child, (nw::eft::FieldCollisionData*)fieldData);
                    if ((data->mFieldFlags & 16) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldConvergence(emitter, child, (nw::eft::FieldConvergenceData*)fieldData);
                    if ((data->mFieldFlags & 32) != 0) nw::eft::applyFieldPosAdd(emitter, child, (nw::eft::FieldPosAddData*)fieldData);
                }
                transformVector(&child->mWorldPosition, &child->mMatrixSRT, &child->mPosition);
                s32 age = child->mAge;
                if (age >= data->mChildFadeInFrameNum) {
                    if (age >= data->mChildFadeOutStartFrame) child->mAlpha += child->mAlphaEndVelocity;
                } else {
                    child->mAlpha += child->mAlphaStartVelocity;
                }
                if (age >= data->mChildScaleStartFrame) {
                    child->mScale.x += child->mScaleStartVelocity.x;
                    child->mScale.y += child->mScaleStartVelocity.y;
                }
                void* childCallback = emitter->mController->mChildCallback;
                if (childCallback) ((void (*)(s32, s32))childCallback)((s32)emitter, (s32)child);
                f32 setAlpha = emitterSet->mColor.a;
                child->mAge++;
                f32 width = child->mScale.x * emitterSet->mParticleScale.x;
                f32 height = child->mScale.y * emitterSet->mParticleScale.y;
                f32 offsetU = child->mTextureOffset.x;
                f32 offsetV = child->mTextureOffset.y;
                f32 scaleU = child->mTextureScale.x;
                f32 scaleV = child->mTextureScale.y;
                f32 alpha = child->mAlpha * setAlpha * emitter->mFade;
                f32 worldX = child->mWorldPosition.x;
                f32 worldY = child->mWorldPosition.y;
                f32 worldZ = child->mWorldPosition.z;
                currentCommand[1] = 0xF02C0;
                *currentCommand = quadNum * 9 + 8 | (s32)0x80000000;
                (f32&)currentCommand[4] = worldZ;
                (f32&)currentCommand[5] = worldY;
                (f32&)currentCommand[6] = worldX;
                (f32&)currentCommand[7] = height;
                (f32&)currentCommand[8] = width;
                (f32&)currentCommand[9] = alpha;
                (f32&)currentCommand[11] = scaleV;
                (f32&)currentCommand[12] = scaleU;
                (f32&)currentCommand[13] = offsetV;
                (f32&)currentCommand[14] = offsetU;
                ((void (*)(s32, s32, s32))sChildRotationFunctions[data->mChildRotationType])((s32)&currentCommand[15], (s32)emitter, (s32)child);
                if ((data->mChildFlags & 0x200) == 0) {
                    s32 childBillboardType = data->mChildBillboardType;
                    if (childBillboardType == 3 || childBillboardType == 4) {
                        if ((sChildMoveGuard & 1) == 0 && __cxa_guard_acquire(&sChildMoveGuard)) {
                        }
                        f32 moveX = child->mPosition.x - prevX;
                        f32 moveY = child->mPosition.y - prevY;
                        sChildMove.z = child->mPosition.z - prevZ;
                        sChildMove.x = moveX;
                        sChildMove.y = moveY;
                        rotateVector(&sChildMove, &child->mMatrixSRT, &sChildMove);
                        currentCommand[27] = 0;
                        currentCommand[28] = bits(sChildMove.z);
                        currentCommand[29] = bits(sChildMove.y);
                        currentCommand[30] = bits(sChildMove.x);
                        currentCommand[2] = bits(sParticleVertexStarts[quadNum]);
                        currentCommand[3] = 0x1BF02C1;
                        currentCommand = &currentCommand[32];
                    } else {
                        currentCommand[2] = bits(sBillboardVertexStarts[childBillboardType]);
                        currentCommand[3] = 0x17F02C1;
                        currentCommand = &currentCommand[28];
                    }
                } else {
                    currentCommand[27] = 0;
                    m = child->mMatrixRT.m[0][2];
                    f32 m2 = child->mMatrixRT.m[0][1];
                    f32 m3 = child->mMatrixRT.m[0][0];
                    f32 m4 = child->mMatrixRT.m[1][2];
                    f32 m5 = child->mMatrixRT.m[1][1];
                    f32 m6 = child->mMatrixRT.m[1][0];
                    f32 m7 = child->mMatrixRT.m[2][2];
                    f32 m8 = child->mMatrixRT.m[2][1];
                    f32 m9 = child->mMatrixRT.m[2][0];
                    currentCommand[31] = 0;
                    currentCommand[35] = 0;
                    (f32&)currentCommand[28] = m;
                    (f32&)currentCommand[29] = m2;
                    (f32&)currentCommand[30] = m3;
                    (f32&)currentCommand[32] = m4;
                    (f32&)currentCommand[33] = m5;
                    (f32&)currentCommand[34] = m6;
                    (f32&)currentCommand[38] = m9;
                    (f32&)currentCommand[36] = m7;
                    (f32&)currentCommand[37] = m8;
                    currentCommand[2] = bits(sParticleVertexStarts[quadNum]);
                    currentCommand[3] = 0x23F02C1;
                    currentCommand = &currentCommand[40];
                }
                quadNum++;
                if (quadNum == 8) {
                    currentCommand[2] = 0;
                    currentCommand[3] = 0xF022F;
                    currentCommand[6] = 0;
                    currentCommand[7] = 0x8025E;
                    currentCommand[4] = 1;
                    currentCommand[5] = 0xF0231;
                    currentCommand[8] = 0;
                    currentCommand[9] = 0x8025E;
                    *currentCommand = 0x30;
                    currentCommand[1] = 0xF0228;
                    quadNum = 0;
                    currentCommand = &currentCommand[10];
                }
                child = child->mNext;
                childNum++;
            } else {
                nw::eft::PtclInstance* firstChild = emitter->mChildren;
                child->mData = NULL;
                if (firstChild != child) {
                    nw::eft::PtclInstance* next = child->mNext;
                    if (next) next->mPrev = child->mPrev;
                    child->mPrev->mNext = child->mNext;
                } else {
                    nw::eft::PtclInstance* newFirst = child->mNext;
                    emitter->mChildren = newFirst;
                    if (newFirst) newFirst->mPrev = NULL;
                }
                child = child->mNext;
            }
        } while (child);
        if (quadNum != 0) {
            currentCommand[1] = 0xF0228;
            *currentCommand = quadNum * 6;
            currentCommand[2] = 0;
            currentCommand[3] = 0xF022F;
            currentCommand[6] = 0;
            currentCommand[7] = 0x8025E;
            currentCommand[8] = 0;
            currentCommand[9] = 0x8025E;
            currentCommand[4] = 1;
            currentCommand[5] = 0xF0231;
            currentCommand = &currentCommand[10];
        }
    }
    *outParticleNum = childNum;
    return currentCommand;
}

void nw::eft::EmitterComplexCalc::calcStripeAndEmitChildren(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    s32 b5c[12];
    f32 z;
    sead::Matrix34f* historyMatrix;
    sead::Matrix34f* sourceMatrix;
    sead::Matrix34f* childMatrix;
    sead::Matrix34f* parentMatrix;
    s32 nextChildIndex;
    nw::eft::EmitterData* data = emitter->mData;
    s32 age = particle->mAge - 1;
    if (data->mBillboardType == 5) {
        s32 stripeData = (s32)((u8*)data + data->mStripeOffset);
        if (age == 0) particle->mStripe = sEmitterCalcSystem->allocStripe(emitter, particle);
        nw::eft::PtclStripe* stripe = particle->mStripe;
        if (stripe) {
            s32 rear = stripe->mRear;
            nw::eft::StripeHistory* history = &stripe->mHistory[rear];
            if ((data->mStripeFlags & 1) == 0) {
                history->mPosition = particle->mWorldPosition;
                historyMatrix = &history->mEmitterMatrixSRT;
                sourceMatrix = &emitter->mMatrixSRT;
            } else {
                history->mPosition = particle->mPosition;
                historyMatrix = &history->mEmitterMatrixSRT;
                sourceMatrix = &sIdentityMatrix34;
            }
            copyMatrix(historyMatrix, sourceMatrix);
            history->mScale = particle->mScale.x * emitter->mEmitterSet->mParticleScale.x;
            s32 newRear = stripe->mRear;
            if (newRear != stripe->mFront) {
                s32 prevIndex = newRear - 1;
                if (prevIndex < 0) prevIndex = field<s32>(stripeData, 0x4) - 1;
                nw::eft::StripeHistory* prevHistory = &stripe->mHistory[prevIndex];
                if (age >= 2) {
                    ((sead::Vector3f*)((s32)b5c + 0x18))->setSub(history->mPosition, prevHistory->mPosition);
                    copy<3>((void*)((s32)b5c + 0x24), (void*)((s32)b5c + 0x18));
                    ((sead::Vector3f*)((s32)b5c + 0x24))->normalize();
                    ((sead::Vector3f*)((s32)b5c + 0x18))->setSub(*(sead::Vector3f*)((s32)b5c + 0x24), stripe->mSmoothedDirection);
                    copy<3>((void*)((s32)b5c + 0xC), (void*)((s32)b5c + 0x18));
                    ((sead::Vector3f*)((s32)b5c + 0x18))->setMul(*(sead::Vector3f*)((s32)b5c + 0xC), field<f32>(stripeData, 0x1C));
                    copy<3>(b5c, (void*)((s32)b5c + 0x18));
                    stripe->mSmoothedDirection.setAdd(stripe->mSmoothedDirection, *(sead::Vector3f*)b5c);
                    stripe->mSmoothedDirection.normalize();
                } else {
                    ((sead::Vector3f*)b5c)->setSub(history->mPosition, prevHistory->mPosition);
                    f32 directionY = field<f32>(b5c, 0x4);
                    f32 directionZ = field<f32>(b5c, 0x8);
                    stripe->mSmoothedDirection.x = field<f32>(b5c, 0x0);
                    stripe->mSmoothedDirection.y = directionY;
                    stripe->mSmoothedDirection.z = directionZ;
                    stripe->mSmoothedDirection.normalize();
                }
                s32 stripeType = field<s32>(stripeData, 0x0);
                if (stripeType == 2) {
                    f32 scale = prevHistory->mScale;
                    f32 edgeX = history->mEmitterMatrixSRT.m[0][1] * scale;
                    f32 edgeY = history->mEmitterMatrixSRT.m[1][1] * scale;
                    history->mDirection.z = history->mEmitterMatrixSRT.m[2][1] * scale;
                    history->mDirection.x = edgeX;
                    history->mDirection.y = edgeY;
                } else {
                    if (stripeType == 1) {
                        f32 upY = history->mEmitterMatrixSRT.m[1][1];
                        f32 upZ = history->mEmitterMatrixSRT.m[2][1];
                        field<s32>(b5c, 0xC) = bits(history->mEmitterMatrixSRT.m[0][1]);
                        field<f32>(b5c, 0x10) = upY;
                        field<f32>(b5c, 0x14) = upZ;
                        copy<3>((void*)((s32)b5c + 0x18), &stripe->mSmoothedDirection);
                        crossProduct((sead::Vector3f*)b5c, (sead::Vector3f*)((s32)b5c + 0xC), (sead::Vector3f*)((s32)b5c + 0x18));
                        ((sead::Vector3f*)b5c)->normalize();
                        ((sead::Vector3f*)b5c)->setMul(*(sead::Vector3f*)b5c, prevHistory->mScale);
                        history->mDirection.x = field<f32>(b5c, 0x0);
                        history->mDirection.y = field<f32>(b5c, 0x4);
                        z = field<f32>(b5c, 0x8);
                    } else {
                        history->mDirection.x = stripe->mSmoothedDirection.x;
                        history->mDirection.y = stripe->mSmoothedDirection.y;
                        z = stripe->mSmoothedDirection.z;
                    }
                    history->mDirection.z = z;
                }
            }
            s32 nextRear = stripe->mRear + 1;
            stripe->mRear = nextRear;
            if (nextRear >= field<s32>(stripeData, 0x4)) stripe->mRear = 0;
            s32 front = stripe->mFront;
            if (stripe->mRear == front) {
                stripe->mFront = front + 1;
                if (front + 1 >= field<s32>(stripeData, 0x4)) stripe->mFront = 0;
            }
            s32 historyNum = stripe->mHistoryNum + 1;
            stripe->mHistoryNum = historyNum;
            s32 maxHistoryNum = field<s32>(stripeData, 0x4);
            if (historyNum > maxHistoryNum) historyNum = maxHistoryNum;
            stripe->mHistoryNum = historyNum;
            stripe->mTextureOffset = particle->mTextureOffset;
            stripe->mTextureScale = particle->mTextureScale;
            nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
            f32 alpha = particle->mAlpha;
            f32 fade = emitter->mFade;
            stripe->mColor.r = emitterSet->mColor.r;
            stripe->mColor.g = emitterSet->mColor.g;
            stripe->mColor.b = emitterSet->mColor.b;
            stripe->mColor.a = alpha * emitterSet->mColor.a * fade;
            copyMatrix(&stripe->mEmitterMatrixSRT, &emitter->mMatrixSRT);
        }
    }
    field<s32>(b5c, 0x0) = (s32)&data->mAlphaStartPercent;
    if ((data->mChildFlags & 1) != 0) {
        if (age == 0) particle->mChildEmissionTimer = 0x7FFFFFFF;
        s32 startFrame = (s32)(((s64)0x51EB851F * ((particle->mLife - 1) * data->mChildStartPercent)) >> 32);
        if (age >= (startFrame >> 5) - (startFrame >> 0x1F)) {
            s32 childEmissionTimer = particle->mChildEmissionTimer;
            if (data->mChildInterval > childEmissionTimer) {
                particle->mChildEmissionTimer = childEmissionTimer + 1;
            } else {
                particle->mChildEmissionTimer = 0;
                s32 childIndex = 0;
                if (data->mChildEmissionNum > 0) {
                    do {
                        nw::eft::PtclInstance* child = sEmitterCalcSystem->allocParticle();
                        if (child) {
                            s32 childLife = data->mChildLife;
                            child->mData = data;
                            u16 childFlags = field<u16>(field<s32>(b5c, 0x0), 0xF4);
                            field<s32>(b5c, 0x4) = childLife;
                            child->mLife = childLife;
                            child->mStripe = NULL;
                            if ((childFlags & 32) == 0) {
                                child->mVelocity = sead::Vector3f::zero;
                            } else {
                                f32 childVelocityInheritance = data->mChildVelocityInheritance;
                                f32 inheritedX = particle->mMoveDistance.x * childVelocityInheritance;
                                f32 inheritedY = particle->mMoveDistance.y * childVelocityInheritance;
                                child->mVelocity.z = particle->mMoveDistance.z * childVelocityInheritance;
                                child->mVelocity.x = inheritedX;
                                child->mVelocity.y = inheritedY;
                            }
                            f32 childAlpha = (childFlags & 4) != 0 ? particle->mAlpha * particle->mAlphaFluctuation : data->mChildAlpha;
                            if ((childFlags & 8) == 0) {
                                child->mScale.x = data->mChildScale.x;
                                child->mScale.y = data->mChildScale.y;
                            } else {
                                f32 childScaleInheritance = data->mChildScaleInheritance;
                                f32 scaleFluctuation = particle->mScaleFluctuation;
                                f32 inheritedScaleY = particle->mScale.y * childScaleInheritance * scaleFluctuation;
                                child->mScale.x = particle->mScale.x * childScaleInheritance * scaleFluctuation;
                                child->mScale.y = inheritedScaleY;
                            }
                            if ((childFlags & 16) == 0) {
                                s32 random = emitter->mRandom;
                                s32 childRandomRotation = data->mChildRandomRotation[2];
                                s32 randomY = random * 0x41C64E6D + 0x3039;
                                s32 childRotation = data->mChildRotation[2];
                                s32 rotationY = ((u32)randomY >> 0x18) * data->mChildRandomRotation[1] + data->mChildRotation[1];
                                s32 randomZ = randomY * 0x41C64E6D + 0x3039;
                                child->mRotation[0] = ((u32)random >> 0x18) * data->mChildRandomRotation[0] + data->mChildRotation[0];
                                child->mRotation[1] = rotationY;
                                emitter->mRandom = randomZ * 0x41C64E6D + 0x3039;
                                child->mRotation[2] = ((u32)randomZ >> 0x18) * childRandomRotation + childRotation;
                            } else {
                                child->mRotation[0] = particle->mRotation[0];
                                child->mRotation[1] = particle->mRotation[1];
                                child->mRotation[2] = particle->mRotation[2];
                            }
                            child->mColor = *((childFlags & 2) != 0 ? &particle->mColor : &data->mChildColor);
                            s32 random2 = emitter->mRandom;
                            s32 childAngularVelocity = data->mChildAngularVelocity[2];
                            s32 childRandomAngularVelocity = data->mChildRandomAngularVelocity[2];
                            s32 angularVelocityX = ((u32)random2 >> 0x18) * data->mChildRandomAngularVelocity[0] + data->mChildAngularVelocity[0];
                            s32 secondRandom = random2 * 0x41C64E6D + 0x3039;
                            s32 childFadeInFrameNum = data->mChildFadeInFrameNum;
                            s32 thirdRandom = secondRandom * 0x41C64E6D + 0x3039;
                            child->mAngularVelocity[1] = ((u32)secondRandom >> 0x18) * data->mChildRandomAngularVelocity[1] + data->mChildAngularVelocity[1];
                            child->mAngularVelocity[0] = angularVelocityX;
                            emitter->mRandom = thirdRandom * 0x41C64E6D + 0x3039;
                            child->mAngularVelocity[2] = ((u32)thirdRandom >> 0x18) * childRandomAngularVelocity + childAngularVelocity;
                            if (childFadeInFrameNum == 0) {
                                child->mAlpha = childAlpha;
                                child->mAlphaStartVelocity = 0.0f;
                            } else {
                                f32 childStartAlpha = data->mChildStartAlpha;
                                child->mAlpha = childStartAlpha;
                                child->mAlphaStartVelocity = (childAlpha - childStartAlpha) / (f32)childFadeInFrameNum;
                            }
                            s32 life = field<s32>(b5c, 0x4);
                            f32 alphaChange = data->mChildEndAlpha - childAlpha;
                            s32 scaleFrameNum = life - data->mChildScaleStartFrame;
                            f32 endScaleY = data->mChildEndScale.y;
                            f32 fadeFrameNum = (f32)(life - data->mChildFadeOutStartFrame);
                            f32 scaleX = child->mScale.x;
                            f32 scaleY = child->mScale.y;
                            f32 endScaleChange = data->mChildEndScale.x - 1.0f;
                            f32 textureScaleX = data->mChildTextureScale.x;
                            f32 textureScaleY = data->mChildTextureScale.y;
                            child->mTextureOffset.x = 0.0f;
                            child->mTextureOffset.y = 0.0f;
                            child->mTextureScale.x = textureScaleX;
                            child->mTextureScale.y = textureScaleY;
                            child->mAlphaEndVelocity = alphaChange * (1.0f / fadeFrameNum);
                            f32 inverseFrameNum = 1.0f / (f32)scaleFrameNum;
                            child->mScaleStartVelocity.x = scaleX * (endScaleChange * inverseFrameNum);
                            child->mScaleStartVelocity.y = scaleY * ((endScaleY - 1.0f) * inverseFrameNum);
                            sead::Vector3f* directions = sEmitterRandomDirections;
                            u16 positionRandomIndex = emitter->mPositionRandomIndex;
                            emitter->mPositionRandomIndex = positionRandomIndex + 1;
                            sead::Vector3f* direction = &directions[(positionRandomIndex & ~0xFE00)];
                            f32 randomDirX = direction->x;
                            f32 randomDirY = direction->y;
                            f32 randomDirZ = direction->z;
                            sead::Vector3f* vectors = sEmitterRandomVectors;
                            u16 velocityRandomIndex = emitter->mVelocityRandomIndex;
                            emitter->mVelocityRandomIndex = velocityRandomIndex + 1;
                            f32 childOutwardSpeed = data->mChildOutwardSpeed;
                            sead::Vector3f* randomVector = &vectors[(velocityRandomIndex & ~0xFE00)];
                            f32 velocityX = child->mVelocity.x;
                            f32 randomVelocityY = data->mChildRandomVelocity.y;
                            f32 vectorY = randomVector->y;
                            f32 randomVelocityZ = data->mChildRandomVelocity.z;
                            f32 posX = particle->mPosition.x;
                            f32 posY = particle->mPosition.y;
                            f32 posZ = particle->mPosition.z;
                            f32 randomSpeedX = randomDirX * childOutwardSpeed + randomVector->x * data->mChildRandomVelocity.x;
                            f32 velocityY = child->mVelocity.y;
                            f32 velocityZ = child->mVelocity.z;
                            child->mAge = 0;
                            f32 childRandomOffset = data->mChildRandomOffset;
                            s32 random3 = emitter->mRandom;
                            f32 randomSpeedZ = randomDirZ * childOutwardSpeed + randomVector->z * randomVelocityZ;
                            child->mVelocity.x = randomSpeedX + velocityX;
                            child->mPosition.x = posX + randomDirX * childRandomOffset;
                            child->mRandom = random3;
                            child->mVelocity.y = randomDirY * childOutwardSpeed + vectorY * randomVelocityY + velocityY;
                            emitter->mRandom = random3 * 0x41C64E6D + 0x3039;
                            u16 flags = field<u16>(field<s32>(b5c, 0x0), 0xF4);
                            child->mVelocity.z = randomSpeedZ + velocityZ;
                            child->mPosition.y = posY + randomDirY * childRandomOffset;
                            child->mPosition.z = posZ + randomDirZ * childRandomOffset;
                            if ((flags & 64) == 0) {
                                if (!data->mFollowsEmitter) {
                                    copyMatrix(&child->mMatrixRT, &particle->mMatrixRT);
                                    childMatrix = &child->mMatrixSRT;
                                    parentMatrix = &particle->mMatrixSRT;
                                } else {
                                    copyMatrix(&child->mMatrixRT, &emitter->mMatrixRT);
                                    childMatrix = &child->mMatrixSRT;
                                    parentMatrix = &emitter->mMatrixSRT;
                                }
                                copyMatrix(childMatrix, parentMatrix);
                            }
                            nw::eft::PtclInstance* oldFirst = emitter->mChildren;
                            if (!oldFirst) {
                                emitter->mChildren = child;
                                child->mNext = NULL;
                            } else {
                                oldFirst->mPrev = child;
                                child->mNext = emitter->mChildren;
                                emitter->mChildren = child;
                            }
                            child->mPrev = NULL;
                        }
                        nextChildIndex = childIndex + 1;
                        childIndex++;
                    } while (data->mChildEmissionNum > nextChildIndex);
                }
            }
        }
    }
}

u32* nw::eft::EmitterComplexCalc::calcAndDrawParticles(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum)
{
    s32 zero_;
    nw::eft::PtclInstance* newFirst;
    nw::eft::PtclInstance* next;
    s32 nextAddress;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    u32* currentCommand = makeRenderStateCommand(command, emitter);
    void* preCalcCallback = emitter->mController->mPreCalcCallback;
    if (preCalcCallback) ((void (*)(s32))preCalcCallback)((s32)emitter);
    nw::eft::PtclInstance* particle = emitter->mParticles;
    s32 particleNum = 0;
    s32 quadNum = particleNum;
    s32 isDrawn = (data->mChildFlags & 128) == 0 || data->mBillboardType == 5 ? 0 : 1;
    if (particle) {
        do {
            s32 age = particle->mAge;
            particleNum++;
            if (age < particle->mLife) {
                s32 registerIndex = quadNum * 9;
                if (age == 0) {
                    particle->mAlphaFluctuation = 1.0f;
                    particle->mScaleFluctuation = 1.0f;
                }
                currentCommand[1] = 0xF02C0;
                *currentCommand = registerIndex + 8 | (s32)0x80000000;
                s32 extraVectorNum = ((s32 (*)(s32, s32, s32))sComplexMoveFunctions[data->mFollowType])((s32)currentCommand, (s32)emitter, (s32)particle);
                if (isDrawn == 0) {
                    ((void (*)(s32, s32, s32))sRotationColorFunctions[data->mRotationType])((s32)&currentCommand[15], (s32)emitter, (s32)particle);
                } else {
                    f32 scaleFluctuation = particle->mScaleFluctuation;
                    f32 width = particle->mScale.x * emitterSet->mParticleScale.x * scaleFluctuation;
                    f32 height = particle->mScale.y * emitterSet->mParticleScale.y * scaleFluctuation;
                    f32 particleAlpha = particle->mAlpha * emitterSet->mColor.a * (particle->mAlphaFluctuation * emitter->mFade);
                    if (extraVectorNum <= 0) {
                        s32 worldY = bits(particle->mWorldPosition.y);
                        s32 worldZ = bits(particle->mWorldPosition.z);
                        s32 vertexStart = bits(sBillboardVertexStarts[data->mBillboardType]);
                        f32 worldX = particle->mWorldPosition.x;
                        f32 scaleV = particle->mTextureScale.y;
                        f32 scaleU = particle->mTextureScale.x;
                        f32 offsetU = particle->mTextureOffset.x;
                        f32 offsetV = particle->mTextureOffset.y;
                        currentCommand[3] = 0x17F02C1;
                        (f32&)currentCommand[7] = height;
                        (f32&)currentCommand[8] = width;
                        (f32&)currentCommand[9] = particleAlpha;
                        currentCommand[2] = vertexStart;
                        currentCommand[5] = worldY;
                        currentCommand[4] = worldZ;
                        (f32&)currentCommand[6] = worldX;
                        (f32&)currentCommand[11] = scaleV;
                        (f32&)currentCommand[12] = scaleU;
                        (f32&)currentCommand[13] = offsetV;
                        (f32&)currentCommand[14] = offsetU;
                        nextAddress = ((s32 (*)(s32, s32, s32, s32))sRotationColorFunctions[data->mRotationType])((s32)&currentCommand[15], (s32)emitter, (s32)particle, worldY);
                    } else {
                        f32 longWorldZ = particle->mWorldPosition.z;
                        s32 longVertexStart = bits(sParticleVertexStarts[quadNum]);
                        f32 longWorldY = particle->mWorldPosition.y;
                        f32 longWorldX = particle->mWorldPosition.x;
                        f32 longScaleV = particle->mTextureScale.y;
                        f32 longScaleU = particle->mTextureScale.x;
                        f32 longOffsetU = particle->mTextureOffset.x;
                        f32 longOffsetV = particle->mTextureOffset.y;
                        (f32&)currentCommand[7] = height;
                        (f32&)currentCommand[8] = width;
                        currentCommand[2] = longVertexStart;
                        currentCommand[3] = 0xF02C1 | (extraVectorNum << 0x16) + 0x1700000;
                        (f32&)currentCommand[9] = particleAlpha;
                        (f32&)currentCommand[4] = longWorldZ;
                        (f32&)currentCommand[5] = longWorldY;
                        (f32&)currentCommand[6] = longWorldX;
                        (f32&)currentCommand[11] = longScaleV;
                        (f32&)currentCommand[12] = longScaleU;
                        (f32&)currentCommand[13] = longOffsetV;
                        (f32&)currentCommand[14] = longOffsetU;
                        nextAddress = ((s32 (*)(s32, s32, s32))sRotationColorFunctions[data->mRotationType])((s32)&currentCommand[15], (s32)emitter, (s32)particle) + (extraVectorNum << 4);
                    }
                    quadNum++;
                    currentCommand = (u32*)(nextAddress + 4);
                    if (quadNum == 8) {
                        currentCommand[2] = 0;
                        currentCommand[3] = 0xF0228 | 0xF0228 >> 16;
                        currentCommand[6] = 0;
                        currentCommand[7] = 0x8025E;
                        currentCommand[4] = 1;
                        currentCommand[5] = 0xF0231;
                        quadNum = 0;
                        currentCommand[8] = 0;
                        currentCommand[9] = 0x8025E;
                        *currentCommand = 0x30;
                        currentCommand[1] = 0xF0228;
                        currentCommand = &currentCommand[10];
                    }
                }
                calcStripeAndEmitChildren(emitter, particle);
                particle = particle->mNext;
            } else {
                nw::eft::PtclStripe* stripe = particle->mStripe;
                if (!stripe) {
                    nw::eft::PtclInstance* firstParticle = emitter->mParticles;
                    zero_ = 0;
                    particle->mData = (nw::eft::EmitterData*)zero_;
                    if (firstParticle == particle) {
                        newFirst = particle->mNext;
                        emitter->mParticles = newFirst;
                        if (newFirst) goto L3A;
                        goto L6F;
                    }
                    next = particle->mNext;
                    if (!next) goto L3F;
                } else {
                    s32 front = stripe->mFront;
                    s32 stripeData = (s32)((u8*)data + data->mStripeOffset);
                    if (front != stripe->mRear) {
                        stripe->mFront = front + 1;
                        if (field<s32>(stripeData, 0x4) <= front + 1) stripe->mFront = 0;
                        f32 alpha = particle->mAlpha;
                        stripe->mHistoryNum--;
                        stripe->mColor.r = emitter->mEmitterSet->mColor.r;
                        stripe->mColor.g = emitter->mEmitterSet->mColor.g;
                        stripe->mColor.b = emitter->mEmitterSet->mColor.b;
                        stripe->mColor.a = alpha * emitter->mEmitterSet->mColor.a;
                        copyMatrix(&stripe->mEmitterMatrixSRT, &emitter->mMatrixSRT);
                        goto L6F;
                    }
                    sEmitterCalcSystem->freeStripe(stripe);
                    nw::eft::PtclInstance* currentFirst = emitter->mParticles;
                    zero_ = 0;
                    particle->mData = (nw::eft::EmitterData*)zero_;
                    if (currentFirst == particle) {
                        newFirst = particle->mNext;
                        emitter->mParticles = newFirst;
                        if (!newFirst) goto L6F;
                        goto L3A;
                    }
                    next = particle->mNext;
                    if (!next) goto L3F;
                }
                next->mPrev = particle->mPrev;
            L3F:;
                particle->mPrev->mNext = particle->mNext;
                goto L6F;
            L3A:;
                newFirst->mPrev = (nw::eft::PtclInstance*)zero_;
            L6F:;
                particle = particle->mNext;
            }
        } while (particle);
        if (quadNum != 0) {
            currentCommand[1] = 0xF0228;
            *currentCommand = quadNum * 6;
            currentCommand[2] = 0;
            currentCommand[3] = 0xF0228 | 0xF0228 >> 16;
            currentCommand[4] = 1;
            currentCommand[5] = 0xF0231;
            currentCommand[6] = 0;
            currentCommand[7] = 0x8025E;
            u32* lastCommand = &currentCommand[8];
            currentCommand = &currentCommand[10];
            *lastCommand = 0;
            lastCommand[1] = 0x8025E;
        }
    }
    *outParticleNum = particleNum;
    return currentCommand;
}

u32* nw::eft::EmitterComplexCalc::makeChildRenderStateCommand(u32* command, nw::eft::EmitterInstance* emitter)
{
    u32* fogCommand;
    u32* stateCommand;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    f32 red = data->mChildConstantColor.x * emitterSet->mColor.r;
    f32 green = data->mChildConstantColor.y * emitterSet->mColor.g;
    f32 blue = data->mChildConstantColor.z * emitterSet->mColor.b;
    f32 billboardType = (f32)(u32)data->mChildBillboardType;
    if ((data->mChildFlags & 0x400) == 0) {
        command[1] = 0xF02C0;
        *command = (s32)(s32)0x80000004;
        s32 childBillboardType = data->mChildBillboardType;
        s32 centerX = bits(data->mChildRotationCenter.x);
        s32 centerY = bits(data->mChildRotationCenter.y);
        command[2] = 0;
        (f32&)command[4] = billboardType;
        command[6] = centerX;
        command[5] = centerY;
        if (childBillboardType == 3) {
            command[7] = 0x40400000;
            command[3] = 0x7F02C1;
        } else {
            if (childBillboardType != 4) {
                command[3] = (s32)data_003F02C1;
                stateCommand = &command[8];
                goto L48;
            }
            command[7] = 0x40A00000;
            command[3] = 0x7F02C1;
            (f32&)command[8] = emitter->mMatrixRT.m[2][1];
            (f32&)command[9] = emitter->mMatrixRT.m[1][1];
            (f32&)command[10] = emitter->mMatrixRT.m[0][1];
        }
        stateCommand = &command[12];
    } else {
        s32 otherCenterX = bits(data->mChildRotationCenter.x);
        s32 otherCenterY = bits(data->mChildRotationCenter.y);
        *command = (s32)(s32)0x80000004;
        command[3] = 0xFF02C1;
        command[1] = 0xF02C0;
        command[2] = 0;
        (f32&)command[4] = billboardType;
        command[5] = otherCenterY;
        command[6] = otherCenterX;
        command[7] = 0;
        stateCommand = &command[20];
        (f32&)command[8] = emitter->mMatrixRT.m[0][2];
        (f32&)command[9] = emitter->mMatrixRT.m[0][1];
        (f32&)command[10] = emitter->mMatrixRT.m[0][0];
        command[11] = 0;
        (f32&)command[12] = emitter->mMatrixRT.m[1][2];
        (f32&)command[13] = emitter->mMatrixRT.m[1][1];
        (f32&)command[14] = emitter->mMatrixRT.m[1][0];
        command[15] = 0;
        (f32&)command[16] = emitter->mMatrixRT.m[2][2];
        (f32&)command[17] = emitter->mMatrixRT.m[2][1];
        (f32&)command[18] = emitter->mMatrixRT.m[2][0];
    }
L48:;
    *stateCommand = 1;
    stateCommand[1] = 0xF0111;
    stateCommand[2] = 1;
    stateCommand[3] = 0xF0111 & ~1;
    nn::gr::Texture* childTexture = data->mChildTexture;
    u32* currentCommand = &stateCommand[4];
    if (childTexture != sEmitterLastTexture) {
        *currentCommand = 0x11001;
        currentCommand[1] = 0xF0080;
        currentCommand[2] = field<s32>(childTexture, 0xAC);
        currentCommand[3] = 0xF0082;
        currentCommand[4] = field<s32>(childTexture, 0xA8);
        currentCommand[5] = 0xF0083;
        currentCommand[6] = field<s32>(childTexture, 0xB0);
        currentCommand[7] = 0xF0084;
        currentCommand[8] = childTexture->mUnit0.mAddress >> 3;
        currentCommand[9] = 0xF0085;
        currentCommand[10] = childTexture->mUnit0.mFormat;
        currentCommand[11] = 0xF008E;
        currentCommand = &currentCommand[12];
        sEmitterLastTexture = data->mChildTexture;
    }
    s32 childBlendType = data->mChildBlendType;
    s32 constantColor = (u8)toUInt(red) | (u8)toUInt(green) << 8 | (u8)toUInt(blue) << 16;
    if (childBlendType != sEmitterLastBlendType) {
        *currentCommand = sChildBlendFuncs[childBlendType];
        currentCommand[1] = 0xF0101;
        currentCommand = &currentCommand[2];
        sEmitterLastBlendType = childBlendType;
    }
    s32 childDepthTestType = data->mChildDepthTestType;
    if (childDepthTestType != sEmitterLastDepthTestType) {
        *currentCommand = sChildDepthColorMasks[childDepthTestType];
        currentCommand[1] = 0xF0107;
        s32 childDepthTestType2 = data->mChildDepthTestType;
        u32 sChildAlphaTests2 = sChildAlphaTests[childDepthTestType];
        currentCommand[3] = 0x30104;
        currentCommand[2] = sChildAlphaTests2;
        s32 childDepthTestType3 = data->mChildDepthTestType;
        currentCommand[4] = sChildColorBufferReads[childDepthTestType2];
        currentCommand[5] = 0x10112;
        s32 childDepthTestType4 = data->mChildDepthTestType;
        u32 sChildDepthBufferReads2 = sChildDepthBufferReads[childDepthTestType3];
        currentCommand[7] = 0x10114;
        currentCommand[6] = sChildDepthBufferReads2;
        s32 childDepthTestType5 = data->mChildDepthTestType;
        currentCommand[8] = sChildDepthBufferWrites[childDepthTestType4];
        currentCommand[9] = 0x10115;
        currentCommand = &currentCommand[10];
        sEmitterLastDepthTestType = childDepthTestType5;
    }
    *currentCommand = 1;
    currentCommand[1] = 0xF0111;
    u32* combinerCommand = &currentCommand[4];
    currentCommand[2] = 1;
    currentCommand[3] = 0xF0111 & ~1;
    s32 childCombinerType = data->mChildCombinerType;
    if (childCombinerType == sEmitterLastCombinerType) {
        *combinerCommand = constantColor;
        combinerCommand[1] = 0xF00C3;
        fogCommand = &combinerCommand[2];
    } else {
        s32 childCombinerType2 = data->mChildCombinerType;
        nw::eft::CompactCombinerCommand* combiner = &sCompactCombinerCommands[childCombinerType];
        *combinerCommand = combiner->mCommand[0];
        combinerCommand[1] = combiner->mCommand[1];
        combinerCommand[2] = combiner->mCommand[2];
        u32 command2 = combiner->mCommand[3];
        combinerCommand[4] = constantColor;
        combinerCommand[3] = command2;
        combinerCommand[5] = combiner->mCommand[5];
        combinerCommand[6] = combiner->mCommand[6];
        combinerCommand[7] = combiner->mCommand[7];
        combinerCommand[8] = combiner->mCommand[8];
        combinerCommand[9] = combiner->mCommand[9];
        fogCommand = &combinerCommand[10];
        sEmitterLastCombinerType = childCombinerType2;
    }
    if ((s32)(data->mFlags & 128) == 0) {
        *fogCommand = 0;
        fogCommand[1] = 0x500E0;
        return &fogCommand[2];
    }
    *fogCommand = sEmitterFogMode;
    fogCommand[1] = 0x500E0;
    return &fogCommand[2];
}

u32* nw::eft::EmitterComplexCalc::calcAndDraw(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum)
{
    s32 particleNum;
    s32 childNum[2];
    u16 childFlags;
    u32* next;
    u32* result;
    s32 isEmitting;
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
        if (fade - fadeSpeed <= 0.0f) goto L9B;
    }
    frame = emitter->mFrame - emitterSet->mStartFrame;
    if (data->mEmissionEndFrame <= frame || isEmitting == 0) {
        if (!emitter->mParticles && !emitter->mChildren) goto L9B;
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
                    nw::eft::PtclInstance* oldFirst = emitter->mParticles;
                    ((void (*)(s32))sEmissionFunctions[data->mVolumeType])((s32)emitter);
                    nw::eft::PtclInstance* particle = emitter->mParticles;
                    if (particle != oldFirst) {
                        s32 pointIndex = i * 3;
                        do {
                            sead::Vector3f* emissionPoints = emitterSet->mEmissionPoints;
                            particle->mPosition.x = field<f32>(emissionPoints, pointIndex * 4) + particle->mPosition.x;
                            particle->mPosition.y = field<f32>(emissionPoints, pointIndex * 4 + 0x4) + particle->mPosition.y;
                            particle->mPosition.z = field<f32>(emissionPoints, pointIndex * 4 + 0x8) + particle->mPosition.z;
                            particle = particle->mNext;
                        } while (particle != oldFirst);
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
    next = sEmitterCalcRenderer->useParticleShader(command);
    emitter->mFrame++;
    field<s32>(childNum, 0x0) = 0;
    particleNum = 0;
    childFlags = data->mChildFlags;
    if ((childFlags & 1) != 0) {
        if ((childFlags & 0x1000) == 0) {
            result = calcAndDrawChildren(calcAndDrawParticles(next, emitter, &particleNum), emitter, (s32*)childNum);
            goto L95;
        }
        next = calcAndDrawChildren(next, emitter, (s32*)childNum);
    }
    result = calcAndDrawParticles(next, emitter, &particleNum);
L95:;
    *outParticleNum = field<s32>(childNum, 0x0) + particleNum;
    return result;
L9B:;
    system->killEmitter(emitter);
    *outParticleNum = 0;
    return command;
}
