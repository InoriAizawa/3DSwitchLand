void DemoPoleGoal::init(const al::ActorInitInfo& info)
{
    const char* modelName;
    const char* suffixName;
    modelName = NULL;
    if (al::tryGetStringArg(&modelName, info, "ModelName")) {
        if (al::isEqualString(modelName, "PoleGoal")) {
            mIsSuper = false;
        } else {
            if (!al::isEqualString(modelName, "PoleGoalSuper") && !al::isEqualString(modelName, "PoleGoalLast")) goto L30;
            mIsSuper = true;
        }
        sead::FormatFixedSafeString<64> archivePath("ObjectData/%s.szs", modelName);
        if ((al::isExistFile(archivePath.cstr()) ^ 1) == 0) {
            suffixName = NULL;
            al::tryGetStringArg(&suffixName, info, "SuffixName");
            al::initActorWithArchiveName(this, info, modelName, suffixName);
            al::updatePoseMtx(this, &this->DemoSceneObj::mBaseMtx);
            al::invalidateClipping(this);
            al::initNerve(this, &sDemoPoleGoalNrvWait, 0);
            makeActorDead();
            return;
        }
    }
L30:;
    al::initActorPoseTRSV(this);
    makeActorDead();
}
