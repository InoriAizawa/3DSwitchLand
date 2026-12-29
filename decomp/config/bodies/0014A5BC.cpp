void DemoActor::init(const al::ActorInitInfo& info)
{
    const char* modelName;
    const char* suffixName;
    s32 colorFrame;
    s32 patternFrame;
    modelName = NULL;
    if (al::tryGetStringArg(&modelName, info, "ModelName")) {
        sead::FormatFixedSafeString<64> archivePath("ObjectData/%s.szs", modelName);
        if ((al::isExistFile(archivePath.cstr()) ^ 1) == 0) {
            suffixName = NULL;
            al::tryGetStringArg(&suffixName, info, "SuffixName");
            al::initActorWithArchiveName(this, info, modelName, suffixName);
            al::updatePoseMtx(this, &this->DemoSceneObj::mBaseMtx);
            al::invalidateClipping(this);
            al::initNerve(this, &sDemoActorNrvWait, 0);
            colorFrame = -1;
            if (al::tryGetArg0(&colorFrame, info) && al::tryStartMclAnimIfExist(this, "Color")) al::setMclAnimFrameAndStop(this, (f32)colorFrame);
            patternFrame = -1;
            if (!al::tryGetArg1(&patternFrame, info) || !al::tryStartMtpAnimIfExist(this, "Pattern")) goto L5C;
            al::setMtpAnimFrameAndStop(this, (f32)patternFrame);
            goto L5C;
        }
    }
    al::initActorPoseTRSV(this);
L5C:;
    makeActorDead();
}
