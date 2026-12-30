bool rp::isActorUpsideDown(al::LiveActor* actor)
{
    sead::Vector3f upDir = sead::Vector3f::ey;
    al::calcUpDirByQuat(&upDir, actor);
    return upDir.y < 0.0f;
}
