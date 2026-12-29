KickStone::KickStone(const char* name)
    : al::MapObjActor(name)
{
    f32 x;
    mItemType = cItemType_None;
    mKickNum = 0;
    mKickInterval = 0;
    mBreakModel = NULL;
    mStateHole = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mAngularVelocity.x = sead::Vector3f::zero.x;
    mAngularVelocity.y = y;
    mAngularVelocity.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mGroundPos.x = sead::Vector3f::zero.x;
    mGroundPos.y = y2;
    mGroundPos.z = z2;
    mIsBuried = true;
    mIsPushed = false;
    mIsKicked = false;
    mPushInvalidTimer = 0;
}
