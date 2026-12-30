void DokanWorldWarpNrvMoveToCenter::execute(al::NerveKeeper* a1)
{
    sead::Vector3f up;
    sead::Quatf quat;
    sead::Vector3f trans;
    f32 y;
    f32 z;
    DokanWorldWarp* host = (DokanWorldWarp*)a1->mHost;
    if (al::isFirstStep(host)) {
        DokanGuide* dokanGuide = host->mDokanGuide;
        if (dokanGuide) dokanGuide->tryEnd();
        rp::setPuppetVelocity(host->mPuppet, sead::Vector3f::zero);
        sead::Vector3f* puppetTrans = &rp::getPuppetTrans(host->mPuppet);
        host->mStartTrans.x = puppetTrans->x;
        host->mStartTrans.y = puppetTrans->y;
        host->mStartTrans.z = puppetTrans->z;
        rp::startPuppetAction(host->mPuppet, sead::SafeString("DokanReady"));
        rp::calcPuppetQuat(&host->mStartQuat, host->mPuppet);
        al::calcTransLocalOffsetY(&host->mEndTrans, host, 150.0f);
        sead::Quatf* quatf = &al::getQuat(host);
        f32 x33 = quatf->x;
        y = quatf->y;
        z = quatf->z;
        host->mEndQuat.w = quatf->w;
        host->mEndQuat.x = x33;
        host->mEndQuat.y = y;
        host->mEndQuat.z = z;
        up = sead::Vector3f::ey;
        al::calcUpDirByQuat(&up, host);
        al::calcQuatFaceToCamera(&host->mEndQuat, up);
    }
    al::lerpVec(&trans, host->mStartTrans, host->mEndTrans, al::calcNerveRate(host, 5));
    rp::setPuppetTrans(host->mPuppet, trans);
    al::slerpQuat(&quat, host->mStartQuat, host->mEndQuat, al::calcNerveRate(host, 5));
    rp::setPuppetQuat(host->mPuppet, quat);
    if (al::isGreaterStep(host, 5)) al::setNerve(host, &sDokanWorldWarpNrvEnter);
}