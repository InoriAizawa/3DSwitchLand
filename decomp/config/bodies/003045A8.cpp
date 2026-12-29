void Dossun::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sDossunNrvWait, 0);
    al::tryGetArg0(&mHeight, info);
    bool hasTraceModel = true;
    al::tryGetArg1(&hasTraceModel, info);
    if (hasTraceModel) {
        mTraceModel = new DossunTrace("\203\150\203\142\203\130\203\223(\211\363\202\352\220\325\203\202\203\146\203\213)" /* ドッスン(壊れ跡モデル) */, "DossunTrace");
        mTraceModel->init(info);
    }
    f32 shadowScale;
    if (al::tryGetArg5(&shadowScale, info)) {
        sead::Vector3f size = *al::getShadowSize(this, "Body");
        sead::Vector3f shadowSize;
        shadowSize.setMul(size, shadowScale * 0.01f);
        al::setShadowSize(this, "Body", shadowSize);
    }

    // The place in the map is where it lands: it waits above that.
    mLandTrans = al::getTrans(this);
    sead::Vector3f trans = mLandTrans;
    sead::Vector3f fall;
    fall.setMul(mUpDir, mHeight);
    trans.setAdd(trans, fall);
    al::setTrans(this, trans);
    al::calcSideDir(&mSideDir, this);
    al::calcUpDir(&mUpDir, this);

    f32 clippingRadius = 250.0f + mHeight * 0.5f;
    sead::Vector3f toCenter;
    toCenter.setMul(mUpDir, clippingRadius);
    sead::Vector3f clippingTrans;
    clippingTrans.setAdd(mLandTrans, toCenter);
    mClippingTrans = clippingTrans;
    al::setClippingInfo(this, &mClippingTrans, clippingRadius);

    mBreakModel = new al::BreakModel(this, "\203\150\203\142\203\130\203\223(\211\363\202\352\203\202\203\146\203\213)" /* ドッスン(壊れモデル) */, "DossunBreak", NULL, "Break");
    mBreakModel->init(info);
    rp::initItemCoin(this, info, 3);
    makeActorAppeared();
}
