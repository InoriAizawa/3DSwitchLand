s32 al::CollisionParts::checkStrikeSphere(al::SphereHitInfoPool* pool, const sead::Vector3f& position, s32 isMovingReaction, f32 radius, al::TriangleFilterBase* triangleFilter)
{
    f32 bb8;
    sead::Vector3f vector7;
    s32 stepFilter[3]; // the table, the movement, the caller's filter
    al::SphereInterpolator sphereInterpolator;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 v5;
    transformVector(&vector4, &mBaseInvMtx, (sead::Vector3f*)&position);
    f32 x5 = radius * mInvScale;
    if (isMovingReaction != 0 && mFramesSinceMoved == 0) {
        transformVector(&vector2, &mPrevBaseInvMtx, (sead::Vector3f*)&position);
        vector3.setSub(vector4, vector2);
        rotateVector(&vector3, &mBaseMtx, &vector3);
        f32 x18 = x5 * 0.9f;
        if (35.0f < x18) x18 = 35.0f;
        sphereInterpolator.startInterp(vector2, vector4, x5, x5, x18);
        field<s32>(stepFilter, 0x0) = (s32)data_003AEAC4;
        field<s32>(stepFilter, 0x4) = (s32)&vector3;
        field<s32>(stepFilter, 0x8) = (s32)triangleFilter;
        while (bits(sphereInterpolator.mPreviousRate) != 0x3F800000 || bits(sphereInterpolator.mRate) != 0x3F800000) {
            sphereInterpolator.calcInterp(&vector, &bb8, &vector5);
            vector7.x = -vector5.x;
            vector7.y = -vector5.y;
            vector7.z = -vector5.z;
            rotateVector(&vector7, &mBaseMtx, &vector7);
            field<s32>(stepFilter, 0x4) = sphereInterpolator.mRate >= 1.0f ? 0 : (s32)&vector3;
            v5 = checkStrikeSphereCore(pool, position, vector, bb8, vector7, (al::TriangleFilterBase*)stepFilter);
            if (v5 != 0) return v5;
            sphereInterpolator.nextStep();
        }
        return 0;
    }
    vector6.x = 0.0f;
    vector6.y = 0.0f;
    vector6.z = 0.0f;
    v5 = checkStrikeSphereCore(pool, position, vector4, x5, vector6, triangleFilter);
    return v5;
}
