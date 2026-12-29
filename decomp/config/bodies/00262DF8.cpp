PlayerCollisionContact::PlayerCollisionContact()
{
    field<s32>(this, 0x0) = (s32)data_003AE008; // its table, which stands in the code
    mIsCollided = false;
    mNormal.x = 0.0f;
    mNormal.y = 0.0f;
    mNormal.z = 0.0f;
    mDepth = 0.0f;
    mCollisionParts = NULL;
    mFloorCode = 0;
    mWallCode = 0;
    mSoundCode = 0;
}
