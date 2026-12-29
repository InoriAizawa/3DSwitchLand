void PlayerActionPropeller::move()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerInput* input3;
    PlayerSound* sound;
    PlayerInput* input4;
    PlayerProperty* property5;
    f32 x46;
    PlayerConst* playerConst2;
    s32 v12;
    f32 x;
    PlayerProperty* property;
    PlayerInput* input;
    PlayerProperty* property2;
    PlayerInput* input2;
    PlayerConst* playerConst = rp::getPlayerConst();
    mSideSpeedRate = playerConst->getPropellerSideSpeedRate();
    switch (mState) {
    case cPlayerPropellerState_WaitRise:
        mIsBrakeWithoutInput = false;
        property = mParts->mProperty;
        x = property->mVelocity.x * property->mGravity.x + property->mVelocity.y * property->mGravity.y + property->mVelocity.z * property->mGravity.z;
        if (!(playerConst->getPropellerStartFallSpeed() <= x)) goto LA1;
        input = mParts->mInput;
        if (!input->isHoldJump()) goto LA1;
        property2 = mParts->mProperty;
        vector.setMul(property2->mGravity, property2->mGravity.x * property2->mVelocity.x + property2->mGravity.y * property2->mVelocity.y + property2->mGravity.z * property2->mVelocity.z);
        vector3 = vector;
        property2->mVelocity.setSub(property2->mVelocity, vector3);
        mState = cPlayerPropellerState_Rise;
        goto LA1;
    case cPlayerPropellerState_Brake:
        mIsBrakeWithoutInput = false;
        input2 = mParts->mInput;
        if (!input2->isHoldJump()) {
            mState = cPlayerPropellerState_Fall;
        } else {
            f32 propellerBrakeRate3 = playerConst->getPropellerBrakeRate();
            PlayerProperty* property3 = mParts->mProperty;
            rp::scaleVelocityDir(&property3->mVelocity, property3->mGravity, propellerBrakeRate3);
            PlayerProperty* property4 = mParts->mProperty;
            f32 x21 = property4->mVelocity.x * property4->mGravity.x + property4->mVelocity.y * property4->mGravity.y + property4->mVelocity.z * property4->mGravity.z;
            if (x21 < playerConst->getPropellerBrakeEndSpeed()) mState = cPlayerPropellerState_Rise;
        }
        break;
    case cPlayerPropellerState_Rise:
        mIsBrakeWithoutInput = false;
        if (updateRise()) mState = cPlayerPropellerState_Float;
        break;
    case cPlayerPropellerState_Float:
        mIsBrakeWithoutInput = true;
        input3 = mParts->mInput;
        if (!input3->isHoldJump()) goto LA1;
        sound = mParts->mSound;
        sound->holdSe("SePmLvPropellerFlyDownSlow", 2);
        goto LA1;
    case cPlayerPropellerState_Fall:
        mIsBrakeWithoutInput = false;
        goto LA1;
    case cPlayerPropellerState_WaitFloat:
        mIsBrakeWithoutInput = false;
        input4 = mParts->mInput;
        if (!input4->isHoldJump()) goto LA1;
        property5 = mParts->mProperty;
        al::verticalizeVec(&property5->mVelocity, property5->mOppositeGravity, property5->mVelocity);
        mState = cPlayerPropellerState_Float;
        goto LA1;
    default:
        goto LA1;
    }
    holdRiseSe();
LA1:;
    PlayerPropellerState state = mState;
    if (state != cPlayerPropellerState_WaitRise) {
        x46 = 0.0f;
        if (state == cPlayerPropellerState_Brake) goto LCB;
        if (state != cPlayerPropellerState_WaitFloat) {
            PlayerProperty* property6 = mParts->mProperty;
            if (!(property6->mVelocity.x * property6->mOppositeGravity.x + property6->mVelocity.y * property6->mOppositeGravity.y + property6->mVelocity.z * property6->mOppositeGravity.z > x46)) {
                PlayerConst* playerConst3 = rp::getPlayerConst();
                u32 v13 = playerConst3->getPropellerRiseFrame();
                u32 propellerRiseEndFrame = playerConst3->getPropellerRiseEndFrame();
                if (propellerRiseEndFrame + v13 <= mRiseFrame) {
                    PlayerInput* input5 = mParts->mInput;
                    if (!input5->isHoldJump()) {
                        playerConst2 = rp::getPlayerConst();
                        v12 = field<s32>(field<s32>(playerConst2, 0x0), 0x10);
                        goto LCA;
                    }
                    playerConst2 = rp::getPlayerConst();
                    v12 = field<s32>(field<s32>(playerConst2, 0x0), 0x3F4);
                    goto LCA;
                }
            }
            playerConst2 = rp::getPlayerConst();
            v12 = field<s32>(field<s32>(playerConst2, 0x0), 0x3F0);
            goto LCA;
        }
    }
    playerConst2 = rp::getPlayerConst();
    v12 = field<s32>(field<s32>(playerConst2, 0x0), 0x3EC);
LCA:;
    x46 = ((f32 (*)(s32))v12)((s32)playerConst2);
LCB:;
    mGravityAccel = x46;
    PlayerActionAir::move();
    PlayerProperty* property7 = mParts->mProperty;
    crossProduct(&vector2, &property7->mUpVec, &property7->mFrontVec);
    if (!al::normalizeOrZero(&vector2)) rp::scaleVelocityDir(&mParts->mProperty->mVelocity, vector2, 0.95f);
}
