void Barrel::rotateByRolling(bool isOnGround)
{
    sead::Vector3f moment;
    sead::Vector3f up;
    sead::Vector3f velocityCopy;
    sead::Vector3f velocity;
    f32 z;
    moment = *&sead::Vector3f::zero;
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x5 = -gravity->y;
    f32 x6 = -gravity->z;
    up.x = -gravity->x;
    up.y = x5;
    up.z = x6;
    if (isOnGround) {
        sead::Vector3f* groundNormal = &al::getOnGroundNormal(this, 0);
        f32 x9 = groundNormal->x;
        z = groundNormal->z;
        up.y = groundNormal->y;
        up.x = x9;
        up.z = z;
    }
    f32 radius = al::getSensorRadius(this);
    velocity.setMul(al::getVelocity(this), 1.0f);
    velocityCopy = velocity;
    al::calcMomentRollBall(&moment, velocityCopy, up, radius);
    sead::Quatf* quat = al::getQuatPtr(this);
    al::rotateQuatMoment(quat, *quat, moment);
}
