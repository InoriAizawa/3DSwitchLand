s32 al::CollisionParts::checkStrikeSphereForPlayer(al::SphereHitInfoPool* pool, const sead::Vector3f& position, al::TriangleFilterBase* triangleFilter, f32 radius)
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
    f32 invScale = mInvScale;
    if (mFramesSinceMoved == 0) {
        transformVector(&vector3, &mPrevBaseInvMtx, (sead::Vector3f*)&position);
        vector2.setSub(vector4, vector3);
        rotateVector(&vector2, &mBaseMtx, &vector2);
        f32 x17 = 35.0f;
        f32 x18 = radius * invScale * 0.9f;
        if (!(x17 < x18)) x17 = x18;
        sphereInterpolator.startInterp(vector3, vector4, radius * invScale, radius * invScale, x17);
        field<s32>(stepFilter, 0x0) = (s32)data_003AEAC4;
        field<s32>(stepFilter, 0x4) = (s32)&vector2;
        field<s32>(stepFilter, 0x8) = (s32)triangleFilter;
        while (bits(sphereInterpolator.mPreviousRate) != 0x3F800000 || bits(sphereInterpolator.mRate) != 0x3F800000) {
            sphereInterpolator.calcInterp(&vector, &bb8, &vector5);
            vector7.x = -vector5.x;
            vector7.y = -vector5.y;
            vector7.z = -vector5.z;
            rotateVector(&vector7, &mBaseMtx, &vector7);
            field<s32>(stepFilter, 0x4) = 0;
            v5 = checkStrikeSphereForPlayerCore(pool, position, vector, bb8, vector7, (al::TriangleFilterBase*)stepFilter);
            if (v5 != 0) return v5;
            sphereInterpolator.nextStep();
        }
        return 0;
    }
    vector6.x = 0.0f;
    vector6.y = 0.0f;
    vector6.z = 0.0f;
    v5 = checkStrikeSphereForPlayerCore(pool, position, vector4, radius * invScale, vector6, triangleFilter);
    return v5;
}
