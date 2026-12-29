PlayerInput::PlayerInput()
{
    field<s32>(this, 0x8) = (s32)data_003C6A04; // the table of its third part, which has no functions in the game
    mIsMove = false;
    mMoveInput.x = 0.0f;
    mMoveInput.y = 0.0f;
    mMoveInput.z = 0.0f;
    mRawMoveInput.x = 0.0f;
    mRawMoveInput.y = 0.0f;
    mRawMoveInput.z = 0.0f;
    mIsHoldJump = false;
    mJumpTriggerFrame = 5;
    mIsValidJump = true;
    mIsTriggerDash = false;
    mIsHoldDash = false;
    mIsTriggerSquat = false;
    mIsHoldSquat = false;
    mIsTriggerStatue = false;
    mIsHoldStatue = false;
    mIsTriggerThrow = false;
    mIsTriggerTailAttack = false;
    mIsTriggerLR = false;
    mIsHoldLR = false;
    mIsHoldAction = false;
    mActionTriggerFrame = 5;
    unk4C = 0.0f;
    unk50 = 0.0f;
    mInvalidFrame = 0;
    mActor = NULL;
    mCollision = NULL;
    mAlongWallRate = 0.0f;
    mAlongWallFrame = 0;
    mIsInvalidUntilOnGround = true;
}
