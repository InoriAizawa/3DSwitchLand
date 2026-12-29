void Telescope::endLook()
{
    sead::Vector3f upDir;
    sead::Vector3f frontDir;
    sead::Vector3f standPosWork;
    sead::Vector3f frontOffset;
    sead::Vector3f standPos;
    sead::Quatf standQuat;
    sead::Vector3f frontOffsetWork;
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, this);
    sead::Vector3f* actorTrans = &al::getTrans(this);
    frontOffsetWork.setMul(frontDir, 250.0f);
    frontOffset = frontOffsetWork;
    standPosWork.setSub(*actorTrans, frontOffset);
    standPos = standPosWork;
    rp::setPuppetTrans(mPuppet, standPos);
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 upY = -gravity->y;
    f32 upZ = -gravity->z;
    upDir.x = -gravity->x;
    upDir.y = upY;
    upDir.z = upZ;
    al::makeQuatUpFront(&standQuat, upDir, frontDir);
    rp::setPuppetQuat(mPuppet, standQuat);
    rp::startPuppetAction(mPuppet, sead::SafeString("Wait"));
    rp::showPuppetModel(mPuppet);
    rp::setPuppetInputInvalidFrame(mPuppet, 1);
    rp::endBindAndPuppetNull(&mPuppet);
    al::endCamera(mCameraTicket);
    al::requestCameraReset();
    al::showModel(this);
    al::validateClipping(this);
    if (mTargetNum > 0) {
        s32 i = 0;
        do {
            al::LiveActor* target = mTargets[i];
            target->makeActorDead();
            i++;
        } while (mTargetNum > i);
    }
    rp::restartTimeLimit();
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) al::offStageSwitchA(&((al::IUseStageSwitch&)*this));
    al::SimpleLayoutAppearWait* scopeLayout = mScopeLayout;
    scopeLayout->kill();
    al::SimpleLayoutAppearWait* guideLayout = mGuideLayout;
    guideLayout->kill();
    rp::endHideCounterCoin();
    rp::validateSceneInput();
    rp::enableGuideView3D();
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyTelescopeGoOut");
    rp::changeBgmVolume(0, 0x14);
    al::setSoundListenerPoser(mPrevSoundListenerPoser);
    mPrevSoundListenerPoser = NULL;
    al::setNerve(this, &sTelescopeNrvWait);
}
