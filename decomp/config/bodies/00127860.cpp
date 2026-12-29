void UpperBlock::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector2;
    s32 b18[1];
    al::initActor(this, info);
    al::initNerve(this, &sUpperBlockNrvWait, 0);
    field<u8>(b18, 0x0) = 0;
    al::tryGetArg3((bool*)b18, info);
    if (field<u8>(b18, 0x0) != 0) {
        al::initSubActorKeeperNoFile(this, info, 1);
        mSnowCover = new SnowCover("SnowCoverBlock");
        ::copyMatrix(&mSnowCoverMtx, getBaseMtx());
        vector2 = *&sead::Vector3f::ez;
        al::calcFrontDir(&vector2, this);
        al::makeMtxRotateUpFront(&mSnowCoverMtx, sead::Vector3f::ey, vector2);
        mSnowCoverMtx.m[0][3] += 0.0f;
        mSnowCoverMtx.m[1][3] += -50.0f;
        mSnowCoverMtx.m[2][3] += 0.0f;
        mSnowCover->initPartsModel(this, info, "SnowCoverBlock", &mSnowCoverMtx);
        al::registerSubActorSyncClipping(this, mSnowCover);
    }
    rp::initShadowByArg4AndArg5(this, info, NULL);
    makeActorAppeared();
}
