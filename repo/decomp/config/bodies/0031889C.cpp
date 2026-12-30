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
