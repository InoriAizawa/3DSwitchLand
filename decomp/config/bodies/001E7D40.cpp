void PlayerBoomerang::hideNearCamera(f32 distance)
{
    sead::Vector3f* trans = &al::getTrans(this);
    sead::Vector3f* cameraPos = al::getSceneCameraPos();
    f32 x = trans->x - cameraPos->x;
    f32 z = trans->z - cameraPos->z;
    bool isHideModel = mFlags.mIsHideModel;
    f32 y = trans->y - cameraPos->y;
    if (!(distance > __builtin_sqrtf(x * x + y * y + z * z))) {
        if (!isHideModel) return;
        al::showModel(this);
        al::endEffectClipped(this);
    } else {
        if (isHideModel) return;
        al::hideModel(this);
        al::startEffectClipped(this);
    }
}
