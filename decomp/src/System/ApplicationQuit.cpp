#include "System/ApplicationQuit.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCount.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCountEnd.hpp"
#include "Library/Nerve/CounterTimeLimitNrvStop.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvPause.hpp"
#include "Library/Nn/AppletErrEula.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/System/Language.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/SoundSystemStop.hpp"
#include "System/CloseApplication.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern const char* sFileLoadThreadNames[1];
extern const char* sQuitThreadNames[7];

sead::Vector3f& Koopa::getSwitchTrans()
{
    return al::getTrans(mParts->mSwitch);
}

void rp::restartTimeLimit()
{
    bool isExist = al::isExistSceneObj(cSceneObjId_CounterTimeLimit);
    if (!isExist) return;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterTimeLimit);
    al::LiveActor* counter = iSceneObj ? (al::LiveActor*)((u8*)iSceneObj + -0x30) : (al::LiveActor*)iSceneObj;
    bool isStopped = al::isNerve(counter, &sCounterTimeLimitNrvStop);
    if (isStopped) {
        if ((u32)(s32)counter->mAudioKeeper == (u32)0x14) {
            al::setNerve(counter, &sCounterTimeLimitNrvCount);
        } else {
            al::setNerve(counter, &sCounterTimeLimitNrvCountEnd);
        }
    }
    al::ISceneObj* counterObj = al::getSceneObj(cSceneObjId_CounterTimeLimit);
    if (counterObj) counterObj = (al::ISceneObj*)((u8*)counterObj + -0x30);
    al::showLayout((al::LayoutActor*)counterObj);
}

// Ends the threads of the two lists by their names, the one that loads files last, then the systems for Miis and sound.
void rp::quitThreadsAndCloseApplication()
{
    s32 threads[40];
    s32 loadThreads[11];
    s32 isAllQuit;
    s32 isLoadAllQuit;
    s32 isQuitTarget;
    s32 isLoadThread;
    sGraphics->unlockDrawContext();
    __aeabi_memclr(threads, 128);
    loadThreads[0] = 0;
    loadThreads[1] = 0;
    loadThreads[2] = 0;
    s32 threadNum = 0;
    s32 loadThreadNum = 0;
    loadThreads[3] = 0;
    loadThreads[4] = 0;
    loadThreads[5] = 0;
    loadThreads[6] = 0;
    loadThreads[7] = 0;
    sead::ThreadMgr* threadMgr = sThreadMgr;
    sead::ListNode* node = threadMgr->mList.mStartEnd.mNext;
    while ((s32)node != (s32)&threadMgr->mList) {
        threadNum = 0;
        s32 nameIndex = threadNum;
        do {
            bool isSameName = al::isEqualString(*(sead::SafeString*)(field<s32>(node, 0x8) + 16), sead::SafeString(sQuitThreadNames[nameIndex]));
            if (isSameName) {
                s32 threadState = field<s32>(field<s32>(node, 0x8), 0x74);
                if (threadState != 3 && threadState != 4) {
                    isQuitTarget = 1;
                    goto L2E;
                }
            }
            isQuitTarget = 0;
        L2E:;
            if (isQuitTarget != 0) {
                field<s32>(threads, threadNum * 4) = field<s32>(node, 0x8);
                threadNum++;
                break;
            }
            nameIndex++;
        } while (nameIndex < 7);
        loadThreadNum = 0;
        bool isLoadThreadName = al::isEqualString(*(sead::SafeString*)(field<s32>(node, 0x8) + 16), sead::SafeString(sFileLoadThreadNames[0]));
        if (isLoadThreadName) {
            s32 loadThreadState = field<s32>(field<s32>(node, 0x8), 0x74);
            if (loadThreadState != 3 && loadThreadState != 4) {
                isLoadThread = 1;
                goto L4A;
            }
        }
        isLoadThread = 0;
    L4A:;
        if (isLoadThread != 0) {
            loadThreadNum = 1;
            loadThreads[0] = field<s32>(node, 0x8);
        }
        node = node->mNext;
    }
    for (s32 j = 0; threadNum > j; j++) {
        s32 thread = field<s32>(threads, j * 4);
        vcall<void>(thread, 0x18, 0);
    }
    s32 sTickFrequencyLow2 = sTickFrequencyLow;
    s32 sleepTick = (s32)((s64)((u64)(u32)1 * (u32)sTickFrequencyLow2));
    s32 v19 = sTickFrequencyHigh * 1 + (sTickFrequencyLow2 * 0 + (s32)(((s64)((u64)(u32)1 * (u32)sTickFrequencyLow2)) >> 32));
    do {
        isAllQuit = 1;
        s32 k = 0;
        if (threadNum > 0) {
            do {
                s32 quitThread = field<s32>(threads, k * 4);
                k++;
                s32 quitState = field<s32>(quitThread, 0x74);
                isAllQuit = isAllQuit & (quitState == 3 || quitState == 4 ? 1 : 0);
            } while (k < threadNum);
        }
        sead::sleepThread(sleepTick);
    } while (isAllQuit == 0);
    for (s32 m = 0; threadNum > m; m++) {
        s32 doneThread = field<s32>(threads, m * 4);
        vcall<void>(doneThread, 0x1C);
    }
    for (s32 n = 0; loadThreadNum > n; n++) {
        s32 loadThread = loadThreads[n];
        vcall<void>(loadThread, 0x18, 0);
    }
    do {
        isLoadAllQuit = 1;
        s32 loadIndex = 0;
        if (loadThreadNum > 0) {
            do {
                s32 waitThread = loadThreads[loadIndex];
                loadIndex++;
                s32 waitState = field<s32>(waitThread, 0x74);
                isLoadAllQuit = isLoadAllQuit & (waitState == 3 || waitState == 4 ? 1 : 0);
            } while (loadIndex < loadThreadNum);
        }
        sead::sleepThread(sleepTick);
    } while (isLoadAllQuit == 0);
    for (s32 loadDoneIndex = 0; loadThreadNum > loadDoneIndex; loadDoneIndex++) {
        s32 doneLoadThread = loadThreads[loadDoneIndex];
        vcall<void>(doneLoadThread, 0x1C);
    }
    alProjectInterface::getSystemKit()->destroyMiiSystem();
    rp::finalizeSoundSystem();
    al::getApplication();
    rp::closeApplication();
}

bool rp::showErrEula(const char* messageLabel)
{
    s32 bfa0[996];
    s32 language;
    const char16* message = rp::getSystemMessageText("GuideLine", messageLabel);
    nn::applet::preloadErrEula();
    nn::applet::waitForPreloadedErrEula();
    nn::applet::initErrEulaParam((ErrEulaParam*)bfa0);
    field<u8>(bfa0, 0xEE4) = 0;
    field<u16>(bfa0, 0x8) = 1;
    field<u8>(bfa0, 0xEE5) = 0;
    field<s32>(bfa0, 0x0) = 1;
    field<s32>(bfa0, 0x4) = 0;
    field<u16>(bfa0, 0xA) = 0;
    field<u8>(bfa0, 0xEE6) = 0;
    s32 systemLanguage = al::getLanguage();
    if (systemLanguage == 0xA) {
        language = 0xB;
    } else {
        if (systemLanguage >= 0xA) {
            if (systemLanguage == 0x25) goto L45;
            if (systemLanguage > 0x25) {
                if (systemLanguage == 0x36) {
                    language = 7;
                    goto L37;
                }
                if (systemLanguage == 0x47) {
                    language = 8;
                    goto L37;
                }
            } else {
                if (systemLanguage == 16) {
                    language = 1;
                    goto L37;
                }
                if (systemLanguage == 0x21) goto L43;
                if (systemLanguage == 0x22) goto L47;
            }
        } else {
            switch (systemLanguage) {
            case 1:
                goto L43;
            case 2:
                goto L47;
            case 3:
                language = 4;
                goto L37;
            case 4:
                language = 5;
                goto L37;
            case 5:
                goto L45;
            case 8:
                language = 9;
                goto L37;
            case 9:
                language = 0xA;
                goto L37;
            case 0: case 6: case 7: default:
                break;
            }
        }
        language = 0;
        goto L37;
    L43:;
        language = 2;
        goto L37;
    L47:;
        language = 3;
        goto L37;
    L45:;
        language = 6;
    }
L37:;
    field<u16>(bfa0, 0xA) = language;
    s32 messageLength = al::getStringLength(message);
    if (messageLength - 1 > 0) {
        const char16* src = &message[-1];
        s32 dst = (s32)bfa0 + 0xA;
        if ((messageLength & 1) == 0) {
            char16 p22 = src[1];
            src = &src[1];
            dst += 2;
            field<u16>(bfa0, 0xC) = p22;
        }
        char16 p23 = src[1];
        s32 pairNum = messageLength - 1 >> 1;
        if (pairNum != 0) {
            do {
                char16 p24 = src[2];
                src = &src[2];
                field<u16>(dst, 0x2) = p23;
                p23 = src[1];
                pairNum--;
                field<u16>(dst, 0x4) = p24;
                dst += 4;
            } while (pairNum != 0);
        }
    }
    if (messageLength - 1 >= 0) field<u16>(bfa0, messageLength * 2 + 0xA) = message[messageLength - 1];
    nn::applet::startErrEula((u8*)((s32)bfa0 + 0xF80), (ErrEulaParam*)bfa0);
    return field<s32>(bfa0, 0xF70) == 0xC ? 1 : 0;
}

void CourseSelectPlayer::setTargetCourse(s32 courseIndex, bool isRunOn)
{
    s32 courseIndex2 = mCourseIndex;
    mIsRunOn = isRunOn;
    mPrevCourseIndex = courseIndex2;
    s32 courseInterval = mCourseInterval;
    mStartTrans.y = 0.0f;
    mStartTrans.z = 0.0f;
    mStartTrans.x = (f32)(courseIndex2 * courseInterval);
    mCourseIndex = courseIndex;
    mTargetTrans.y = 0.0f;
    mTargetTrans.z = 0.0f;
    mTargetTrans.x = (f32)(courseInterval * courseIndex);
}
