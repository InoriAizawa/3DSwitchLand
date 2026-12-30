void Barrel::startThrow(const sead::Vector3f& velocity)
{
    sead::Vector3f frontDir2;
    sead::Vector3f throwVelocity2;
    sead::Vector3f throwVelocity;
    f32 x = velocity.x;
    f32 y = velocity.y;
    f32 z = velocity.z;
    mSpeed = __builtin_sqrtf(x * x + y * y + z * z);
    al::tryStartAction(this, "Wait");
    frontDir2 = *&sead::Vector3f::zero;
    al::calcFrontDirByQuat(&frontDir2, this);
    al::onCollide(this);
    throwVelocity.setMul(frontDir2, mSpeed);
    throwVelocity2 = throwVelocity;
    al::setVelocity(this, throwVelocity2);
    al::startHitReaction(this, "\224\255\216\313" /* 発射 */);
    al::startNerveAction(this, "FallFirst");
}
