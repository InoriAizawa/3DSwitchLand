void GyroLauncher::updateFly()
{
    sead::Quatf puppetQuat;
    sead::Vector3f backDir;
    sead::Vector3f velocity;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = &rp::getPuppetVelocity(mPlayerPuppet);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    velocity.z = vector3f->z;
    velocity.x = x5;
    velocity.y = y;
    if (!al::isGreaterEqualStep(this, 0x1E)) {
        vector.setMul(al::getGravity(this), 0.2f);
        backDir = vector;
        velocity.setAdd(velocity, backDir);
        velocity.setMul(velocity, 0.999f);
    } else {
        vector.setMul(al::getGravity(this), 1.3f);
        backDir = vector;
        velocity.setAdd(velocity, backDir);
        velocity.setMul(velocity, 0.99f);
    }
    rp::setPuppetVelocity(mPlayerPuppet, velocity);
    rp::movePuppetInAir(mPlayerPuppet);
    f32 courseMiniature = flt((s32)data_0043050C);
    f32 s_00430504 = flt((s32)data_00430504);
    f32 x46 = data_00430508;
    puppetQuat.x = sead::Quatf::unit.x;
    puppetQuat.w = courseMiniature;
    puppetQuat.y = s_00430504;
    puppetQuat.z = x46;
    rp::calcPuppetQuat(&puppetQuat, mPlayerPuppet);
    if (!mIsLandingPredicted) {
        bool isPredicted = isPredictLanding(0x13, 0x14, al::getNerveStep(this));
        mIsLandingPredicted = isPredicted;
        if (isPredicted) {
            rp::startPuppetAction(mPlayerPuppet, sead::SafeString("CannonFlyLand"));
            if (mIsLandingPredicted) goto L5E;
        }
        al::turnQuatUpToDir(&puppetQuat, puppetQuat, rp::getPuppetVelocity(mPlayerPuppet), 1.0f);
        rp::setPuppetQuat(mPlayerPuppet, puppetQuat);
        return;
    }
L5E:;
    sead::Vector3f* vector3f2 = &rp::getPuppetVelocity(mPlayerPuppet);
    backDir.x = -vector3f2->x;
    backDir.y = -vector3f2->y;
    backDir.z = -vector3f2->z;
    al::turnQuatUpToDir(&puppetQuat, puppetQuat, backDir, 1.0f);
    rp::setPuppetQuat(mPlayerPuppet, puppetQuat);
}
