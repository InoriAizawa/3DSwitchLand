sead::Vector3f& rp::tryGetPlayerTrans(al::LiveActor* actor)
{
    if (!al::getPlayerActor()) return (sead::Vector3f&)sead::Vector3f::zero;
    return rp::getPlayerPos();
}
