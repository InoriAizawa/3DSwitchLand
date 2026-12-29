#include "Library/Sead/GameFrameworkCtr.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/CommandListPatch.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/DisplayBuffer.hpp"
#include "Library/Nn/GxlowCommands.hpp"
#include "Library/Nn/GxlowFlushDataCache.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/SndSleep.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/CalculateTaskTypes.hpp"
#include "Library/Sead/ControllerMgrInstance.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/FrameBufferBind.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GameFrameworkCtrCreateArg.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/MethodTreeMgr.hpp"
#include "Library/Sead/MethodTreeMgrCtrStereo.hpp"
#include "Library/Sead/MethodTreeMgrCtrTypes.hpp"
#include "Library/Sead/MethodType.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TaskCreators.hpp"
#include "Library/Sead/TaskState.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 data_003EF18C;
extern s32 data_003EF190;
extern nngx::DisplayBuffer* sUpperRightDisplayBuffer;
extern s32 data_0041D0DC;
extern s32 data_0041D0E8;

sead::GameFrameworkCtrStereo::GameFrameworkCtrStereo(const sead::GameFrameworkCtrCreateArg& createArg)
{
    mDisplayState = 0;
    unk38 = 0;
    memcpy(&mCreateArg, &createArg, 0x50);
    mLastVSyncCount = 0;
    mUpperFrameBuffer = NULL;
    mLowerFrameBuffer = NULL;
    mDisplayBufferIndex = 0;
    mCommandListIndex = 0;
    mStartupFrameCount = 0;
    sGameFramework = this;
}

void sead::GameFrameworkCtrStereo::procFrame_()
{
    sGraphics->lockDrawContext();
    nngxBindCmdlist(mCommandLists[mCommandListIndex]);
    sead::FormatFixedSafeString<32> bindLabel("BindCmdList[%d]\n", mCommandLists[mCommandListIndex]);
    procCalc_();
    procDraw_();
    sead::FormatFixedSafeString<32> waitLabel("WaitCmdList[%d]\n", mCommandLists[mCommandListIndex * -1 + 1]);
    waitForCommandList_();
    sGraphics->unlockDrawContext();
    waitVSyncAndSwapBuffers_();
    sGraphics->lockDrawContext();
    nngxBindCmdlist(mCommandLists[mCommandListIndex]);
    sead::FormatFixedSafeString<32> bindLabel2("BindCmdList[%d]\n", mCommandLists[mCommandListIndex]);
    sead::FormatFixedSafeString<32> runLabel("RunCmdList[%d]\n", mCommandLists[mCommandListIndex]);
    al::applyCommandListPatches(mCommandLists[mCommandListIndex]);
    al::flushCommandListPatches();
    nngxRunCmdlist();
    s32 nextListIndex = 1 - mCommandListIndex;
    mCommandListIndex = nextListIndex;
    nngxBindCmdlist(mCommandLists[nextListIndex]);
    sead::FormatFixedSafeString<32> nextBindLabel("BindCmdList[%d]\n", mCommandLists[mCommandListIndex]);
    s32 nextBufferIndex = mDisplayBufferIndex + 1;
    s32 v34 = (s32)(((s64)0x55555556 * nextBufferIndex) >> 32);
    s32 v35 = v34 - (v34 >> 0x1F);
    mDisplayBufferIndex = nextBufferIndex + (v35 - (v35 << 2));
    sGraphics->unlockDrawContext();
    if (mDisplayState == 1 && mStartupFrameCount == 2) {
        nngxStartLcdDisplay();
        mDisplayState = 2;
    }
    s32 startupFrameCount = mStartupFrameCount;
    if (startupFrameCount <= 2) mStartupFrameCount = startupFrameCount + 1;
}

void sead::GameFrameworkCtrStereo::transferLower_()
{
    nn::gr::transferRenderBuffer(mLowerDisplayBuffers[mDisplayBufferIndex], mRenderBuffer, mCreateArg.mLowerX, mCreateArg.mLowerY, 0x500, false);
}

void sead::GameFrameworkCtrStereo::waitForCommandList_()
{
    s32 b10;
    if (mStartupFrameCount <= 0) return;
    nngxBindCmdlist(mCommandLists[mCommandListIndex * -1 + 1]);
    nngxGetCmdlistParameteri(0x201, &b10);
    if (b10 != 0) nngxWaitCmdlistDone();
    nngxStopCmdlist();
    nngxClearCmdlist();
    s32 nextBufferIndex = mDisplayBufferIndex + 2;
    s32 v12 = (s32)(((s64)0x55555556 * nextBufferIndex) >> 32);
    s32 v13 = v12 - (v12 >> 0x1F);
    nngxActiveDisplay(0x400);
    s32 v16 = (s32)((u8*)this + -v13 * 12 + nextBufferIndex * 4);
    nngxBindDisplaybuffer(field<s32>(v16, 0xEC));
    nngxActiveDisplay(0x410);
    nngxBindDisplaybuffer(field<s32>(v16, 0xF8));
    nngxActiveDisplay(0x401);
    nngxBindDisplaybuffer(field<s32>(v16, 0x104));
    nngxBindCmdlist(mCommandLists[mCommandListIndex]);
}

void sead::GameFrameworkCtrStereo::transferUpperLeft_()
{
    nn::gr::transferRenderBuffer(mUpperLeftDisplayBuffers[mDisplayBufferIndex], mRenderBuffer, mCreateArg.mUpperX, mCreateArg.mUpperY, 0x500, false);
}

void sead::GameFrameworkCtrStereo::transferUpperRight_()
{
    nn::gr::transferRenderBuffer(mUpperRightDisplayBuffers[mDisplayBufferIndex], mRenderBuffer, mCreateArg.mUpperX, mCreateArg.mUpperY, 0x500, false);
}

void sead::GameFrameworkCtrStereo::waitVSyncAndSwapBuffers_()
{
    s32 currentVSyncCount;
    s32 sTickFrequencyLow2 = sTickFrequencyLow;
    s32 ticksLow = (s32)((s64)((u64)(u32)0xA * (u32)sTickFrequencyLow2));
    s32 ticksHigh = sTickFrequencyHigh * 0xA + (sTickFrequencyLow2 * 0 + (s32)(((s64)((u64)(u32)0xA * (u32)sTickFrequencyLow2)) >> 32));
    if (mStartupFrameCount <= 0) {
        s32 vSyncCount = nngxCheckVSync(0x402);
        s32 lastVSyncCount = mLastVSyncCount;
        s32 elapsedNum = lastVSyncCount > vSyncCount ? 0x7FFFFFFE - lastVSyncCount + vSyncCount : vSyncCount - lastVSyncCount;
        while ((u32)mCreateArg.mVSyncInterval > (u32)elapsedNum) {
            sead::GraphicsCtr* sGraphics2 = sGraphics;
            sGraphics2->waitForVBlankImpl_();
            elapsedNum++;
        }
        mLastVSyncCount = nngxCheckVSync(0x402);
        return;
    }
    for (;;) {
        currentVSyncCount = nngxCheckVSync(0x402);
        s32 lastVSyncCount2 = mLastVSyncCount;
        s32 vSyncInterval = mCreateArg.mVSyncInterval;
        s32 elapsedNum2 = lastVSyncCount2 > currentVSyncCount ? 0x7FFFFFFE - lastVSyncCount2 + currentVSyncCount : currentVSyncCount - lastVSyncCount2;
        if ((u32)vSyncInterval <= (u32)elapsedNum2) break;
        if (vSyncInterval != elapsedNum2 + 1) {
            sead::sleepThread((s32)(join(ticksLow, ticksHigh) / join(0x3E8, 0)));
        } else {
            sGraphics->lockDrawContext();
            nngxSwapBuffers(0x402);
            sGraphics->unlockDrawContext();
            sead::GraphicsCtr* sGraphics3 = sGraphics;
            sGraphics3->waitForVBlankImpl_();
        }
    }
    sGraphics->lockDrawContext();
    nngxSwapBuffers(0x402);
    sGraphics->unlockDrawContext();
    mLastVSyncCount = currentVSyncCount;
}

// Empty in this game, like the other three that createSystemTasks calls: only the controllers get a task of their own.
void sead::GameFrameworkCtrStereo::vf34()
{

}

void sead::GameFrameworkCtrStereo::vf3C()
{

}

void sead::GameFrameworkCtrStereo::createSystemTasks(sead::TaskBase* rootTask, sead::CreateSystemTaskArg* arg)
{
    createControllerMgr(rootTask);
    vf38();
    vf3C();
    vf34();
    vf40();
}

void sead::GameFrameworkCtrStereo::clearFrameBuffer_(MethodType methodType)
{
    sead::bindFrameBuffer(getMethodFrameBuffer(methodType));
    sead::GraphicsCtr* sGraphics2 = sGraphics;
    sGraphics2->clearImpl_(7, mCreateArg.mClearColor, 0, 1.0f);
}

void sead::GameFrameworkCtrStereo::vf38()
{

}

void sead::GameFrameworkCtrStereo::createControllerMgr(sead::TaskBase* rootTask)
{
    sead::TaskClassID taskClassID;
    taskClassID.mFactory = (void*)&sead::createControllerMgrTask;
    taskClassID.mType = 2;
    s32 systemArg[28];
    ((sead::TaskCreateArg*)systemArg)->initializeForSystemTask(taskClassID);
    ((sead::TaskCreateArg*)systemArg)->mParent = rootTask;
    sead::TaskMgr* taskMgr = mTaskMgr;
    s32 createArg[28];
    memcpy(((sead::TaskCreateArg*)createArg), ((sead::TaskCreateArg*)systemArg), 0x70);
    ((sead::TaskCreateArg*)createArg)->mCreatedCallback = (void*)&sead::setControllerMgrInstance;
    sead::TaskBase* taskBase = taskMgr->createTaskSync((*(sead::TaskCreateArg*)createArg));
    sead::RuntimeTypeInfo::Interface* calculateTaskInfo = (sead::RuntimeTypeInfo::Interface*)sead::CalculateTask::getRuntimeTypeInfoStatic();
    if (taskBase) taskBase->getRuntimeTypeInfo()->isDerived(calculateTaskInfo);
}

void sead::GameFrameworkCtrStereo::onCommandListDone_()
{

}

void sead::GameFrameworkCtrStereo::vf40()
{

}

sead::MethodTreeMgr* sead::GameFrameworkCtrStereo::createMethodTreeMgr_(sead::Heap* heap)
{
    void* p = newFromHeap(0x4D4, heap, 4);
    if (!p) return (sead::MethodTreeMgr*)p;
    new (p) sead::MethodTreeMgrCtrStereo();
    return (sead::MethodTreeMgr*)p;
}

void sead::GameFrameworkCtrStereo::clearMethodFrameBufferDepth(MethodType methodType)
{
    sead::bindFrameBuffer(getMethodFrameBuffer(methodType));
    sead::GraphicsCtr* sGraphics2 = sGraphics;
    sGraphics2->clearImpl_(2, mCreateArg.mClearColor, 0, 1.0f);
}

void sead::GameFrameworkCtrStereo::waitStartDisplayLoop_()
{
    s32 sTickFrequencyLow2 = sTickFrequencyLow;
    s32 ticksHigh = sTickFrequencyHigh * 0xA + (sTickFrequencyLow2 * 0 + (s32)(((s64)((u64)(u32)0xA * (u32)sTickFrequencyLow2)) >> 32));
    for (;;) {
        sGraphics->lockDrawContext();
        mTaskMgr->calcCreation_();
        mTaskMgr->afterCalc();
        sGraphics->unlockDrawContext();
        if (mTaskMgr->mRootTask || mDisplayState != 0) break;
        s32 ticksLow = (s32)((s64)((u64)(u32)0xA * (u32)sTickFrequencyLow2));
        sead::sleepThread((s32)(join(ticksLow, ticksHigh) / join(0x3E8, 0)));
    }
    sead::MethodTreeMgr* methodTreeMgr = mMethodTreeMgr;
    methodTreeMgr->pauseAll(false);
    if (mDisplayState == 0) mDisplayState = 1;
}

void sead::GameFrameworkCtrStereo::initRun_(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

void sead::GameFrameworkCtrStereo::runImpl_()
{
    waitStartDisplayLoop_();
    mainLoop_();
}

void sead::GameFrameworkCtrStereo::mainLoop_()
{
    mLastVSyncCount = nngxCheckVSync(0x402);
    for (;;) {
        procFrame_();
    }
}

void sead::GameFrameworkCtrStereo::procCalc_()
{
    mTaskMgr->calcCreation_();
    sead::MethodTreeMgr* methodTreeMgr = mMethodTreeMgr;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr);
    ((sead::MethodTreeMgrCtrStereo*)methodTreeMgrCtr)->calc();
    mTaskMgr->afterCalc();
}

void sead::GameFrameworkCtrStereo::procDraw_()
{
    sead::MethodTreeMgr* methodTreeMgr = mMethodTreeMgr;
    sead::MethodTreeMgrCtrStereo* methodTreeMgrCtrStereo = sead::DynamicCast<sead::MethodTreeMgrCtrStereo>(methodTreeMgr);
    sead::bindFrameBuffer(mUpperFrameBuffer);
    clearFrameBuffer_(cMethodType_TopLeftAppDraw);
    methodTreeMgrCtrStereo->drawTopLeft();
    transferUpperLeft_();
    sead::bindFrameBuffer(mUpperFrameBuffer);
    clearFrameBuffer_(cMethodType_TopRightAppDraw);
    methodTreeMgrCtrStereo->drawTopRight();
    transferUpperRight_();
    sead::bindFrameBuffer(mLowerFrameBuffer);
    clearFrameBuffer_(cMethodType_BottomAppDraw);
    methodTreeMgrCtrStereo->drawBottom();
    transferLower_();
    sead::bindFrameBuffer(mUpperFrameBuffer);
}

void al::CommandListPatcher::flush()
{
    mPatchNum = 0;
    if (mIsPatchingNext != mIsPatching) mIsPatching = mIsPatchingNext;
    if (mFlushStart != mFlushEnd) flushDataCache(mFlushStart, (s32)(mFlushEnd - mFlushStart));
    mFlushStart = NULL;
    mFlushEnd = NULL;
}

void al::CommandListPatcher::apply(s32 commandList)
{
    u32 b30;
    s32 requestSize[2];
    al::CommandListPatch* patch;
    al::CommandListPatch* nextPatch;
    s32 commandSize;
    u32* address;
    s32 i = 0;
    s32 patchNum = mPatchNum;
    s32 v = i;
    if (patchNum > 0) {
        al::CommandListPatch* patches = mPatches;
        for (;;) {
            patch = &patches[i];
            if (patch->mCommandList == commandList) break;
            i++;
            if (patchNum <= i) return;
        }
        if (patch) {
            s32 lastRequestIndex = -1;
            do {
                s32 j = 0;
                if (patch) {
                    s32 v3 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)patch + -(s32)mPatches)) >> 32);
                    j = (v3 >> 1) - (v3 >> 0x1F) + 1;
                }
                s32 patchNum2 = mPatchNum;
                if (patchNum2 > j) {
                    al::CommandListPatch* patches2 = mPatches;
                    do {
                        nextPatch = &patches2[j];
                        if (nextPatch->mCommandList == commandList) goto L2A;
                        j++;
                    } while (patchNum2 > j);
                }
                nextPatch = (al::CommandListPatch*)v;
            L2A:;
                s32 requestIndex = patch->mRequestIndex;
                if (requestIndex != lastRequestIndex) {
                    al::getCommandRequest(&b30, (u32*)requestSize, requestIndex);
                    s32 requestIndex2 = patch->mRequestIndex;
                    lastRequestIndex = requestIndex2;
                    al::setCommandRequestSize(requestIndex2, (s32)((u8*)patch->mAddress + -b30 + 0x10));
                    void* p = (void*)b30;
                    s32 flushSize = field<s32>(requestSize, 0x0);
                    if (!sIsFlushGathered) {
                        flushDataCache(p, flushSize);
                    } else {
                        u8* flushStart = mFlushStart;
                        if (!flushStart || (u32)flushStart > (u32)p) mFlushStart = (u8*)p;
                        u8* flushEnd = mFlushEnd;
                        if (!flushEnd || (u32)(s32)((u8*)p + flushSize) > (u32)(s32)flushEnd) mFlushEnd = (u8*)((u8*)p + flushSize);
                    }
                }
                if (!nextPatch || patch->mRequestIndex != nextPatch->mRequestIndex) {
                    address = patch->mAddress;
                    commandSize = field<s32>(requestSize, 0x0) - (s32)((u8*)address + -b30 + 0x10);
                } else {
                    commandSize = (s32)((u8*)nextPatch->mAddress + -(s32)patch->mAddress);
                    address = patch->mAddress;
                }
                al::writeCommandBufferSize(address, commandSize);
                patch = nextPatch;
            } while (patch);
        }
    }
}

void al::flushCommandListPatches()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    if (!systemKit->mCommandListPatcher) return;
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    systemKit2->mCommandListPatcher->flush();
}

void al::setCommandRequestSize(s32 requestIndex, s32 size)
{
    s32 requests;
    s32 requestNum[2];
    nngxGetCmdlistParameteri(0x203, (s32*)requestNum);
    nngxGetCmdlistParameteri(0x20B, &requests);
    s32 request = requests + (requestIndex * 7 << 2);
    requests = request;
    s32 flags = field<s32>(request, 0xC);
    field<s32>(request, 0x8) = size;
    field<s32>(request, 0xC) = flags | 4;
}

void al::getCommandRequest(u32* address, u32* size, s32 requestIndex)
{
    s32 requests;
    s32 requestNum;
    nngxGetCmdlistParameteri(0x203, &requestNum);
    nngxGetCmdlistParameteri(0x20B, &requests);
    s32 request = requests + (requestIndex * 7 << 2);
    requests = request;
    *address = field<s32>(request, 0x4);
    *size = field<s32>(request, 0x8);
}

void sead::TaskBase::adjustHeap(s32 index, u32 margin)
{
    s32 keptBlock;
    sead::Heap* heap = (u32)sRootHeapNum > (u32)index ? mHeapArray.mHeaps[index] : mHeapArray.mHeaps[0];
    if (heap && mHeapArray.mIsAdjusted[index] != 1) {
        mHeapArray.mIsAdjusted[index] = true;
        if ((s32)margin == 0) {
            keptBlock = 0;
        } else {
            keptBlock = vcall<s32>(heap, 0x14, margin, 4, margin);
        }
        vcall<void>(heap, 0x10);
        if (keptBlock != 0) vcall<void>(heap, 0x18, keptBlock);
    }
}

bool sead::TaskMgr::changeTaskState_(sead::TaskBase* task, TaskState state)
{
    sead::ListNode* listNode;
    sead::ListImpl* list;
    sead::DelegateThread* prepareThread;
    sead::ListImpl* list2;
    sead::ResourceMgr* sResourceMgr2;
    ((sead::CriticalSection*)this)->lock();
    TaskState state2 = task->mState;
    if (state2 != state) {
        switch (state) {
        case cTaskState_Prepare:
            if (state2 != cTaskState_Created) goto L50;
            task->mState = cTaskState_Prepare;
            appendToList_(&mPrepareList, task);
            prepareThread = mPrepareThread;
            if (prepareThread && !prepareThread->sendMessage(1, 1)) goto L50;
            goto L6F;
        case cTaskState_PrepareDone:
            task->mState = cTaskState_PrepareDone;
            listNode = &task->mListNode;
            list = task->mList;
            if (!list) goto L6F;
            break;
        case cTaskState_Running:
            task->mState = cTaskState_Running;
            list2 = task->mList;
            if (list2) {
                task->mList = NULL;
                task->mListNode.erase();
                list2->mCount--;
            }
            appendToList_(&mActiveList, task);
            sResourceMgr2 = sResourceMgr;
            if (sResourceMgr2) sResourceMgr2->postCreate();
            task->enterCommon();
            goto L6F;
        case cTaskState_Dying:
            task->mState = cTaskState_Dying;
            goto L6F;
        case cTaskState_Destroyable:
            if (state2 != cTaskState_Running) goto L50;
            task->mState = cTaskState_Destroyable;
            task->detachCalcImpl();
            task->detachDrawImpl();
            appendToList_(&mDestroyableList, task);
            goto L6F;
        case cTaskState_Dead:
            task->exit();
            task->mState = cTaskState_Dead;
            listNode = &task->mListNode;
            list = task->mList;
            if (!list) goto L6F;
            break;
        case cTaskState_Created: case cTaskState_Sleep: default:
            goto L50;
        }
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        list->mCount--;
    L6F:;
        ((sead::CriticalSection*)this)->unlock();
        return true;
    }
L50:;
    ((sead::CriticalSection*)this)->unlock();
    return false;
}

sead::TaskBase* sead::TaskMgr::doCreateTask_(const sead::TaskCreateArg& arg, sead::HeapArray* heapArray)
{
    sead::TaskClassID taskClassID;
    sead::TaskConstructArg taskConstructArg;
    s32 previousHeap;
    ((sead::CriticalSection*)this)->lock();
    taskClassID = arg.mClassID;
    u8 tag = arg.mTag;
    sead::Heap* heaps = heapArray->mHeaps[heapArray->mPrimaryHeapIndex];
    if (!heaps) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heaps);
    }
    taskConstructArg.mHeapArray = heapArray;
    taskConstructArg.mTaskMgr = this;
    taskConstructArg.mParameter = NULL;
    taskConstructArg.mParameter = arg.mParameter;
    sead::TaskBase* taskBase = taskClassID.create(taskConstructArg);
    sead::Heap* heap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap);
    taskBase->mClassID = taskClassID;
    taskBase->mTag = tag;
    sead::TaskBase* parent = arg.mParent;
    if (parent) parent->mTreeNode.pushBackChild(taskBase ? &taskBase->mTreeNode : NULL);
    ((sead::CriticalSection*)this)->unlock();
    return taskBase;
}

void sead::TaskMgr::createHeap_(sead::HeapArray* heapArray, const sead::TaskCreateArg& createArg)
{
    s32 heapName[3];
    heapArray->mPrimaryHeapIndex = createArg.mPrimaryHeapIndex;
    s32 sRootHeapNum2 = sRootHeapNum;
    ((sead::CriticalSection*)this)->lock();
    for (s32 i = 0; i < sRootHeapNum2; i++) {
        sead::TaskHeapPolicy* taskHeapPolicy = (sead::TaskHeapPolicy*)&createArg.mHeapPolicies[0];
        if ((u32)sRootHeapNum > (u32)i) taskHeapPolicy = &taskHeapPolicy[i];
        if (!taskHeapPolicy->mIsNotCreated) {
            sead::Heap* parent = taskHeapPolicy->mParent;
            if (!parent) {
                sead::TaskBase* parentTask = createArg.mParent;
                parent = parentTask ? parentTask->mHeapArray.mHeaps[i] : mHeapArray.mHeaps[i];
            }
            if (parent) {
                u32 size = taskHeapPolicy->mSize;
                s32 direction = !taskHeapPolicy->mIsBackward ? 1 : -1;
                new (((sead::SafeString*)heapName)) sead::SafeString("TaskHeap");
                heapArray->mHeaps[i] = ::create(size, (*(sead::SafeString*)heapName), parent, direction, false);
                goto L33;
            }
        }
        heapArray->mHeaps[i] = NULL;
    L33:;
    }
    ((sead::CriticalSection*)this)->unlock();
}

void sead::MethodTreeMgrCtrStereo::drawTopRight()
{
    mRightRootDrawNode.call();
}

void sead::MethodTreeNode::call()
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (criticalSection) criticalSection->lock();
    if ((mPauseFlag & 1) == 0) mDelegate.invoke();
    sead::TreeNode* child = mTreeNode.mChild;
    if (child) {
        s32 pauseFlag = mPauseFlag;
        if (pauseFlag << 0x1E >= 0) {
            do {
                ((sead::MethodTreeNode*)field<s32>(child, 0x10))->callRec();
                child = (sead::TreeNode*)field<s32>(field<s32>(child, 0x10), 0x18);
            } while (child);
        }
    }
    sead::CriticalSection* criticalSection2 = mCriticalSection;
    if (!criticalSection2) return;
    criticalSection2->unlock();
}

void sead::MethodTreeNode::callRec()
{
    if ((mPauseFlag & 1) == 0) mDelegate.invoke();
    sead::TreeNode* child = mTreeNode.mChild;
    if (child) {
        s32 pauseFlag = mPauseFlag;
        if (pauseFlag << 0x1E >= 0) {
            do {
                ((sead::MethodTreeNode*)field<s32>(child, 0x10))->callRec();
                child = (sead::TreeNode*)field<s32>(field<s32>(child, 0x10), 0x18);
            } while (child);
        }
    }
}

void nngx::splitDrawCmdlistIfUsed()
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    u32* sCommandPointer2 = sCommandPointer;
    s32 usedSize = (s32)((u8*)sCommandPointer2 + -(s32)sBoundCommandList2->mBuffer);
    sBoundCommandList2->mUsedBufferSize = usedSize;
    if (sBoundCommandList2->mSplitOffset == usedSize) return;
    if ((usedSize & 8) != 0) {
        sBoundCommandList2->mUsedBufferSize = usedSize + 0x18;
    } else {
        sBoundCommandList2->mUsedBufferSize = usedSize + 32;
        if (sCommandPointer2 < sCommandBufferEnd) {
            *sCommandPointer2 = 0;
            sCommandPointer2[1] = 0x8025E;
            sCommandPointer = &sCommandPointer2[2];
        }
    }
    u32* sCommandPointer3 = sCommandPointer;
    if (sCommandPointer3 < sCommandBufferEnd) {
        *sCommandPointer3 = 1;
        sCommandPointer3[1] = 0xF0111;
        sCommandPointer3 = &sCommandPointer3[2];
        sCommandPointer = sCommandPointer3;
    }
    if (sCommandPointer3 < sCommandBufferEnd) {
        *sCommandPointer3 = 1;
        sCommandPointer3[1] = 0xF0110;
        sCommandPointer3 = &sCommandPointer3[2];
        sCommandPointer = sCommandPointer3;
    }
    if (sCommandPointer3 < sCommandBufferEnd) {
        *sCommandPointer3 = 0x12345678;
        sCommandPointer3[1] = 0xF0010;
        sCommandPointer = &sCommandPointer3[2];
    }
    nngx::CommandRequest* commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
    commandRequest->mType = cCommandRequestType_Draw;
    commandRequest->mArgs[0] = (s32)&sBoundCommandList2->mBuffer[sBoundCommandList2->mSplitOffset];
    commandRequest->mArgs[1] = sBoundCommandList2->mUsedBufferSize - sBoundCommandList2->mSplitOffset;
    s32 flags = commandRequest->mArgs[2] & ~2;
    commandRequest->mArgs[2] = flags;
    if (sBoundCommandList2->mFlushesOnDraw) commandRequest->mArgs[2] = flags | 1;
    sBoundCommandList2->mSplitOffset = sBoundCommandList2->mUsedBufferSize;
    nn::gxlow::disableInterrupts();
    sBoundCommandList2->mRequestNum++;
    if (sRunningCommandList == sBoundCommandList2 && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

sead::TaskBase* sead::TaskMgr::createTaskSync(const sead::TaskCreateArg& createArg)
{
    s32 b58[11];
    sead::Heap* heap;
    ((sead::CriticalSection*)this)->lock();
    b58[9] = 0;
    b58[8] = 0;
    createHeap_((sead::HeapArray*)&b58[4], createArg);
    sead::TaskBase* taskBase = doCreateTask_(createArg, (sead::HeapArray*)&b58[4]);
    s32 sRootHeapNum2 = sRootHeapNum;
    for (s32 i = 0; i < sRootHeapNum2; i++) {
        sead::Heap* heaps = taskBase->mHeapArray.mHeaps[i];
        if (heaps) field<s32>(heaps, 0x14) = (s32)taskBase->mName.mStringTop;
    }
    void* createdCallback = createArg.mCreatedCallback;
    if (createdCallback) ((void (*)(s32))createdCallback)((s32)taskBase);
    changeTaskState_(taskBase, cTaskState_Prepare);
    sead::Heap* p = (sead::Heap*)b58[b58[9] + 4];
    if (!p) {
        heap = (sead::Heap*)1;
    } else {
        heap = sHeapMgr->setCurrentHeap(p);
    }
    taskBase->prepare();
    sead::Heap* heap2 = heap;
    if ((u32)(s32)heap != (u32)1) sHeapMgr->setCurrentHeap(heap2);
    s32 sRootHeapNum3 = sRootHeapNum;
    for (s32 j = 0; sRootHeapNum3 > j; j++) {
        sead::TaskHeapPolicy* taskHeapPolicy = (sead::TaskHeapPolicy*)&createArg.mHeapPolicies[0];
        if ((u32)sRootHeapNum3 > (u32)j) taskHeapPolicy = &taskHeapPolicy[j];
        if (taskHeapPolicy->mIsAdjusted) taskBase->adjustHeap(j, taskHeapPolicy->mAdjustMargin);
        sRootHeapNum3 = sRootHeapNum;
    }
    changeTaskState_(taskBase, cTaskState_PrepareDone);
    changeTaskState_(taskBase, cTaskState_Running);
    if (createArg.mCreatedSlot) {
        b58[0] = (s32)data_003D9888;
        b58[2] = (s32)&b58[1];
        b58[3] = 0;
        b58[1] = (s32)&b58[1];
        void* createdSlot = createArg.mCreatedSlot;
        if (field<u8>(createdSlot, 0x38) != 0) {
            s32 v20 = field<s32>(createdSlot, 0x1C);
            if (v20 != 0) {
                field<s32>(createdSlot, 0x1C) = 0;
                ((sead::ListNode*)((u8*)createdSlot + 0x10))->erase();
                field<s32>(v20, 0x8)--;
            }
            field<u8>(createdSlot, 0x38) = 0;
        }
        s32 v22 = field<s32>(createdSlot, 0x1C);
        if (v22 != 0) {
            field<s32>(createdSlot, 0x1C) = 0;
            ((sead::ListNode*)((u8*)createdSlot + 0x10))->erase();
            field<s32>(v22, 0x8)--;
        }
        field<s32>(createdSlot, 0x1C) = (s32)&b58[1];
        ((sead::ListNode*)&b58[1])->insertFront((sead::ListNode*)((u8*)createdSlot + 0x10));
        b58[3]++;
        field<u8>(createdSlot, 0x38) = 1;
        s32 v24 = b58[2];
        for (;;) {
            s32 v25 = field<s32>(v24, 0x4);
            if ((u32)v24 == (u32)(s32)&b58[1]) break;
            s32 v26 = field<s32>(field<s32>(v24, 0x8), 0x20);
            if (v26 != 0) vcall<void>(v26, 0x0, (s32)taskBase);
            v24 = v25;
        }
        s32 v29 = b58[2];
        b58[0] = (s32)data_003D9888;
        while ((u32)v29 != (u32)(s32)&b58[1]) {
            s32 v30 = field<s32>(v29, 0x8);
            v29 = field<s32>(v29, 0x4);
            if (field<u8>(v30, 0x38) != 0) {
                s32 v31 = field<s32>(v30, 0x1C);
                if (v31 != 0) {
                    field<s32>(v30, 0x1C) = 0;
                    ((sead::ListNode*)(v30 + 16))->erase();
                    field<s32>(v31, 0x8)--;
                }
                field<u8>(v30, 0x38) = 0;
            }
        }
    }
    ((sead::CriticalSection*)this)->unlock();
    return taskBase;
}

void sead::TaskCreateArg::initializeForSystemTask(const sead::TaskClassID& classID)
{
    new (this) sead::TaskCreateArg(classID);
    s32 sRootHeapNum2 = sRootHeapNum;
    if (sRootHeapNum2 > 0) {
        s32 i = 0;
        do {
            sead::TaskHeapPolicy* taskHeapPolicy = &mHeapPolicies[i];
            sRootHeapNum2--;
            i++;
            taskHeapPolicy->mIsAdjusted = true;
        } while (sRootHeapNum2 != 0);
    }
    s32 primaryHeapIndex = mPrimaryHeapIndex;
    s32 sRootHeapNum3 = sRootHeapNum;
    if ((u32)primaryHeapIndex < (u32)sRootHeapNum3) {
        if (sRootHeapNum3 > 0) {
            s32 j = 0;
            do {
                s32 v2 = primaryHeapIndex != j ? 1 : 0;
                sead::TaskHeapPolicy* taskHeapPolicy2 = &mHeapPolicies[j];
                sRootHeapNum3--;
                j++;
                taskHeapPolicy2->mIsNotCreated = v2;
            } while (sRootHeapNum3 != 0);
        }
        mPrimaryHeapIndex = primaryHeapIndex;
    }
    mTag = 0;
}

void sead::sleepThread(s64 ticks)
{
    s32 a1 = (s32)(ticks >> 32);
    s32 v = (s32)((join(0, 0x3B9ACA00) / join(0xFFB0FF0, 0xFFB0FF0 >> 0x1F)) >> 32);
    s32 v2 = (s32)(join(0, 0x3B9ACA00) / join(0xFFB0FF0, 0xFFB0FF0 >> 0x1F));
    s32 v3 = (s32)(((s64)((u64)(u32)ticks * (u32)v2)) >> 32);
    s32 v4 = (s32)((s64)((u64)(u32)a1 * (u32)v2));
    s32 v5 = (s32)((s64)((u64)(u32)v * (u32)ticks));
    nn::os::sleep(v4 + v5 + v3, a1 * 0 + ((a1 >> 0x1F) * (s32)v2 + (s32)(((s64)((u64)(u32)a1 * (u32)v2)) >> 32)) + (v * 0 + ((v >> 0x1F) * (s32)ticks + (s32)(((s64)((u64)(u32)v * (u32)ticks)) >> 32))) + ((u32)(v4 + v5) < (u32)v5) + ((s32)((s64)a1 * v) + ((u32)(v3) < (u32)v3)) + ((u32)(v4 + v5 + v3) < (u32)v3));
}

void nngxSwapBuffers(s32 display)
{
    s32 pixelSize;
    s32 lcdFormat;
    for (s32 i = 0; i < 2; i++) {
        s32 v = display;
        s32 v2 = i + 0x400;
        if (v != v2) {
            v = display - 0x400;
            v2 = 2;
        }
        s32 rightAddress = 0;
        if (v == v2) {
            s32* displayState = &sDisplayWidths[i];
            s32 displayBuffer = displayState[74];
            s32 bufferFormat = field<s32>(displayBuffer, 0x8);
            if (bufferFormat == 0x8057) {
                pixelSize = 2;
                lcdFormat = 3;
            } else {
                if (bufferFormat > 0x8057) {
                    if (bufferFormat - 0x8057 == 1) {
                        pixelSize = 4;
                        lcdFormat = 0;
                        goto L2B;
                    }
                    if (bufferFormat - 0x8D57 == 0xB) {
                        pixelSize = 2;
                        lcdFormat = pixelSize;
                        goto L2B;
                    }
                } else {
                    if (bufferFormat - 0x8000 == 0x51) {
                        pixelSize = 3;
                        lcdFormat = 1;
                        goto L2B;
                    }
                    if (bufferFormat - 0x8051 == 5) {
                        pixelSize = 2;
                        lcdFormat = 4;
                        goto L2B;
                    }
                }
                lcdFormat = 0;
                pixelSize = lcdFormat;
            }
        L2B:;
            s32 bufferWidth = field<s32>(displayBuffer, 0xC);
            s32 formatBits = (field<s32>(displayBuffer, 0x14) != 0x10000 ? 0x300 : 0x100) | lcdFormat;
            s32 stride = bufferWidth * pixelSize;
            s32 leftAddress = pixelSize * (bufferWidth * (field<s32>(displayBuffer, 0x10) - displayState[2] - displayState[80]) + displayState[77]) + field<s32>(displayBuffer, 0x4);
            s32 lcdSetting = (i == 0 ? 64 : 0) | formatBits;
            if (i == 0) {
                s32 sDisplayMode2 = sDisplayMode;
                if (sDisplayMode2 != 0x700) {
                    if (sDisplayMode2 - 0x700 == 1) {
                        lcdSetting = formatBits;
                    } else if (sDisplayMode2 - 0x701 == 1) {
                        nngx::DisplayBuffer* sUpperRightDisplayBuffer2 = sUpperRightDisplayBuffer;
                        lcdSetting = formatBits | 32;
                        rightAddress = pixelSize * (sUpperRightDisplayBuffer2->mWidth * (sUpperRightDisplayBuffer2->mHeight - sDisplayHeights[0] - data_0041D0E8) + data_0041D0DC) + sUpperRightDisplayBuffer2->mAddress;
                    }
                }
            }
            s32 activeIndex = displayState[83];
            nn::gxlow::setFrameBufferInfo(i, activeIndex, leftAddress, rightAddress, stride, lcdSetting, activeIndex);
            s32 oldIndex = displayState[83];
            displayState[83] = 1 >= (u32)oldIndex ? 1 - oldIndex : 0;
        }
    }
}

s32 nngxCheckVSync(s32 display)
{
    s32 v = 0;
    s32 sUpperVBlankCount2 = sUpperVBlankCount;
    if (display != 0x400) {
        s32 sLowerVBlankCount2 = sLowerVBlankCount;
        if (display - 0x400 != 1) {
            if (display - 0x401 != 1) return v;
            if (sUpperVBlankCount2 == sLowerVBlankCount2) goto LF;
            if ((sUpperVBlankCount2 == 0x7FFFFFFE && sLowerVBlankCount2 == 0) || (sLowerVBlankCount2 == 0x7FFFFFFE && sUpperVBlankCount2 == 0)) return 0x7FFFFFFE;
            if (sUpperVBlankCount2 < sLowerVBlankCount2) goto LF;
        }
        return sLowerVBlankCount2;
    }
LF:;
    v = sUpperVBlankCount2;
    return v;
}

void nn::gr::transferRenderBuffer(s32 displayBuffer, const nn::gr::RenderBuffer& renderBuffer, s32 x, s32 y, s32 antialias, bool isFlipped)
{
    s32 dstHeight[5];
    nngxBindDisplaybuffer(displayBuffer);
    nngxGetDisplaybufferParameteri(0x600, &dstHeight[1]);
    nngxGetDisplaybufferParameteri(0x601, &dstHeight[3]);
    nngxGetDisplaybufferParameteri(0x602, &dstHeight[2]);
    nngxGetDisplaybufferParameteri(0x603, (s32*)dstHeight);
    u8 colorFormat = renderBuffer.mColorFormat;
    s32 srcAddress = (renderBuffer.mColorWidth * (renderBuffer.mColorHeight - dstHeight[0] - y) + x) * (colorFormat != 0 && (colorFormat == 2 || colorFormat == 3 || colorFormat == 4) ? 2 : 4) + renderBuffer.mColorAddress;
    nngx::splitDrawCmdlistIfUsed();
    u8 colorFormat2 = renderBuffer.mColorFormat;
    nngxAddB2LTransferCommand(srcAddress, renderBuffer.mColorWidth, renderBuffer.mColorHeight, colorFormat2 == 0 ? 0x8058 : (colorFormat2 == 2 ? 0x8057 : (colorFormat2 == 3 ? 0x8D62 : (colorFormat2 == 4 ? 0x8056 : 0))), dstHeight[1], dstHeight[2], dstHeight[0], dstHeight[3], antialias, isFlipped, !renderBuffer.mIsBlock32 ? 8 : 32);
}

void al::applyCommandListPatches(s32 commandList)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    if (!systemKit->mCommandListPatcher) return;
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    systemKit2->mCommandListPatcher->apply(commandList);
}

void nn::gxlow::CTR::setFrameBufferInfo(s32 display, s32 activeIndex, u32 leftAddress, u32 rightAddress, u32 stride, u32 format, u32 select)
{
    s32 v5;
    nn::gxlow::isVramShared();
    s32* infoSets = &nn::gxlow::InterruptReceiver::getInstance()->mFrameBufferInfos[0];
    if ((u32)display < 2) {
        s32 infoSet = infoSets[display];
        s32 freeSet = (u8)(1 - field<u8>(infoSet, 0x0));
        s32 info = infoSet + (freeSet * 7 << 2) + 4;
        field<s32>(info, 0x0) = activeIndex;
        field<s32>(info, 0x4) = leftAddress;
        field<s32>(info, 0x8) = rightAddress;
        field<s32>(info, 0xC) = stride;
        field<s32>(info, 0x10) = format;
        field<s32>(info, 0x14) = select;
        field<s32>(info, 0x18) = 0;
        set_cp15<7, 10, 0, 4>(0);
        do {
            s32 v4 = ldrex(infoSets[display]);
            v5 = strex((v4 & ~0xFF | freeSet) & ~0xFF00 | 0x100 & 0xFF00, infoSets[display]);
        } while (v5 != 0);
    }
}

void flushDataCache(void* address, s32 size)
{
    nn::gxlow::CTR::flushDataCache(address, size);
}

void nngxStartLcdDisplay()
{
    if (!sIsGxlowInitialized) return;
    nn::gxlow::ipcSetLcdForceBlack(&sGspSession, false);
}

void sead::MethodTreeMgrCtrStereo::calc()
{
    mRootCalcNode.call();
}

void sead::MethodTreeMgrCtrStereo::drawBottom()
{
    mBottomRootDrawNode.call();
}

void sead::MethodTreeMgrCtrStereo::drawTopLeft()
{
    mTopRootDrawNode.call();
}

void sead::TaskMgr::calcCreation_()
{
    sead::HeapArray heapArray;
    s32 context;
    if (!((sead::CriticalSection*)this)->tryLock()) return;
    sead::TaskCreateContextMgr* createContextMgr = mCreateContextMgr;
    s32 contextNum = createContextMgr->mContextList.mCount;
    if (contextNum != 0) {
        if (contextNum > 0) {
            sead::ListNode* next = createContextMgr->mContextList.mStartEnd.mNext;
            if (next) {
                context = (s32)((u8*)next + -0x84);
                goto L11;
            }
        }
        context = 0;
    L11:;
        if (context != 0) {
            sead::TaskBase* taskBase = (sead::TaskBase*)field<s32>(context, 0x0);
            if (!taskBase) {
                heapArray.mPrimaryHeapIndex = 0;
                field<s32>(&heapArray, 0x10) = 0;
                createHeap_(&heapArray, *(sead::TaskCreateArg*)(context + 4));
                sead::TaskBase* taskBase2 = doCreateTask_(*(sead::TaskCreateArg*)(context + 4), &heapArray);
                s32 sRootHeapNum2 = sRootHeapNum;
                for (s32 i = 0; i < sRootHeapNum2; i++) {
                    sead::Heap* heaps = taskBase2->mHeapArray.mHeaps[i];
                    if (heaps) field<s32>(heaps, 0x14) = (s32)taskBase2->mName.mStringTop;
                }
                field<s32>(context, 0x0) = (s32)taskBase2;
                changeTaskState_(taskBase2, cTaskState_Prepare);
            } else if (taskBase->mState == cTaskState_PrepareDone) {
                changeTaskState_(taskBase, cTaskState_Running);
                s32 resultPointer = field<s32>(context, 0x60);
                s32 createdSignal = context + 0x74;
                if (resultPointer != 0) field<s32>(resultPointer, 0x0) = (s32)taskBase;
                s32 slotNode = field<s32>(context, 0x7C);
                for (;;) {
                    s32 nextNode = field<s32>(slotNode, 0x4);
                    if (slotNode == createdSignal + 4) break;
                    s32 slotDelegate = field<s32>(field<s32>(slotNode, 0x8), 0x20);
                    if (slotDelegate != 0) vcall<void>(slotDelegate, 0x0, (s32)taskBase);
                    slotNode = nextNode;
                }
                sead::TaskCreateContextMgr* createContextMgr2 = mCreateContextMgr;
                ((sead::ListNode*)(context + 0x84))->erase();
                s32 v19 = context + 0x74;
                createContextMgr2->mContextList.mCount--;
                field<s32>(context, 0x74) = (s32)data_003D9888;
                s32 slotNode2 = field<s32>(context, 0x7C);
                while (slotNode2 != v19 + 4) {
                    s32 slot = field<s32>(slotNode2, 0x8);
                    slotNode2 = field<s32>(slotNode2, 0x4);
                    if (field<u8>(slot, 0x38) != 0) {
                        s32 slotList = field<s32>(slot, 0x1C);
                        if (slotList != 0) {
                            field<s32>(slot, 0x1C) = 0;
                            ((sead::ListNode*)(slot + 16))->erase();
                            field<s32>(slotList, 0x8)--;
                        }
                        field<u8>(slot, 0x38) = 0;
                    }
                }
                field<s32>(context, 0x0) = (s32)createContextMgr2->mFreeContexts;
                createContextMgr2->mFreeContexts = (void*)context;
            }
        }
    }
    ((sead::CriticalSection*)this)->unlock();
}

void sead::TaskMgr::afterCalc()
{
    calcDestruction_();
}

sead::FrameBufferCtr* sead::GameFrameworkCtrStereo::getMethodFrameBuffer(MethodType methodType)
{
    sead::MethodTreeMgr* methodTreeMgr;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr;
    sead::MethodTreeMgr* methodTreeMgr2;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr2;
    switch (methodType - 2) {
    case 0:
        methodTreeMgr = mMethodTreeMgr;
        methodTreeMgrCtr = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr);
        if (methodTreeMgrCtr->mIsSysDrawOnBottom) return mLowerFrameBuffer;
        break;
    case 1: case 2:
        methodTreeMgr2 = mMethodTreeMgr;
        methodTreeMgrCtr2 = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr2);
        if (methodTreeMgrCtr2->mIsAppDrawOnBottom) return mLowerFrameBuffer;
        break;
    case 3: case 4: case 5: case 9: case 10: case 11: case 12: case 13: case 14:
        break;
    case 6: case 7: case 8:
        return mLowerFrameBuffer;
    default:
        return NULL;
    }
    return mUpperFrameBuffer;
}

sead::TaskBase* sead::TaskClassID::create(const sead::TaskConstructArg& arg)
{
    s32 v2;
    s32 v3;
    u8 type = mType;
    s32 v = 0;
    if (type == 1) {
        v2 = data_003EF18C;
        if (v2 == 0) return (sead::TaskBase*)v;
    } else {
        if (type == 2) {
            v3 = ((s32 (*)(s32, s32))mFactory)((s32)&arg, (s32)&arg);
            goto L18;
        }
        if (type != 3) return (sead::TaskBase*)v;
        v2 = data_003EF190;
        if (v2 == 0) return (sead::TaskBase*)v;
    }
    v3 = ((s32 (*)(s32, s32, s32))v2)((s32)mFactory, (s32)&arg, v);
L18:;
    v = v3;
    return (sead::TaskBase*)v;
}

void nngxAddB2LTransferCommand(u32 srcAddress, s32 srcWidth, s32 srcHeight, s32 srcFormat, u32 dstAddress, s32 dstWidth, s32 dstHeight, s32 dstFormat, s32 antialias, bool isFlipped, s32 blockSize)
{
    s32 flipFlags;
    s32 flippedAddress;
    s32 antialiasBits;
    s32 xScale;
    s32 yScale;
    s32 srcFormatBits;
    s32 pixelSize;
    s32 dstFormatBits;
    s32 v = dstFormat;
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    if (antialias == 0x500) {
        antialiasBits = 0;
        xScale = 1;
    } else {
        if (antialias - 0x500 != 1) {
            if (antialias - 0x501 != 1) return;
            antialiasBits = 2;
            xScale = antialiasBits;
            yScale = antialiasBits;
            goto L13;
        }
        antialiasBits = 1;
        xScale = 2;
    }
    yScale = 1;
L13:;
    if (srcFormat == 0x8057) {
        srcFormatBits = 3;
    } else if (srcFormat > 0x8057) {
        if (srcFormat - 0x8057 == 1) {
            srcFormatBits = 0;
        } else {
            if (srcFormat - 0x8D57 != 0xB) return;
            srcFormatBits = 2;
        }
    } else if (srcFormat - 0x8000 == 0x51) {
        srcFormatBits = 1;
    } else {
        if (srcFormat - 0x8051 != 5) return;
        srcFormatBits = 4;
    }
    s32 v6 = v;
    s32 v7 = v - 0x8057;
    if (v6 == 0x8057) {
        pixelSize = 2;
        dstFormatBits = 3;
    } else if (v6 > 0x8057) {
        if (v7 == 1) {
            pixelSize = 4;
            dstFormatBits = 0;
        } else {
            v = v7 - 0xD0B;
            if (v != 0) return;
            pixelSize = 2;
            dstFormatBits = pixelSize;
        }
    } else {
        v -= 0x8051;
        if (v == 0) {
            pixelSize = 3;
            dstFormatBits = 1;
        } else {
            if (v != 5) return;
            pixelSize = 2;
            dstFormatBits = 4;
        }
    }
    if (srcWidth != 0 && srcHeight != 0 && dstWidth != 0 && dstHeight != 0) {
        nngx::CommandRequest* commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
        commandRequest->mType = cCommandRequestType_DisplayTransfer;
        commandRequest->mArgs[0] = srcAddress;
        commandRequest->mArgs[1] = dstAddress;
        s32 formatFlags = (srcFormatBits & 7 | commandRequest->mArgs[4] & ~7) & ~0x38 | 0x38 & dstFormatBits << 3;
        commandRequest->mArgs[4] = formatFlags;
        field<u16>(commandRequest, 0xC) = srcWidth;
        field<u16>(commandRequest, 0xE) = srcHeight;
        field<u16>(commandRequest, 0x10) = dstWidth * xScale;
        field<u16>(commandRequest, 0x12) = dstHeight * yScale;
        if (!isFlipped) {
            flipFlags = formatFlags & ~64;
        } else {
            s32 args = commandRequest->mArgs[2];
            s32 args2 = commandRequest->mArgs[3];
            if ((u16)args2 < (u16)args || (u32)args2 >> 16 < (u32)args >> 16) {
                if (xScale != 2) {
                    flippedAddress = dstAddress - ((u16)args - (u16)args2) * ((s32)((u32)args2 >> 16) - 1) * pixelSize;
                } else {
                    s32 widthDifference = (u16)args - (u16)args2;
                    s32 blockWidth = pixelSize != 3 ? 8 : 16;
                    if ((widthDifference & blockWidth) != 0) widthDifference -= blockWidth;
                    s32 skippedSize = widthDifference * (dstHeight - 1) * pixelSize;
                    flippedAddress = dstAddress - ((s32)(skippedSize + ((u32)skippedSize >> 0x1F)) >> 1);
                }
                commandRequest->mArgs[1] = flippedAddress;
            }
            flipFlags = formatFlags | 64;
        }
        s32 transferFlags = flipFlags & ~0x180 | 0x180 & antialiasBits << 7;
        commandRequest->mArgs[4] = transferFlags;
        commandRequest->mArgs[4] = (blockSize != 32 ? transferFlags & ~0x200 : transferFlags | 0x200) & ~0xC00;
        nn::gxlow::disableInterrupts();
        sBoundCommandList2->mRequestNum++;
        if (sRunningCommandList == sBoundCommandList2 && sIsCommandListRunning && !sIsCommandListBusy) {
            sIsCommandListBusy = true;
            nngx::runNextRequest();
        }
        nn::gxlow::enableInterrupts();
    }
}

void nn::gxlow::setFrameBufferInfo(s32 display, s32 activeIndex, u32 leftAddress, u32 rightAddress, u32 stride, u32 format, u32 select)
{
    nn::gxlow::CTR::setFrameBufferInfo(display, activeIndex, leftAddress, rightAddress, stride, format, select);
}
