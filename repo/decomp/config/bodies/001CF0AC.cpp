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
