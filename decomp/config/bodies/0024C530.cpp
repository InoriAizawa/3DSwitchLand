f32 al::CollisionParts::makeEqualScale(sead::Matrix34f* mtx)
{
    sead::Vector3f mtxScale;
    al::calcMtxScale(&mtxScale, *mtx);
    sead::Vector3f difference;
    difference.x = mtxScale.x - mtxScale.y;
    difference.y = mtxScale.y - mtxScale.z;
    difference.z = mtxScale.z - mtxScale.x;
    if (al::isNearZero(difference, 0.001f)) return mtxScale.x;

    f32 baseScale = 1.0f;
    f32 scaleX, scaleY, scaleZ;
    if (mEqualScaleType == 1) {
        baseScale = (mtxScale.x + mtxScale.y + mtxScale.z) * (1.0f / 3.0f);
        scaleX = baseScale / mtxScale.x;
        scaleY = baseScale / mtxScale.y;
        scaleZ = baseScale / mtxScale.z;
    } else if (mEqualScaleType == 2) {
        scaleX = 1.0f / mtxScale.x;
        scaleY = 1.0f / mtxScale.y;
        scaleZ = 1.0f / mtxScale.z;
    }
    for (s32 i = 0; i < 3; i++) {
        mtx->m[i][0] *= scaleX;
        mtx->m[i][1] *= scaleY;
        mtx->m[i][2] *= scaleZ;
    }
    return baseScale;
}
