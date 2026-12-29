void Dokan::exeReady()
{
    sead::Vector3f front;
    sead::Vector3f up;
    sead::Vector3f back;
    sead::Quatf puppetQuat;
    sead::Vector3f puppetTrans;
    bool isFirst = al::isFirstStep(this);
    if (isFirst) {
        rp::stopTimeLimitCounter();
        rp::breakPlayerBoomerang();
        DokanGuide* dokanGuide = mDokanGuide;
        if (dokanGuide) dokanGuide->tryEnd();
        rp::setPuppetVelocity(mPuppet, sead::Vector3f::zero);
        rp::hidePuppetSilhouette(mPuppet);
        sead::Vector3f* trans = &rp::getPuppetTrans(mPuppet);
        mStartTrans.x = trans->x;
        mStartTrans.y = trans->y;
        mStartTrans.z = trans->z;
        rp::startPuppetAction(mPuppet, sead::SafeString(mIsSide ? "Wait" : "DokanReady"));
        rp::calcPuppetQuat(&mStartQuat, mPuppet);
        if (!mIsSide) {
            al::calcTransLocalOffsetY(&mEndTrans, this, 150.0f);
        } else {
            al::calcTransOffsetFront(&mEndTrans, this, 160.0f);
        }
        if (!mIsSide) {
            f32 x45 = sead::Vector3f::ey.x;
            f32 s_001EBDCC = flt((s32)data_004305D8);
            up.z = data_004305DC;
            up.x = x45;
            up.y = s_001EBDCC;
            al::calcUpDirByQuat(&up, this);
            al::calcQuatFaceToCamera(&mEndQuat, up);
        } else {
            front = sead::Vector3f::ez;
            al::calcFrontDirByQuat(&front, this);
            f32 x58 = -front.y;
            f32 x59 = -front.z;
            back.x = -front.x;
            back.y = x58;
            back.z = x59;
            al::makeQuatFrontUp(&mEndQuat, back, sead::Vector3f::ey);
        }
        DokanSwitchBType switchBType = mSwitchBType;
        if (switchBType == cDokanSwitchBType_On || switchBType == cDokanSwitchBType_OnUntilOut) {
            al::tryOnStageSwitchB(&((al::IUseStageSwitch&)*this));
        } else if (switchBType == cDokanSwitchBType_Off || switchBType == cDokanSwitchBType_OffUntilOut) {
            al::tryOffStageSwitchB(&((al::IUseStageSwitch&)*this));
        }
    }
    al::lerpVec(&puppetTrans, mStartTrans, mEndTrans, al::calcNerveRate(this, 5));
    rp::setPuppetTrans(mPuppet, puppetTrans);
    al::slerpQuat(&puppetQuat, mStartQuat, mEndQuat, al::calcNerveRate(this, 5));
    rp::setPuppetQuat(mPuppet, puppetQuat);
    bool isOver = al::isGreaterStep(this, 5);
    if (isOver) al::setNerve(this, &sDokanNrvIn);
}