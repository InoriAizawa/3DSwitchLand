#include "System/RootTask.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/AudioSystemArg.hpp"
#include "Library/Sead/AudioTask.hpp"
#include "Library/Sead/AudioTaskInstance.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TaskCreators.hpp"
#include "Library/Sead/TaskCtrStereoTypes.hpp"
#include "Library/Sead/TaskParameter.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Raw.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

extern const char* sSoundArchivePath;

RootTask::RootTask(const sead::TaskConstructArg& arg)
    : sead::TaskCtrStereo(arg, "RootTask"), mSoundArchivePath(sSoundArchivePath)
{
    mSoundSystem = NULL;
    mGameSystem = NULL;
    mAudioMgrTask = NULL;
}

void RootTask::calc()
{
    s32 previousHeap;
    if (!mGameSystem) {
        sead::Heap* heap = al::getStationedHeap();
        if (!heap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        GameSystem* newGameSystem = new GameSystem();
        mGameSystem = newGameSystem;
        vcall<void>(newGameSystem, 0xC);
        sead::Heap* heap2 = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
    GameSystem* gameSystem2 = mGameSystem;
    gameSystem2->update();
    SoundSystem* soundSystem = mSoundSystem;
    soundSystem->update();
}

void RootTask::drawBottom()
{
    GameSystem* gameSystem = mGameSystem;
    if (!gameSystem) return;
    gameSystem->drawBottom();
}

void RootTask::drawTopLeft()
{
    GameSystem* gameSystem = mGameSystem;
    if (!gameSystem) return;
    gameSystem->drawMain();
}

void RootTask::drawTopRight()
{
    GameSystem* gameSystem = mGameSystem;
    if (!gameSystem) return;
    gameSystem->drawSub();
}

void RootTask::prepare()
{
    s32 createArg[3];
    createArg[0] = 0;
    createArg[2] = 0;
    mTaskMgr->mParentFramework->createSystemTasks(this, (sead::CreateSystemTaskArg*)createArg);
    SoundSystem* soundSystem = new SoundSystem();
    mSoundSystem = soundSystem;
    vcall<void>(soundSystem, 0x0, (s32)&mSoundArchivePath);
    al::SeadAudioPlayer* audioPlayer = mSoundSystem->mAudioPlayer;
    sead::TaskClassID taskClassID;
    taskClassID.mType = 2;
    taskClassID.mFactory = (void*)&sead::createAudioMgrTask;
    s32 systemArg[28];
    sead::TaskCreateArg* arg = (sead::TaskCreateArg*)systemArg;
    arg->initializeForSystemTask(taskClassID);
    arg->mHeapPolicies[arg->mPrimaryHeapIndex].mSize = 0x7C8999;
    arg->mParent = this;
    arg->mParameter = audioPlayer->mAudioSystemArg;
    sead::TaskMgr* taskMgr = mTaskMgr;
    s32 taskArg[28];
    memcpy(((sead::TaskCreateArg*)taskArg), arg, 0x70);
    ((sead::TaskCreateArg*)taskArg)->mCreatedCallback = (void*)&sead::setAudioTaskInstance;
    sead::TaskBase* taskBase = taskMgr->createTaskSync((*(sead::TaskCreateArg*)taskArg));
    sead::RuntimeTypeInfo::Interface* audioTaskInfo = (sead::RuntimeTypeInfo::Interface*)sead::AudioTask::getRuntimeTypeInfoStatic();
    if (taskBase) taskBase->getRuntimeTypeInfo()->isDerived(audioTaskInfo);
    mAudioMgrTask = sAudioTask;
}

RootTask::~RootTask()
{

}
