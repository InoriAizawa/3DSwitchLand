#include "Library/Effect/EffectDrawerParam.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Effect/CommandListCacheBuffer.hpp"
#include "Library/Effect/CommandListPatch.hpp"
#include "Library/Effect/EffectDrawer.hpp"
#include "Library/Eft/Editor.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/Eft/EmitterComplexCalc.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/Eft/PtclStripeCtor.hpp"
#include "Library/Eft/Resource.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/VertexStream.hpp"
#include "Library/Nw/CompactCombinerCommand.hpp"
#include "Library/Nw/EmitterController.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResEmitterSet.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/StripeHistory.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003AD75C[];
extern s8 data_003E2B4D;
extern u32 sStripeBlendFuncs[4];
extern u32 sStripeDepthColorMasks[3];
extern u32 sStripeAlphaTests[3];
extern u32 sStripeDepthBufferReads[3];
extern u32 sStripeDepthBufferWrites[3];
extern u32 sStripeColorBufferReads[3];

void al::EffectDrawer::execute()
{
    s32 hasStripe;
    u32 size;
    s8 v = data_003E2B4D;
    if ((s8&)data_003E2B4C != v) data_003E2B4C = v;
    mIsNeedDraw = false;
    nw::eft::System* system = mEffectSystem->mSystem;
    s32 v2 = mBufferIndex + 1;
    s32 nextBufferIndex = v2 - (v2 + ((u32)v2 >> 0x1F) & ~1);
    mBufferIndex = nextBufferIndex;
    s32 v4 = (s32)((u8*)this + nextBufferIndex * 4);
    mCommands = (void*)field<s32>(v4, 0x14);
    system->setStripeBuffer((void*)field<s32>(v4, 0x28), mIndexBuffer, mParam->mRequestNum);
    u32* command = system->beginRenderParticle((u32*)mCommands);
    u32* commandAfterEmitter = system->renderEmitter(command, (u8)mGroupIndex);
    u32* p3 = command;
    if (commandAfterEmitter != p3) command = commandAfterEmitter;
    u32* p4 = command;
    if (commandAfterEmitter != p3) mIsNeedDraw = true;
    u32* endCommand = system->endRenderParticle(p4);
    if (system->mStripeGroups[(u8)mGroupIndex]) {
        hasStripe = 1;
        u32* stripeCommand = system->beginRenderStripe(endCommand);
        u32* commandAfterStripe = system->renderStripe(stripeCommand, (u8)mGroupIndex);
        u32* p8 = stripeCommand;
        if (commandAfterStripe != p8) stripeCommand = commandAfterStripe;
        u32* p9 = stripeCommand;
        if (commandAfterStripe != p8) mIsNeedDraw = true;
        endCommand = system->endRenderStripe(p9);
    } else {
        hasStripe = 0;
    }
    if (data_003E2B4C == 0 || !al::isCommandListPatched()) {
        u32* commandEnd = system->endCommandList(endCommand, mCommands);
        size = (s32)((u8*)commandEnd + -(s32)mCommands);
    } else {
        void* commands = mCommands;
        mCacheBuffer->setCommands(commands, (s32)((u8*)endCommand + -(s32)commands), true);
        size = mCacheBuffer->mSize;
    }
    mBufferSize = size;
    if (hasStripe == 0) return;
    s32 requestNum = mParam->mRequestNum;
    flushDataCache(mVertexBuffers[mBufferIndex], requestNum * 0x28);
}

al::EffectDrawer::EffectDrawer(al::EffectSystem* effectSystem, s32 groupIndex, al::EffectDrawerParam* param)
{
    mEffectSystem = effectSystem;
    mGroupIndex = groupIndex;
    mParam = param;
    mIsNeedDraw = false;
    mBufferIndex = 0;
    mBufferSize = 0;
    mCommands = NULL;
    mIndexBuffer = NULL;
    mCacheBuffer = NULL;
    mBufferSize = lsl(0x70, param->mBufferSizeShift) + 0xC800;
    s32 requestNum = param->mRequestNum;
    void* indexBuffer = sead::allocFromCurrentHeap(requestNum * 0xC, 128);
    mIndexBuffer = (u16*)indexBuffer;
    nw::eft::initStripeIndexBuffer((u16*)indexBuffer, mParam->mRequestNum);
    s32 i = 0;
    do {
        s32 v5 = (s32)((u8*)this + i * 4);
        field<s32>(v5, 0x14) = (s32)sead::allocFromCurrentHeap(mBufferSize & ~3, 128);
        s32 requestNum2 = mParam->mRequestNum;
        i++;
        field<s32>(v5, 0x28) = (s32)sead::allocFromCurrentHeap(requestNum2 * 0x28, 128);
    } while (i < 2);
    mCacheBuffer = new al::CommandListCacheBuffer();
}

void al::CommandListPatcher::addFlushRange(void* address, u32 size)
{
    if (!sIsFlushGathered) {
        flushDataCache(address, size);
        return;
    }
    u8* flushStart = mFlushStart;
    if (!flushStart || (u32)flushStart > (u32)address) mFlushStart = (u8*)address;
    u8* flushEnd = mFlushEnd;
    if (!flushEnd || (u32)(s32)((u8*)address + size) > (u32)(s32)flushEnd) mFlushEnd = (u8*)((u8*)address + size);
}

// Writes a call of another command list into the current one, with a place that is filled in later; false if none can be.
bool al::CommandListPatcher::tryAddCall(void* commands, s32 size)
{
    s32 commandList;
    bool isPatching = mIsPatching;
    if (isPatching) {
        nngxGetCmdlistParameteri(0x207, &commandList);
        s32 patchNum = mPatchNum;
        al::CommandListPatch* patches = mPatches;
        mPatchNum = patchNum + 1;
        al::CommandListPatch* commandListPatch = &patches[patchNum];
        commandListPatch->mCommandList = commandList;
        nngxGetCmdlistParameteri(0x203, &commandListPatch->mRequestIndex);
        u32* sCommandPointer2 = sCommandPointer;
        u32* commandStart = sCommandPointer2;
        if (((s32)sCommandPointer2 & 0xF) != 8) {
            *sCommandPointer2 = 0;
            sCommandPointer2[1] = 0;
            sCommandPointer2 = &sCommandPointer2[2];
        }
        *sCommandPointer2 = (u32)size >> 3;
        sCommandPointer2[1] = (s32)(s32)0x804F0238;
        sCommandPointer2[3] = (u32)nngxGetPhysicalAddr(commands) >> 3;
        sCommandPointer2[4] = (u32)nngxGetPhysicalAddr(&sCommandPointer2[6]) >> 3;
        sCommandPointer2[5] = 1;
        commandListPatch->mAddress = &sCommandPointer2[2];
        sCommandPointer = (u32*)((u8*)sCommandPointer + ((s32)((u8*)sCommandPointer2 - (s32)commandStart + 0x18) & ~3));
        isPatching = true;
    }
    return isPatching;
}

bool al::isCommandListPatched()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::CommandListPatcher* commandListPatcher = systemKit->mCommandListPatcher;
    if (!commandListPatcher) return (s32)commandListPatcher;
    return alProjectInterface::getSystemKit()->mCommandListPatcher->isPatching();
}

s32 getGfxMemoryAlignment(s32 aim)
{
    switch (aim - 0x100) {
    case 0:
        return 4;
    case 2: case 4: case 5:
        return 16;
    case 3:
        return 0xC0;
    case 1: default:
        return 128;
    }
}

// Takes commands over, or a pointer to them, and ends them with the jump back to the list that calls them.
void al::CommandListCacheBuffer::setCommands(void* commands, s32 size, bool isNoCopy)
{
    if (!isNoCopy) {
        copyMemory(mMemory, commands, size);
    } else {
        mMemory = commands;
    }
    void* memory = mMemory;
    mSize = size;
    u32* commandEnd = (u32*)((u8*)memory + size);
    if (((s32)commandEnd & 0xF) == 0) {
        *commandEnd = 0;
        commandEnd[1] = 0;
        commandEnd = &commandEnd[2];
    }
    u32* jumpEnd = writeCommandJump(commandEnd, true);
    void* memory2 = mMemory;
    s32 totalSize = (s32)((u8*)jumpEnd + -(s32)memory2);
    mSize = totalSize;
    al::flushCommandList(memory2, totalSize);
}

void al::flushCommandList(void* address, s32 size)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    if (!systemKit->mCommandListPatcher) {
        flushDataCache(address, size);
        return;
    }
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    systemKit2->mCommandListPatcher->addFlushRange(address, size);
}

u32* writeCommandJump(u32* commands, bool isSecondBuffer)
{
    *commands = 1;
    commands[1] = (isSecondBuffer ? 0x23D : 0x23C) | 0xF0000;
    return &commands[2];
}

void nw::eft::Editor::unbindResource(nw::eft::Resource* resource)
{
    for (s32 i = 0; i < 64; i++) {
        nw::eft::EditorEmitterSet* emitterSets = mEmitterSetList->mEmitterSets[i];
        if (emitterSets) emitterSets->unbind(resource);
    }
}

void nw::eft::Editor::bindResource(nw::eft::Resource* resource)
{
    s32 v2;
    for (s32 i = 0; i < 64; i++) {
        nw::eft::EditorEmitterSet* emitterSets = mEmitterSetList->mEmitterSets[i];
        if (emitterSets && !emitterSets->mBackups[1].mData) {
            s32 j = 0;
            if (resource->mHeader->mEmitterSetNum > 0) {
                for (;;) {
                    s32 v = j * 5;
                    if (((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)field<s32>(resource->mEmitterSets, v * 8 + 0x20)))->isEqual(emitterSets->mName)) {
                        nw::eft::ResEmitterSet* emitterSets2 = resource->mEmitterSets;
                        if (field<s32>(emitterSets2, v * 8 + 0x14) == field<s32>(emitterSets2, v * 8 + 0x4)) {
                            v2 = 1;
                            goto L42;
                        }
                    }
                    v2 = 0;
                L42:;
                    if (v2 != 0) break;
                    j++;
                    if (resource->mHeader->mEmitterSetNum <= j) goto L54;
                }
                emitterSets->bind(1, resource, j);
                emitterSets->setOrder(emitterSets->mOrder);
            }
        }
    L54:;
    }
}

u32* nw::eft::System::renderStripe(u32* command, s32 groupId)
{
    sead::Vector3f rightEdge;
    sead::Vector3f leftEdge;
    sead::Vector3f vector3;
    sead::Vector3f centerPos;
    sead::Vector3f interpolated;
    sead::Vector3f vector2;
    sead::Vector3f toNext;
    sead::Vector3f vector;
    f32 z;
    u32* currentCommand = command;
    nw::eft::PtclStripe* stripeGroups = mStripeGroups[groupId];
    while (stripeGroups) {
        f32* p2 = &stripeGroups->mHistory[121].mPosition.z;
        nw::eft::EmitterData* emitterData = stripeGroups->mData;
        s32 stripeData = (s32)((u8*)emitterData + emitterData->mStripeOffset);
        stripeGroups->mCounter++;
        f32 x = p2[143] + field<f32>(stripeData, 0x10);
        p2[143] = x;
        f32 x2 = field<f32>(stripeData, 0x14);
        f32 p22 = p2[144];
        f32 x3 = x;
        if (x3 < -2.0f) x += 2.0f;
        f32 x4 = x;
        p2[144] = p22 + x2;
        if (x3 < -2.0f) p2[143] = x;
        if (x4 > 2.0f) p2[143] = x - 2.0f;
        if (p22 + x2 < -2.0f) p2[144] = p22 + x2 + 2.0f;
        f32 p23 = p2[144];
        if (p23 > 2.0f) p2[144] = p23 - 2.0f;
        mRenderedStripeNum++;
        s32 divisionNum = field<s32>(stripeData, 0x18);
        s32 historyNum = stripeGroups->mHistoryNum;
        if (divisionNum > historyNum) divisionNum = historyNum;
        s32 vertexNum = (divisionNum << 1) - 2;
        if (divisionNum >= 3) {
            nw::eft::Renderer* renderer = mRenderer;
            s32 firstVertex = field<s32>(renderer, 0x5F448);
            if ((u32)(vertexNum + firstVertex) < (u32)field<s32>(renderer, 0x5F44C)) {
                s32 v5 = firstVertex * 3;
                sead::Vector3f* vertexPos = (sead::Vector3f*)(field<s32>(renderer, 0x5F458) + (v5 << 2));
                s32 vertexTexCoord = field<s32>(renderer, 0x5F45C) + (v5 << 2);
                f32 alphaDiff = field<f32>(stripeData, 0xC) - field<f32>(stripeData, 0x8);
                s32 v7 = field<s32>(renderer, 0x5F460) + (firstVertex << 4);
                s32 i = 0;
                s32 segmentNum = divisionNum - 1;
                f32 rateStep = 1.0f / (f32)(divisionNum - 2);
                if (divisionNum - 1 > 0) {
                    sead::Matrix34f* matrix34f = &stripeGroups->mEmitterMatrixSRT;
                    do {
                        f32 x7 = (f32)i * rateStep;
                        f32 x8 = x7 * (f32)(historyNum - 2);
                        s32 historyOffset = toInt(x8 + 0.5f);
                        s32 historyIndex = stripeGroups->mRear - historyOffset - 1;
                        s32 nextHistoryIndex = historyIndex - 1;
                        if (historyIndex < 0) historyIndex += field<s32>(stripeData, 0x4);
                        if (nextHistoryIndex < 0) nextHistoryIndex += field<s32>(stripeData, 0x4);
                        f32 historyRate = x8 - (f32)historyOffset;
                        s32 historyEntry = (s32)((u8*)stripeGroups + historyIndex * 76);
                        nw::eft::StripeHistory* nextPos = &stripeGroups->mHistory[nextHistoryIndex];
                        if (historyRate < 0.0f) historyRate = 0.0f;
                        vector.setSub(nextPos->mPosition, *(sead::Vector3f*)(historyEntry + 0xC));
                        f32 y = vector.y;
                        z = vector.z;
                        toNext.x = vector.x;
                        toNext.y = y;
                        toNext.z = z;
                        vector3.setMul(toNext, historyRate);
                        f32 y2 = vector3.y;
                        f32 z2 = vector3.z;
                        interpolated.x = vector3.x;
                        interpolated.y = y2;
                        interpolated.z = z2;
                        vector2.setAdd(*(sead::Vector3f*)(historyEntry + 0xC), interpolated);
                        f32 x21 = vector2.x;
                        f32 y3 = vector2.y;
                        f32 z3 = vector2.z;
                        centerPos.x = x21;
                        centerPos.y = y3;
                        centerPos.z = z3;
                        if (field<s32>(stripeData, 0x0) == 0) {
                            vertexPos->x = x21;
                            vertexPos->y = centerPos.y;
                            vertexPos->z = centerPos.z;
                            field<s32>(vertexPos, 0xC) = bits(centerPos.x);
                            field<s32>(vertexPos, 0x10) = bits(centerPos.y);
                            field<s32>(vertexPos, 0x14) = bits(centerPos.z);
                            f32 x22 = field<f32>(historyEntry, 0x18);
                            f32 x23 = field<f32>(historyEntry, 0x54);
                            f32 x24 = field<f32>(historyEntry, 0x4C);
                            f32 x25 = field<f32>(historyEntry, 0x50);
                            field<f32>(v7, 0x8) = x23;
                            field<f32>(v7, 0x1C) = -x22;
                            field<f32>(v7, 0x0) = x24;
                            field<f32>(v7, 0x4) = x25;
                            field<f32>(v7, 0xC) = x22;
                            field<f32>(v7, 0x10) = x24;
                            field<f32>(v7, 0x14) = x25;
                            field<f32>(v7, 0x18) = x23;
                        } else {
                            leftEdge.setAdd(centerPos, *(sead::Vector3f*)(historyEntry + 0x4C));
                            f32 y4 = leftEdge.y;
                            f32 z4 = leftEdge.z;
                            vertexPos->x = leftEdge.x;
                            vertexPos->y = y4;
                            vertexPos->z = z4;
                            rightEdge.setSub(centerPos, *(sead::Vector3f*)(historyEntry + 0x4C));
                            f32 y5 = rightEdge.y;
                            f32 z5 = rightEdge.z;
                            field<f32>(vertexPos, 0xC) = rightEdge.x;
                            field<f32>(vertexPos, 0x10) = y5;
                            field<f32>(vertexPos, 0x14) = z5;
                        }
                        if ((emitterData->mStripeFlags & 1) != 0) {
                            if (field<s32>(stripeData, 0x0) == 0) {
                                f32 p24 = p2[148];
                                f32 p25 = p2[152];
                                f32 p26 = p2[156];
                                f32 x34 = vertexPos->y + p25;
                                f32 x35 = vertexPos->z + p26;
                                f32 x36 = field<f32>(vertexPos, 0x14) + p26;
                                f32 x37 = field<f32>(vertexPos, 0xC) + p24;
                                f32 x38 = field<f32>(vertexPos, 0x10) + p25;
                                vertexPos->x += p24;
                                vertexPos->y = x34;
                                vertexPos->z = x35;
                                field<f32>(vertexPos, 0xC) = x37;
                                field<f32>(vertexPos, 0x10) = x38;
                                field<f32>(vertexPos, 0x14) = x36;
                            } else {
                                transformVector(vertexPos, matrix34f, vertexPos);
                                transformVector((sead::Vector3f*)((u8*)vertexPos + 0xC), matrix34f, (sead::Vector3f*)((u8*)vertexPos + 0xC));
                            }
                        }
                        f32 p27 = p2[138];
                        s32 texCoord = vertexTexCoord;
                        f32 alpha = field<f32>(stripeData, 0x8) + alphaDiff * x7;
                        field<f32>(texCoord, 0x0) = 0.0f;
                        field<f32>(texCoord, 0xC) = 1.0f;
                        field<f32>(texCoord, 0x4) = x7;
                        field<f32>(texCoord, 0x10) = x7;
                        i++;
                        vertexPos = (sead::Vector3f*)((u8*)vertexPos + 0x18);
                        vertexTexCoord += 0x18;
                        v7 += 32;
                        field<f32>(texCoord, 0x8) = alpha * p27;
                        field<f32>(texCoord, 0x14) = alpha * p27;
                    } while (i < segmentNum);
                }
                currentCommand = mRenderer->renderStripe(currentCommand, stripeGroups, vertexNum);
                nw::eft::Renderer* renderer2 = mRenderer;
                field<s32>(renderer2, 0x5F448) += vertexNum;
                s32 v15 = (s32)(vertexNum + ((u32)vertexNum >> 0x1F)) >> 1;
                field<s32>(renderer2, 0x5F450) = field<s32>(renderer2, 0x5F450) + v15 * 6;
                mRenderedStripeVertexNum += vertexNum;
                stripeGroups = stripeGroups->mNext;
                goto L10D;
            }
        }
        stripeGroups = stripeGroups->mNext;
    L10D:;
    }
    return currentCommand;
}

u32* nw::eft::System::beginRender(u32* command, const sead::Matrix44f& projection, const sead::Matrix34f& view, const sead::Matrix34f& billboardView)
{
    sead::Matrix34f invBillboardView;
    transposeMatrix(&invBillboardView, (sead::Matrix34f*)&billboardView);
    invBillboardView.m[2][3] = 0.0f;
    invBillboardView.m[1][3] = 0.0f;
    invBillboardView.m[0][3] = 0.0f;
    return mRenderer->beginRender(command, projection, view, invBillboardView);
}

u32* nw::eft::System::endCommandList(u32* command, void* commandListTop)
{
    if (((s32)((u8*)command + -(s32)commandListTop) & (s32)0x8000000F) != 8) {
        *command = 0;
        command[1] = 0xF00C3;
        command = &command[2];
    }
    *command = 0x12345678;
    command[1] = 0xF0010;
    return &command[2];
}

void nw::eft::System::entryResource(sead::Heap* heap, void* resource, s32 resourceIndex, s32 a4)
{
    nw::eft::Resource* resources2;
    sGraphics->lockDrawContext();
    nw::eft::Resource* oldResource = mResources[resourceIndex];
    if (oldResource) {
        nw::eft::Editor* editor = mEditor;
        if (editor) {
            editor->unbindResource(oldResource);
            if (!mResources[resourceIndex]) goto L1D;
        }
        resources2 = mResources[resourceIndex];
        delete resources2;
    L1D:;
        mResources[resourceIndex] = NULL;
    }
    void* newResource = newFromHeap(0xA8, heap, 4);
    if (newResource) new (newResource) nw::eft::Resource(heap, (nw::eft::ResHeader*)resource, resourceIndex, this, a4);
    mResources[resourceIndex] = (nw::eft::Resource*)newResource;
    sGraphics->unlockDrawContext();
    nw::eft::Editor* editor2 = mEditor;
    if (editor2) editor2->bindResource(mResources[resourceIndex]);
    mResources[resourceIndex]->mEditorText.format("Icon = LAYOUT , Order = %d", 0x3E8 - resourceIndex);
}

void nw::eft::System::reset()
{
    __aeabi_memclr((void*)mEmitterGroups, 0x400);
    __aeabi_memclr((void*)mStripeGroups, 0x400);
    s32 maxEmitterNum = mMaxEmitterNum;
    if (maxEmitterNum > 0) {
        s32 v5 = maxEmitterNum & 1;
        s32 v6 = 0;
        if (v5 == 1) {
            v6 = 1;
            mEmitters->mCalc = NULL;
        }
        while (mMaxEmitterNum > v5) {
            v5 += 2;
            mEmitters[v6].mCalc = NULL;
            s32 v7 = (v6 + 1) * 0xF;
            v6 += 2;
            field<s32>(mEmitters, v7 * 12 + 0xA4) = 0;
        }
    }
    s32 maxParticleNum = mMaxParticleNum;
    if (maxParticleNum > 0) {
        s32 v8 = maxParticleNum & 1;
        s32 v9 = 0;
        if (v8 == 1) {
            v9 = 1;
            mParticles->mData = NULL;
        }
        while (mMaxParticleNum > v8) {
            v8 += 2;
            mParticles[v9].mData = NULL;
            s32 v10 = v9 + (v9 + 1) * 8 + (v9 + 1) * 64 + 1;
            v9 += 2;
            field<s32>(mParticles, v10 * 4 + 0x114) = 0;
        }
    }
    s32 maxStripeNum = mMaxStripeNum;
    if (maxStripeNum > 0) {
        s32 v11 = maxStripeNum & 1;
        s32 v12 = 0;
        if (v11 == 1) {
            v12 = 1;
            mStripes->mData = NULL;
        }
        while (mMaxStripeNum > v11) {
            v11 += 2;
            mStripes[v12].mData = NULL;
            s32 v13 = (v12 + 1) * 0x4D1;
            v12 += 2;
            field<s32>(mStripes, v13 * 8 + 0x2614) = 0;
        }
    }
    s32 maxEmitterSetNum = mMaxEmitterSetNum;
    if (maxEmitterSetNum > 0) {
        s32 v14 = maxEmitterSetNum & 1;
        s32 v15 = 0;
        if (v14 == 1) {
            v15 = 1;
            mEmitterSets->mEmitterNum = 0;
        }
        while (mMaxEmitterSetNum > v14) {
            v14 += 2;
            mEmitterSets[v15].mEmitterNum = 0;
            s32 v16 = (v15 + 1) * 32 - (v15 + (v15 + 1) * 2 + 1);
            v15 += 2;
            field<s32>(mEmitterSets, v16 * 16 + 0x4) = 0;
        }
    }
    s32 maxEmitterNum2 = mMaxEmitterNum;
    mCreatedEmitterSetNum = 0;
    mFreeEmitterNum = maxEmitterNum2;
    mRenderedStripeNum = 0;
}

void nw::eft::System::recreateEmitterSet(nw::eft::EmitterSet* emitterSet, s32 resourceId, s32 emitterSetId, s32 groupId)
{
    s32 savedHead[121];
    s32 v2;
    s32 v20;
    sead::Random* random = sGlobalRandom;
    s32 createdEmitterNum = emitterSet->mCreatedEmitterNum;
    if (8 - createdEmitterNum > 0) {
        s32 v = 0;
        if (createdEmitterNum >= 8) {
            v2 = 0;
        } else {
            v2 = 8 - createdEmitterNum & 1;
            if (v2 == 1) {
                s32 emissionRatio = emitterSet->mControllers[0].mEmissionRatio;
                s32 intervalRatio = emitterSet->mControllers[0].mIntervalRatio;
                s32 lifeRatio = emitterSet->mControllers[0].mLifeRatio;
                void* preCalcCallback = emitterSet->mControllers[0].mPreCalcCallback;
                void* particleCallback = emitterSet->mControllers[0].mParticleCallback;
                s32 v3 = (s32)((u8*)emitterSet + createdEmitterNum * 24);
                v = 1;
                field<s32>(v3, 0x44) = (s32)emitterSet->mControllers[0].mChildCallback;
                field<s32>(v3, 0x30) = emissionRatio;
                field<s32>(v3, 0x34) = intervalRatio;
                field<s32>(v3, 0x38) = lifeRatio;
                field<s32>(v3, 0x3C) = (s32)preCalcCallback;
                field<s32>(v3, 0x40) = (s32)particleCallback;
            }
        }
        while (8 - createdEmitterNum > v2) {
            f32 intervalRatio2 = flt(emitterSet->mControllers[0].mIntervalRatio);
            f32 lifeRatio2 = flt(emitterSet->mControllers[0].mLifeRatio);
            f32 preCalcCallback2 = flt((s32)emitterSet->mControllers[0].mPreCalcCallback);
            f32 particleCallback2 = flt((s32)emitterSet->mControllers[0].mParticleCallback);
            f32 childCallback = flt((s32)emitterSet->mControllers[0].mChildCallback);
            s32 v4 = createdEmitterNum + v + 1;
            nw::eft::EmitterController* emitterController = &emitterSet->mControllers[createdEmitterNum + v];
            (f32&)emitterController->mEmissionRatio = flt(emitterSet->mControllers[0].mEmissionRatio);
            (f32&)emitterController->mIntervalRatio = intervalRatio2;
            (f32&)emitterController->mLifeRatio = lifeRatio2;
            (f32&)emitterController->mPreCalcCallback = preCalcCallback2;
            (f32&)emitterController->mParticleCallback = particleCallback2;
            (f32&)emitterController->mChildCallback = childCallback;
            nw::eft::EmitterController* emitterController2 = &emitterSet->mControllers[v4];
            v2 += 2;
            f32 intervalRatio3 = flt(emitterSet->mControllers[0].mIntervalRatio);
            f32 lifeRatio3 = flt(emitterSet->mControllers[0].mLifeRatio);
            f32 preCalcCallback3 = flt((s32)emitterSet->mControllers[0].mPreCalcCallback);
            f32 particleCallback3 = flt((s32)emitterSet->mControllers[0].mParticleCallback);
            f32 childCallback2 = flt((s32)emitterSet->mControllers[0].mChildCallback);
            v += 2;
            (f32&)emitterController2->mEmissionRatio = flt(emitterSet->mControllers[0].mEmissionRatio);
            (f32&)emitterController2->mIntervalRatio = intervalRatio3;
            (f32&)emitterController2->mLifeRatio = lifeRatio3;
            (f32&)emitterController2->mPreCalcCallback = preCalcCallback3;
            (f32&)emitterController2->mParticleCallback = particleCallback3;
            (f32&)emitterController2->mChildCallback = childCallback2;
        }
    }
    savedHead[0] = (s32)emitterSet->mSystem;
    savedHead[1] = emitterSet->mEmitterNum;
    savedHead[2] = emitterSet->mCreatedEmitterNum;
    savedHead[3] = emitterSet->mId;
    copy<8>(&savedHead[4], (void*)emitterSet->mEmitters);
    memcpy(&savedHead[12], (void*)emitterSet->mControllers, 0xC0);
    savedHead[60] = emitterSet->mResourceId;
    savedHead[61] = emitterSet->mEmitterSetId;
    savedHead[62] = field<s32>(emitterSet, 0xF8);
    nn::math::MTX34Copy((sead::Matrix34f*)&savedHead[63], &emitterSet->mMatrixSRT);
    nn::math::MTX34Copy((sead::Matrix34f*)&savedHead[75], &emitterSet->mMatrixRT);
    copy<3>(&savedHead[87], &emitterSet->mMatrixScale);
    copy<2>(&savedHead[90], &emitterSet->mOwnParticleScale);
    copy<2>(&savedHead[92], &emitterSet->mEmissionScale);
    copy<2>(&savedHead[94], &emitterSet->mParticleScale);
    copy<3>(&savedHead[96], &emitterSet->mVolumeScale);
    copy<4>(&savedHead[99], &emitterSet->mColor);
    savedHead[103] = bits(emitterSet->mOutwardSpeedRatio);
    savedHead[104] = bits(emitterSet->mDirectionSpeedRatio);
    savedHead[105] = bits(emitterSet->mRandomSpeedRatio);
    copy<3>(&savedHead[106], &emitterSet->mAddedVelocity);
    copy<3>(&savedHead[109], &emitterSet->mDirection);
    savedHead[112] = emitterSet->mStartFrame;
    savedHead[113] = emitterSet->mEmissionPointNum;
    savedHead[114] = (s32)emitterSet->mEmissionPoints;
    field<u8>(savedHead, 0x1CC) = emitterSet->mIsFade;
    field<u8>(savedHead, 0x1CD) = emitterSet->mHasDirection;
    field<u8>(savedHead, 0x1CE) = emitterSet->mIsStopCalc;
    field<u8>(savedHead, 0x1CF) = emitterSet->mHasEndlessParticles;
    emitterSet->kill();
    emitterSet->mSystem = (nw::eft::System*)savedHead[0];
    emitterSet->mEmitterNum = savedHead[1];
    emitterSet->mCreatedEmitterNum = savedHead[2];
    emitterSet->mId = savedHead[3];
    copy<8>((void*)emitterSet->mEmitters, &savedHead[4]);
    memcpy((void*)emitterSet->mControllers, &savedHead[12], 0xC0);
    emitterSet->mResourceId = savedHead[60];
    emitterSet->mEmitterSetId = savedHead[61];
    field<s32>(emitterSet, 0xF8) = savedHead[62];
    copyMatrix(&emitterSet->mMatrixSRT, (sead::Matrix34f*)&savedHead[63]);
    copyMatrix(&emitterSet->mMatrixRT, (sead::Matrix34f*)&savedHead[75]);
    emitterSet->mMatrixScale.x = flt(savedHead[87]);
    emitterSet->mMatrixScale.y = flt(savedHead[88]);
    emitterSet->mMatrixScale.z = flt(savedHead[89]);
    emitterSet->mOwnParticleScale.x = flt(savedHead[90]);
    emitterSet->mOwnParticleScale.y = flt(savedHead[91]);
    emitterSet->mEmissionScale.x = flt(savedHead[92]);
    emitterSet->mEmissionScale.y = flt(savedHead[93]);
    emitterSet->mParticleScale.x = flt(savedHead[94]);
    emitterSet->mParticleScale.y = flt(savedHead[95]);
    emitterSet->mVolumeScale.x = flt(savedHead[96]);
    emitterSet->mVolumeScale.y = flt(savedHead[97]);
    emitterSet->mVolumeScale.z = flt(savedHead[98]);
    copy<4>(&emitterSet->mColor, &savedHead[99]);
    s32 v11 = emitterSetId * 5;
    emitterSet->mOutwardSpeedRatio = flt(savedHead[103]);
    emitterSet->mDirectionSpeedRatio = flt(savedHead[104]);
    emitterSet->mRandomSpeedRatio = flt(savedHead[105]);
    emitterSet->mAddedVelocity.x = flt(savedHead[106]);
    emitterSet->mAddedVelocity.y = flt(savedHead[107]);
    emitterSet->mAddedVelocity.z = flt(savedHead[108]);
    emitterSet->mDirection.x = flt(savedHead[109]);
    emitterSet->mDirection.y = flt(savedHead[110]);
    emitterSet->mDirection.z = flt(savedHead[111]);
    emitterSet->mStartFrame = savedHead[112];
    emitterSet->mEmissionPointNum = savedHead[113];
    emitterSet->mEmissionPoints = (sead::Vector3f*)savedHead[114];
    emitterSet->mIsFade = field<u8>(savedHead, 0x1CC);
    emitterSet->mHasDirection = field<u8>(savedHead, 0x1CD);
    emitterSet->mIsStopCalc = field<u8>(savedHead, 0x1CE);
    emitterSet->mEmitterNum = 0;
    emitterSet->mHasEndlessParticles = false;
    savedHead[116] = (s32)&mFreeEmitterNum;
    s32 neededEmitterNum = field<s32>(mResources[resourceId]->mEmitterSets, v11 * 8 + 0x8);
    if (neededEmitterNum <= mFreeEmitterNum) {
        s32 emitterIndex = neededEmitterNum - 1;
        if (neededEmitterNum - 1 >= 0) {
            s32 groupEntry = (s32)((u8*)this + groupId * 4);
            savedHead[117] = (v11 << 3) + 4;
            for (;;) {
                nw::eft::EmitterInstance* emitters = mEmitters;
                s32 emitterNumMask = mEmitterNumMask;
                s32 i = 0;
                for (;;) {
                    s32 v15 = mLastEmitterIndex + 1 & emitterNumMask;
                    mLastEmitterIndex = v15;
                    if (!emitters[v15].mCalc) break;
                    i++;
                    if (mMaxEmitterNum <= i) goto L10C;
                }
                s32 v16 = mLastEmitterIndex * 0xF;
                s32 v17 = v16 * 3;
                s32 emitter = (s32)((u8*)emitters + v17 * 4);
                if ((s32)((u8*)emitters + v17 * 4) == 0) break;
                s32 emitterNum = emitterSet->mEmitterNum;
                emitterSet->mEmitterNum = emitterNum + 1;
                emitterSet->mEmitters[emitterNum] = (nw::eft::EmitterInstance*)emitter;
                field<s32>(emitter, 0x10) = (s32)&emitterSet->mControllers[emitterIndex];
                field<s32>(emitter, 0xC) = (s32)emitterSet;
                field<s32>(emitter, 0x14) = emitterSet->mId;
                field<f32>(emitter, 0x84) = 1.0f;
                s32 firstEmitter = field<s32>(groupEntry, 0x1C);
                if (firstEmitter == 0) {
                    v20 = 0;
                    field<s32>(groupEntry, 0x1C) = emitter;
                    field<s32>(emitter, 0xA0) = v20;
                } else {
                    field<s32>(firstEmitter, 0x9C) = emitter;
                    v20 = 0;
                    field<s32>(emitter, 0xA0) = field<s32>(groupEntry, 0x1C);
                    field<s32>(groupEntry, 0x1C) = emitter;
                }
                field<s32>(emitter, 0x9C) = v20;
                field<s32>(savedHead[116], 0x0) = mFreeEmitterNum - 1;
                s32 emitterData = field<s32>(field<s32>(mResources[resourceId]->mEmitterSets, savedHead[117]), emitterIndex * 8 + 0x4);
                field<s32>(emitter, 0x0) = 0;
                field<s32>(emitter, 0xA8) = emitterData;
                field<s32>(emitter, 0x88) = -1;
                field<s32>(emitter, 0x8C) = 0;
                field<s32>(emitter, 0x90) = 0;
                field<s32>(emitter, 0x94) = 0;
                s32 fixedSeed = field<s32>(emitterData, 0x8);
                if (fixedSeed == 0) {
                    u32 randomSeed = random->getU32();
                    field<u16>(emitter, 0x78) = randomSeed;
                    field<s32>(emitter, 0x7C) = randomSeed;
                    field<u16>(emitter, 0x7A) = randomSeed >> 16;
                } else {
                    field<u16>(emitter, 0x78) = fixedSeed;
                    field<u16>(emitter, 0x7A) = (u32)fixedSeed >> 16;
                    field<s32>(emitter, 0x7C) = fixedSeed;
                }
                if (field<s32>(field<s32>(emitter, 0xA8), 0x84) == 0x7FFFFFFF) emitterSet->mHasEndlessParticles = true;
                field<s32>(emitter, 0xAC) = 0;
                field<s32>(emitter, 0xB0) = 0;
                emitterIndex--;
                field<s32>(emitter, 0x8) = groupId;
                s32 v25 = field<s32>(emitter, 0xA8);
                field<s32>(emitter, 0xA4) = (s32)mEmitterCalcs[field<s32>(v25, 0x0)];
                s32 seedValue = field<s32>(emitter, 0x7C);
                s32 v27 = field<s32>(v25, 0x7C);
                field<s32>(emitter, 0x7C) = seedValue * 0x41C64E6D + 0x3039;
                s32 v28 = field<s32>(v25, 0x78);
                field<s32>(emitter, 0x4) = 0x7FFFFFFF;
                field<s32>(emitter, 0x80) = v28 - (seedValue * (v27 >> 0x1F) + (v27 * 0 + (s32)(((s64)((u64)(u32)seedValue * (u32)v27)) >> 32)));
                if (emitterIndex < 0) goto L177;
            }
        L10C:;
            warn("\203\107\203\176\203\142\203\136\202\252\214\315\212\211\202\265\202\334\202\265\202\275\n" /* エミッタが枯渇しました
 */);
        }
    L177:;
        emitterSet->mCreatedEmitterNum = emitterSet->mEmitterNum;
        mCreatedEmitterSetNum++;
    }
}

void nw::eft::System::setStripeBuffer(void* vertexBuffer, void* indexBuffer, s32 maxVertexNum)
{
    s32 v = maxVertexNum * 3;
    nw::eft::Renderer* renderer = mRenderer;
    s32 v2 = (s32)((u8*)vertexBuffer + v * 4);
    field<s32>(renderer, 0x5F448) = 0;
    field<s32>(renderer, 0x5F450) = 0;
    field<s32>(renderer, 0x5F458) = (s32)vertexBuffer;
    field<s32>(renderer, 0x5F45C) = v2;
    field<s32>(renderer, 0x5F460) = v2 + (v << 2);
    field<s32>(renderer, 0x5F44C) = maxVertexNum;
    field<s32>(renderer, 0x5F454) = (s32)indexBuffer;
    field<u8>(renderer, 0x5FBFC) = 0;
}

bool nw::eft::System::createEmitterSet(nw::eft::Handle* handle, const sead::Matrix34f& mtx, s32 emitterSetId, s32 resourceId, s32 groupId, u32 emitterMask)
{
    s32 isCreated;
    s32 emitterSetIndex;
    s32 v = emitterSetId * 5;
    sead::Random* random = sGlobalRandom;
    s32 neededEmitterNum = field<s32>(mResources[resourceId]->mEmitterSets, v * 8 + 0x8);
    if (mFreeEmitterNum >= neededEmitterNum) {
        nw::eft::EmitterSet* emitterSets = mEmitterSets;
        s32 emitterSetNumMask = mEmitterSetNumMask;
        s32 searchNum = 0;
        for (;;) {
            emitterSetIndex = mLastEmitterSetIndex + 1 & emitterSetNumMask;
            mLastEmitterSetIndex = emitterSetIndex;
            if (emitterSets[emitterSetIndex].mEmitterNum == 0) break;
            searchNum++;
            if (mMaxEmitterSetNum > searchNum) continue;
            handle->mEmitterSet = NULL;
        L36:;
            warn("\203\107\203\176\203\142\203\136\203\132\203\142\203\147\202\252\214\315\212\211\202\265\202\334\202\265\202\275\n" /* エミッタセットが枯渇しました
 */);
            isCreated = 0;
            return isCreated;
        }
        s32 lastEmitterSetIndex = mLastEmitterSetIndex;
        s32 v5 = lastEmitterSetIndex * 0x1D;
        s32 emitterSet = (s32)((u8*)emitterSets + v5 * 16);
        handle->mEmitterSet = (nw::eft::EmitterSet*)emitterSet;
        if ((s32)((u8*)emitterSets + v5 * 16) == 0) goto L36;
        copyMatrix((sead::Matrix34f*)(emitterSet + 0xFC), (sead::Matrix34f*)&mtx);
        copyMatrix((sead::Matrix34f*)(emitterSet + 0x12C), (sead::Matrix34f*)&mtx);
        s32 emitterIndex = neededEmitterNum - 1;
        field<s32>(emitterSet, 0x15C) = bits(sead::Vector3f::ones.x);
        field<s32>(emitterSet, 0x160) = bits(sead::Vector3f::ones.y);
        field<s32>(emitterSet, 0x164) = bits(sead::Vector3f::ones.z);
        field<s32>(emitterSet, 0x180) = bits(sead::Vector3f::ones.x);
        field<s32>(emitterSet, 0x184) = bits(sead::Vector3f::ones.y);
        field<s32>(emitterSet, 0x188) = bits(sead::Vector3f::ones.z);
        field<s32>(emitterSet, 0x170) = bits(sead::Vector3f::ones.x);
        field<s32>(emitterSet, 0x174) = bits(sead::Vector3f::ones.y);
        field<f32>(emitterSet, 0x178) = 1.0f;
        field<f32>(emitterSet, 0x17C) = 1.0f;
        field<s32>(emitterSet, 0x1C0) = 0;
        field<f32>(emitterSet, 0x16C) = 1.0f;
        field<f32>(emitterSet, 0x168) = 1.0f;
        field<f32>(emitterSet, 0x198) = 1.0f;
        field<f32>(emitterSet, 0x194) = 1.0f;
        field<f32>(emitterSet, 0x190) = 1.0f;
        field<f32>(emitterSet, 0x18C) = 1.0f;
        field<f32>(emitterSet, 0x1A4) = 1.0f;
        field<f32>(emitterSet, 0x1A0) = 1.0f;
        field<f32>(emitterSet, 0x19C) = 1.0f;
        field<f32>(emitterSet, 0x1B0) = 0.0f;
        field<f32>(emitterSet, 0x1AC) = 0.0f;
        field<f32>(emitterSet, 0x1A8) = 0.0f;
        field<u8>(emitterSet, 0x1CD) = 0;
        field<u8>(emitterSet, 0x1CC) = 0;
        field<u8>(emitterSet, 0x1CE) = 0;
        field<u8>(emitterSet, 0x1CF) = 0;
        field<s32>(emitterSet, 0x1C4) = 0;
        field<s32>(emitterSet, 0xC) = mCreateId;
        field<s32>(emitterSet, 0xF0) = resourceId;
        field<s32>(emitterSet, 0xF4) = emitterSetId;
        handle->mEmitterSetId = mCreateId;
        if (neededEmitterNum - 1 >= 0) {
            s32 groupEntry = (s32)((u8*)this + groupId * 4);
            for (;;) {
                if ((s32)(emitterMask & lsl(1, emitterIndex)) != 0) {
                    nw::eft::EmitterInstance* emitters = mEmitters;
                    s32 emitterNumMask = mEmitterNumMask;
                    for (;;) {
                        s32 v9 = mLastEmitterIndex + 1 & emitterNumMask;
                        mLastEmitterIndex = v9;
                        if (!emitters[v9].mCalc) break;
                        searchNum++;
                        if (mMaxEmitterNum <= searchNum) goto L9D;
                    }
                    s32 v10 = mLastEmitterIndex * 0xF;
                    s32 v11 = v10 * 3;
                    s32 emitter = (s32)((u8*)emitters + v11 * 4);
                    if ((s32)((u8*)emitters + v11 * 4) == 0) break;
                    s32 emitterOrder = field<s32>(emitterSet, 0x4);
                    field<s32>(emitterSet, 0x4) = emitterOrder + 1;
                    field<s32>(emitterSet, emitterOrder * 4 + 0x10) = emitter;
                    s32 v14 = emitterSet + emitterIndex * 0x18 + 0x30;
                    field<s32>(emitter, 0x10) = v14;
                    field<s32>(emitter, 0xC) = emitterSet;
                    field<s32>(v14, 0x0) = 0x100;
                    field<s32>(v14, 0x4) = 0x100;
                    field<s32>(v14, 0x8) = 0x100;
                    field<s32>(v14, 0xC) = 0;
                    field<s32>(v14, 0x10) = 0;
                    field<s32>(v14, 0x14) = 0;
                    field<s32>(emitter, 0x14) = mCreateId;
                    field<f32>(emitter, 0x84) = 1.0f;
                    s32 firstEmitter = field<s32>(groupEntry, 0x1C);
                    if (firstEmitter == 0) {
                        field<s32>(groupEntry, 0x1C) = emitter;
                        field<s32>(emitter, 0xA0) = 0;
                    } else {
                        field<s32>(firstEmitter, 0x9C) = emitter;
                        field<s32>(emitter, 0xA0) = field<s32>(groupEntry, 0x1C);
                        field<s32>(groupEntry, 0x1C) = emitter;
                    }
                    field<s32>(emitter, 0x9C) = 0;
                    mFreeEmitterNum--;
                    s32 emitterData = field<s32>(field<s32>(mResources[resourceId]->mEmitterSets, v * 8 + 0x4), emitterIndex * 8 + 0x4);
                    field<s32>(emitter, 0x0) = 0;
                    field<s32>(emitter, 0x88) = -1;
                    field<s32>(emitter, 0xA8) = emitterData;
                    field<s32>(emitter, 0x8C) = 0;
                    field<s32>(emitter, 0x90) = 0;
                    field<s32>(emitter, 0x94) = 0;
                    s32 fixedSeed = field<s32>(emitterData, 0x8);
                    if (fixedSeed == 0) {
                        u32 randomSeed = random->getU32();
                        field<u16>(emitter, 0x78) = randomSeed;
                        field<s32>(emitter, 0x7C) = randomSeed;
                        field<u16>(emitter, 0x7A) = randomSeed >> 16;
                    } else {
                        field<u16>(emitter, 0x78) = fixedSeed;
                        field<u16>(emitter, 0x7A) = (u32)fixedSeed >> 16;
                        field<s32>(emitter, 0x7C) = fixedSeed;
                    }
                    if (field<s32>(field<s32>(emitter, 0xA8), 0x84) == 0x7FFFFFFF) field<u8>(emitterSet, 0x1CF) = 1;
                    field<s32>(emitter, 0xAC) = 0;
                    field<s32>(emitter, 0xB0) = 0;
                    field<s32>(emitter, 0x8) = groupId;
                    s32 v20 = field<s32>(emitter, 0xA8);
                    field<s32>(emitter, 0xA4) = (s32)mEmitterCalcs[field<s32>(v20, 0x0)];
                    s32 seedValue = field<s32>(emitter, 0x7C);
                    s32 v22 = field<s32>(v20, 0x7C);
                    field<s32>(emitter, 0x7C) = seedValue * 0x41C64E6D + 0x3039;
                    s32 v23 = field<s32>(v20, 0x78);
                    field<s32>(emitter, 0x4) = 0x7FFFFFFF;
                    field<s32>(emitter, 0x80) = v23 - (seedValue * (v22 >> 0x1F) + (v22 * 0 + (s32)(((s64)((u64)(u32)seedValue * (u32)v22)) >> 32)));
                }
                emitterIndex--;
                if (emitterIndex < 0) goto L12A;
            }
        L9D:;
            warn("\203\107\203\176\203\142\203\136\202\252\214\315\212\211\202\265\202\334\202\265\202\275\n" /* エミッタが枯渇しました
 */);
        }
    L12A:;
        field<s32>(emitterSet, 0x8) = field<s32>(emitterSet, 0x4);
        mCreatedEmitterSetNum++;
        mCreateId++;
        isCreated = 1;
    } else {
        warn("\203\107\203\176\203\142\203\136\202\252\214\315\212\211\202\265\202\334\202\265\202\275\n" /* エミッタが枯渇しました
 */);
        isCreated = 0;
    }
    return isCreated;
}

nw::eft::PtclStripe* nw::eft::System::allocStripe(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle)
{
    nw::eft::PtclStripe** p;
    nw::eft::PtclStripe* stripes = mStripes;
    s32 stripeNumMask = mStripeNumMask;
    s32 i = 0;
    for (;;) {
        s32 v = mLastStripeIndex + 1 & stripeNumMask;
        mLastStripeIndex = v;
        if (!stripes[v].mData) break;
        i++;
        if (mMaxStripeNum <= i) {
            warn("\203\130\203\147\203\211\203\103\203\166\202\252\214\315\212\211\202\265\202\334\202\265\202\275\n" /* ストライプが枯渇しました
 */);
            return NULL;
        }
    }
    s32 groupEntry = (s32)((u8*)this + emitter->mGroupId * 4);
    nw::eft::PtclStripe* ptclStripe = &stripes[mLastStripeIndex];
    s32 firstStripe = field<s32>(groupEntry, 0x428);
    if (firstStripe == 0) {
        field<s32>(groupEntry, 0x428) = (s32)ptclStripe;
        p = &ptclStripe->mPrev;
        ptclStripe->mNext = NULL;
    } else {
        field<s32>(firstStripe, 0x2680) = (s32)ptclStripe;
        p = &ptclStripe->mPrev;
        ptclStripe->mNext = (nw::eft::PtclStripe*)field<s32>(groupEntry, 0x428);
        field<s32>(groupEntry, 0x428) = (s32)ptclStripe;
    }
    *p = NULL;
    ptclStripe->mRear = 0;
    ptclStripe->mParticle = particle;
    ptclStripe->mFront = 0;
    ptclStripe->mHistoryNum = 0;
    ptclStripe->mData = emitter->mData;
    ptclStripe->mGroupId = emitter->mGroupId;
    ptclStripe->mCounter = 0;
    ptclStripe->unk2640 = 0.0f;
    ptclStripe->unk263C = 0.0f;
    ptclStripe->mHistory[0].mDirection = sead::Vector3f::zero;
    return ptclStripe;
}

u32* nw::eft::System::renderEmitter(u32* command, s32 groupId)
{
    s32 renderedNum;
    nw::eft::EmitterInstance* emitterGroups = mEmitterGroups[groupId];
    while (emitterGroups) {
        if (emitterGroups->mEmitterSet->mIsStopCalc == 0) {
            void* particleRenderer = emitterGroups->mCalc;
            command = (u32*)vcall<s32>(particleRenderer, 0x0, (s32)command, (s32)emitterGroups, (s32)&renderedNum);
            if (emitterGroups->mData->mCalcType == 2) {
                mRenderedStripeParticleNum += renderedNum;
                mRenderedStripeEmitterNum++;
            } else {
                mRenderedParticleNum += renderedNum;
            }
        }
        emitterGroups = emitterGroups->mNext;
        mRenderedEmitterNum++;
    }
    return command;
}

u32* nw::eft::System::endRenderParticle(u32* command)
{
    return mRenderer->endRender(command);
}

void nw::eft::initStripeIndexBuffer(u16* indexBuffer, s32 num)
{
    if (num > 0) {
        u16* index = indexBuffer;
        s32 restNum = num;
        s32 i = 0;
        do {
            s32 v2 = (i << 1) + 2;
            s32 v3 = (i << 1) + 1;
            *index = 0xFFFF & i << 1;
            index[1] = v2;
            index[2] = v3;
            index[5] = (i << 1) + 3;
            index[3] = v3;
            index[4] = v2;
            restNum--;
            index = &index[6];
            i++;
        } while (restNum != 0);
    }
    flushDataCache(indexBuffer, num * 0xC);
}

u32* nw::eft::System::beginRenderParticle(u32* command)
{
    mRenderer->mShaderType = 0;
    u32* p = mRenderer->useParticleShader(command);
    mRenderedEmitterNum = 0;
    mRenderedStripeEmitterNum = 0;
    mRenderedParticleNum = 0;
    mRenderedStripeParticleNum = 0;
    mCreatedParticleNum = 0;
    mRenderedStripeNum = 0;
    mRenderedStripeVertexNum = 0;
    sEmitterLastCombinerType = 0x1C;
    sEmitterLastBlendType = 4;
    sEmitterLastDepthTestType = 0;
    sEmitterLastTexture = NULL;
    return p;
}

u32* nw::eft::Renderer::beginRender(u32* command, const sead::Matrix44f& projection, const sead::Matrix34f& view, const sead::Matrix34f& billboardView)
{
    s32 m;
    memcpy(command, (void*)data_003AD75C, 0x148);
    command[82] = mProjSymbol.mStart | (s32)0x80000000;
    command[83] = 0xF02C0;
    nn::gr::writeUniformMatrix44(&command[84], projection, 0xFF02C1);
    command[102] = mViewSymbol.mStart | (s32)0x80000000;
    command[103] = 0xF02C0;
    nn::gr::writeUniformMatrix34(&command[104], view, 0xBF02C1);
    command[120] = 0;
    command[121] = 0xFF02C1;
    command[118] = (s32)(s32)0x80000000;
    command[119] = 0xF02C0;
    command[122] = bits(billboardView.m[0][2]);
    command[123] = bits(billboardView.m[0][1]);
    m = bits(billboardView.m[0][0]);
    command[125] = 0;
    command[124] = m;
    command[126] = bits(billboardView.m[1][2]);
    command[127] = bits(billboardView.m[1][1]);
    s32 m2 = bits(billboardView.m[1][0]);
    command[129] = 0;
    command[128] = m2;
    command[130] = bits(billboardView.m[2][2]);
    command[131] = bits(billboardView.m[2][1]);
    s32 m3 = bits(billboardView.m[2][0]);
    command[133] = 0;
    command[132] = m3;
    command[134] = bits(billboardView.m[2][2]);
    command[135] = bits(billboardView.m[1][2]);
    command[136] = bits(billboardView.m[0][2]);
    return &command[138];
}

u32* nw::eft::Renderer::renderStripe(u32* command, nw::eft::PtclStripe* stripe, s32 vertexNum)
{
    u32* p3;
    u32* p4;
    s32 v = 0xF0111 & ~(0x2614 >> 4);
    nw::eft::EmitterData* emitterData = stripe->mData;
    u16 stripeOffset = emitterData->mStripeOffset;
    *command = 1;
    command[1] = 0xF0111;
    u32* p = &command[4];
    command[2] = 1;
    command[3] = v;
    nn::gr::Texture* texture = emitterData->mTexture;
    if (mLastTexture != texture) {
        *p = 0x11001;
        p[1] = v - 0x90;
        s32 v2 = v - 0x90 | 2;
        (f32&)p[2] = field<f32>(texture, 0xAC);
        p[3] = v2;
        (f32&)p[4] = field<f32>(texture, 0xA8);
        p[5] = v2 | 1;
        (f32&)p[6] = field<f32>(texture, 0xB0);
        p[7] = (v2 | 1) + 1;
        p[8] = texture->mUnit0.mAddress >> 3;
        p[9] = v - 0x8B;
        p[10] = texture->mUnit0.mFormat;
        p[11] = v - 0x82;
        p = &p[12];
        mLastTexture = emitterData->mTexture;
    }
    s32 blendType = emitterData->mBlendType;
    if (mLastBlendType != blendType) {
        *p = sStripeBlendFuncs[blendType];
        p[1] = 0xF0101;
        p = &p[2];
        mLastBlendType = emitterData->mBlendType;
    }
    s32 depthType = emitterData->mDepthTestType;
    if (mLastDepthTestType != depthType) {
        u32 sStripeDepthColorMasks2 = sStripeDepthColorMasks[depthType];
        p[1] = 0xF0107;
        *p = sStripeDepthColorMasks2;
        p[2] = sStripeAlphaTests[emitterData->mDepthTestType];
        p[3] = 0x30104;
        u32 sStripeColorBufferReads2 = sStripeColorBufferReads[emitterData->mDepthTestType];
        p[5] = 0x10112;
        p[4] = sStripeColorBufferReads2;
        p[6] = sStripeDepthBufferReads[emitterData->mDepthTestType];
        p[7] = 0x10114;
        u32 sStripeDepthBufferWrites2 = sStripeDepthBufferWrites[emitterData->mDepthTestType];
        p[9] = 0x10115;
        p[8] = sStripeDepthBufferWrites2;
        p = &p[10];
        mLastDepthTestType = emitterData->mDepthTestType;
    }
    *p = 1;
    p[1] = 0xF0111;
    p[2] = 1;
    p[3] = v;
    s32 combinerType = emitterData->mCombinerType;
    u32* p2 = &p[4];
    if (mLastCombinerType == combinerType) {
        *p2 = (u8)toUInt(emitterData->mConstantColor.x * stripe->mColor.r) | (u8)toUInt(emitterData->mConstantColor.y * stripe->mColor.g) << 8 | (u8)toUInt(emitterData->mConstantColor.z * stripe->mColor.b) << 16;
        p2[1] = 0xF00C3;
        p3 = &p2[2];
    } else {
        nw::eft::CompactCombinerCommand* combinerCommand = &sCompactCombinerCommands[combinerType];
        *p2 = combinerCommand->mCommand[0];
        p2[1] = combinerCommand->mCommand[1];
        p2[2] = combinerCommand->mCommand[2];
        p2[3] = combinerCommand->mCommand[3];
        p2[4] = (u8)toUInt(emitterData->mConstantColor.x * stripe->mColor.r) | (u8)toUInt(emitterData->mConstantColor.y * stripe->mColor.g) << 8 | (u8)toUInt(emitterData->mConstantColor.z * stripe->mColor.b) << 16;
        p2[5] = combinerCommand->mCommand[5];
        p2[6] = combinerCommand->mCommand[6];
        p2[7] = combinerCommand->mCommand[7];
        p2[8] = combinerCommand->mCommand[8];
        p2[9] = combinerCommand->mCommand[9];
        p3 = &p2[10];
        mLastCombinerType = emitterData->mCombinerType;
    }
    if ((s32)(emitterData->mFlags & 128) == 0) {
        p3[1] = 0x500E0;
        p4 = &p3[2];
        *p3 = 0;
    } else {
        p4 = &p3[2];
        s32 sEmitterFogMode2 = sEmitterFogMode;
        p3[1] = 0x500E0;
        *p3 = sEmitterFogMode2;
    }
    *p4 = (s32)(s32)0x8000000C;
    p4[1] = 0xF02C0;
    (f32&)p4[2] = stripe->mTextureOffset.y + stripe->unk2640;
    p4[3] = 0x7F02C1;
    (f32&)p4[4] = stripe->mTextureOffset.x + stripe->unk263C;
    p4[5] = bits(stripe->mTextureScale.y);
    p4[6] = bits(stripe->mTextureScale.x);
    (f32&)p4[7] = (f32)(u32)field<s32>(emitterData, stripeOffset);
    (f32&)p4[8] = emitterData->mColors[0].b * stripe->mColor.b;
    (f32&)p4[9] = emitterData->mColors[0].g * stripe->mColor.g;
    s32 quadNum = (s32)((s32)(vertexNum + ((u32)vertexNum >> 0x1F)) >> 1) - 1;
    (f32&)p4[10] = emitterData->mColors[0].r * stripe->mColor.r;
    field<s32>(this, 0x5FBF8) = quadNum * 6;
    field<s32>(this, 0x5FBF4) = nngxGetPhysicalAddr((void*)(field<s32>(this, 0x5F454) + (field<s32>(this, 0x5F450) << 1)));
    p4[13] = 0xF0231;
    p4[12] = 1;
    return ((nn::gr::Vertex*)((u8*)this + 0x5F464))->makeDrawCommand(&p4[14], *(nn::gr::IndexStream*)((u8*)this + 0x5FBF4));
}

u32* nw::eft::System::beginRenderStripe(u32* command)
{
    nw::eft::Renderer* renderer = mRenderer;
    u32* p = ((nn::gr::Shader*)((u8*)renderer + 0x4CB60))->makeFullCommand(command);
    field<s32>(renderer, 0x5F464) = 0;
    __aeabi_memclr((u8*)renderer + 0x5F468, 0x150);
    s32 i = 0;
    do {
        field<u8>(renderer, i + 0x5F5B8) = 0;
        ((nn::gr::VertexStream*)((u8*)renderer + i * 112 + 0x5F5C4))->reset();
        s32 v6 = i * 5;
        i++;
        s32 v7 = (s32)((u8*)renderer + v6 * 4 + 0x5F464);
        field<u8>(v7, 0x6A0) = 0;
        field<f32>(v7, 0x6A4) = 0.0f;
        field<f32>(v7, 0x6A8) = 0.0f;
        field<f32>(v7, 0x6AC) = 0.0f;
        field<f32>(v7, 0x6B0) = 0.0f;
    } while ((u32)i < 0xC);
    ((nn::gr::Vertex*)((u8*)renderer + 0x5F464))->enableAttribute(*(nn::gr::BindSymbol*)((u8*)renderer + 0x4CB48), nngxGetPhysicalAddr((void*)field<s32>(renderer, 0x5F458)), 0xB);
    ((nn::gr::Vertex*)((u8*)renderer + 0x5F464))->enableAttribute(*(nn::gr::BindSymbol*)((u8*)renderer + 0x4CB50), nngxGetPhysicalAddr((void*)field<s32>(renderer, 0x5F45C)), 0xB);
    ((nn::gr::Vertex*)((u8*)renderer + 0x5F464))->enableAttribute(*(nn::gr::BindSymbol*)((u8*)renderer + 0x4CB58), nngxGetPhysicalAddr((void*)field<s32>(renderer, 0x5F460)), 0xF);
    p[1] = 0xF0201;
    *p = 0;
    p[3] = 0xF0202;
    p[2] = 0;
    __aeabi_memclr(&p[4], 0x98);
    p[5] = (s32)(s32)0x823F0203;
    s32 j = 0;
    s32 k = 0xC;
    u32* p2 = &p[42];
    do {
        k--;
        p2[2] = 0;
        p2[3] = 0;
        p2[4] = 0;
        p2[5] = 0;
        *p2 = j;
        p2[1] = (s32)(s32)0x803F0232;
        p2 = &p2[6];
        j++;
    } while (k != 0);
    s32 v19 = field<s32>(renderer, 0x5F464);
    if (v19 == 0) {
        v19 = (s32)((u8*)((nn::gr::Vertex*)((u8*)renderer + 0x5F464))->makeEnableCommand((u32*)((u8*)renderer + 0x5F468)) + -(s32)renderer - 0x5F468) >> 2;
        field<s32>(renderer, 0x5F464) = v19;
    }
    memcpy(&p[114], (u8*)renderer + 0x5F468, v19 << 2);
    u32* p4 = &p[field<s32>(renderer, 0x5F464) + 114];
    s32 v22 = 0x60778 | 0xFF >> 7;
    renderer->mLastTexture = NULL;
    renderer->mLastCombinerType = 0xFF;
    field<u8>(renderer, v22) = 0xFF;
    field<u8>(renderer, (v22 ^ 0xFF >> 6)) = 0xFF;
    return p4;
}

u32* nw::eft::System::endRenderStripe(u32* command)
{
    return mRenderer->endRender(command);
}

u32* nw::eft::Renderer::endRender(u32* command)
{
    memcpy(command, (void*)mEndCommand, mEndCommandNum << 2);
    return &command[mEndCommandNum];
}

bool al::CommandListPatcher::isPatching()
{
    return mIsPatching;
}
