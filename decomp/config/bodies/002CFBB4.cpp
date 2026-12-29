void rp::calcCameraTargetTrans(sead::Vector3f* trans)
{
    *trans = rp::getPlayerPos();
    if (!((PlayerActor*)getPlayerActor())->mParts->mBodyTilt->isTilted()) return;

    sead::Matrix34f playerMtx;
    al::calcActorMtx(&playerMtx, getPlayerActor());
    sead::Vector3f center;
    center.x = playerMtx.m[0][1];
    center.y = playerMtx.m[1][1];
    center.z = playerMtx.m[2][1];
    f32 height = rp::getPlayerConst()->getBodyHeight();
    height *= rp::getPlayerFigureScale(&((PlayerActor*)getPlayerActor())->mParts->mFigureStatus->mFigure);
    center.setMul(center, height);
    sead::Vector3f standCenter;
    standCenter.setMul(sead::Vector3f::ey, height);
    center.setSub(center, standCenter);
    trans->setAdd(*trans, center);
}
