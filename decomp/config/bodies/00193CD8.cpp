static f32 calcLength(const sead::Vector3f& vector)
{
    return __builtin_sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
}

static bool isAlmost(f32 value, f32 target, f32 range)
{
    f32 difference = value - target;
    return (difference > 0.0f ? difference : -difference) < range;
}

void al::CameraDashAngleTuner::update(sead::LookAtCamera* lookAtCamera, al::CameraDashAngleTunerParam* param)
{
    if (mIsEnable) updateNerve();

    f32 addAngleMax = param->mAddAngleMax;
    f32 zoomOutOffsetMax = param->mZoomOutOffsetMax;
    f32 decayRate = calcLength(*rp::getPlayerVelocity()) > 1.0f ? 0.06f : 0.07f;
    f32 convergeRate = calcLength(*rp::getPlayerVelocity()) > 1.0f ? 0.08f : 0.12f;
    if (al::isNerve((al::IUseNerve*)this, &sCameraDashAngleTunerNrvWait) || !al::isCameraRotatorNeutral()) {
        if (mAddAngle < 0.3f) mAddAngle = 0.0f;
        if (mZoomOutOffset < 4.0f) mZoomOutOffset = 0.0f;
        mAddAngle = mAddAngle * (1.0f - decayRate);
        mZoomOutOffset = mZoomOutOffset * (1.0f - decayRate);
    } else if (al::isNerve((al::IUseNerve*)this, &sCameraDashAngleTunerNrvDash)) {
        if (isAlmost(mAddAngle, addAngleMax, 0.3f)) mAddAngle = addAngleMax;
        if (isAlmost(mZoomOutOffset, zoomOutOffsetMax, 4.0f)) mZoomOutOffset = zoomOutOffsetMax;
        mAddAngle = (1.0f - convergeRate) * mAddAngle + convergeRate * addAngleMax;
        mZoomOutOffset = (1.0f - convergeRate) * mZoomOutOffset + convergeRate * zoomOutOffsetMax;
    }

    sead::Vector3f atToPos;
    atToPos.setSub(lookAtCamera->mPos, lookAtCamera->mAt);
    sead::Vector3f dir = sead::Vector3f::ez;
    al::normalizeOrFront(&dir, atToPos);
    al::rotateVecToVec(&dir, &dir, &sead::Vector3f::ey, mAddAngle);
    sead::Vector3f offset;
    offset.setMul(dir, calcLength(atToPos) + mZoomOutOffset);
    lookAtCamera->mPos.setAdd(offset, lookAtCamera->mAt);
}
