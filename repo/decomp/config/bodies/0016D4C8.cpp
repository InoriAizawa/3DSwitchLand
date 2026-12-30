void KinopioTelescopeNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    KinopioTelescope* host = (KinopioTelescope*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) {
        al::tryStartAction(host, "Jump");
        s32 voiceType = al::getRailPointArg6(host, host->mRailPointNo);
        if (voiceType != -1 && voiceType != 0) {
            if (voiceType == 1) {
                al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioFallFar");
            } else if (voiceType == 2) {
                al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioFallWahooFar");
            }
        }
        KinopioPropeller* propeller = host->mPropeller;
        if (propeller) propeller->rotateFast();
    }
    al::turnToRailDir(host, 8.0f);
    vector4 = *&sead::Vector3f::zero;
    al::calcRailPointPos(&vector4, host, host->mRailPointNo);
    vector3 = *&sead::Vector3f::zero;
    al::calcRailPointPos(&vector3, host, host->mRailPointNo + 1);
    s32 jumpStepArg = al::getRailPointArg1(host, host->mRailPointNo);
    s32 jumpStep = jumpStepArg < 0 ? 0xF : jumpStepArg;
    f32 rate = al::calcNerveRate(host, jumpStep);
    al::lerpVec(al::getTransPtr(host), vector4, vector3, rate);
    f32 jumpHeight = vector4.y < vector3.y ? 150.0f : 300.0f;
    s32 isLowJump = al::getRailPointArg2(host, host->mRailPointNo);
    if (isLowJump >= 0) jumpHeight = 150.0f;
    f32* transY = &al::getTransPtr(host)->y;
    f32 arc = sinF(rate * 180.0f * 0.017453292f);
    *transY = *transY + jumpHeight * arc;
    bool v26 = al::isStep(host, jumpStep);
    if (v26) {
        host->mRailPointNo++;
        al::setNerve(host, &sKinopioTelescopeNrvLand);
    }
}
