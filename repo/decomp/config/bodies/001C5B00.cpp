void al::KeyPoseKeeper::init(const al::ActorInitInfo& info)
{
    mKeyPoseNum = al::calcLinkChildNum(info) + 1;
    al::tryGetArg3((s32*)&mMoveType, info);
    s32 keyPoseNum = mKeyPoseNum;
    al::KeyPose* keyPoses = (al::KeyPose*)operator new[](keyPoseNum * sizeof(al::KeyPose));
    if (keyPoses != NULL) constructArray(keyPoses, (void*)&construct<al::KeyPose>, sizeof(al::KeyPose), keyPoseNum);
    mKeyPoses = keyPoses;
    keyPoses[0].init(*info.mPlacementInfo);
    for (s32 i = 0; i < mKeyPoseNum - 1; i++) {
        al::ByamlIter linkIter;
        al::getLinksInfoByIndex(&linkIter, info, i);
        mKeyPoses[i + 1].init(linkIter);
    }
}
