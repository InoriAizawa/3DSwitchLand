// Goes on step by step until something is hit or the end is reached.
static bool moveUntilHit(al::Collider* collider, al::SphereInterpolator* interpolator, al::CollisionPartsFilterBase* partsFilter,
                         al::TriangleFilterBase* triangleFilter, al::SphereHitInfo* hitInfos, u32 maxHitInfoNum, s32* hitNum)
{
    while (interpolator->mPreviousRate != 1.0f || interpolator->mRate != 1.0f) {
        sead::Vector3f position;
        f32 radius;
        interpolator->calcInterp(&position, &radius, NULL);
        bool isHit = (collider->mFlags & 2) != 0 ? al::checkStrikeSphereMovingReaction(position, partsFilter, triangleFilter, radius)
                                                 : al::checkStrikeSphere(position, partsFilter, triangleFilter, radius);
        if (isHit) {
            *hitNum = collider->obtainMoreCollisionHitInfo(hitInfos, maxHitInfoNum);
            return true;
        }
        interpolator->nextStep();
    }
    return false;
}

F3 al::Collider::collide(const sead::Vector3f& velocity)
{
    const f32 cStepLengthMax = 35.0f;
    const f32 cStepRate = 0.9f;

    al::SphereHitInfo* hitInfos;
    u32 maxHitInfoNum;
    if (mMaxHitInfoNum != 0) {
        maxHitInfoNum = mMaxHitInfoNum;
        hitInfos = mHitInfos;
    } else {
        al::getCollisionDirector()->getSphereHitInfoBuffer(&hitInfos, &maxHitInfoNum);
    }

    sead::Vector3f checkPosition = { 0.0f, 0.0f, 0.0f };
    sead::Vector3f moveResult = { 0.0f, 0.0f, 0.0f };
    calcCheckPos(&checkPosition);
    sead::Vector3f currentPosition = mPreviousPosition;
    f32 currentRadius = mPreviousRadius;

    f32 stepLength = mRadius * cStepRate;
    if (!(stepLength < mPreviousRadius * cStepRate)) stepLength = mPreviousRadius * cStepRate;
    if (cStepLengthMax < stepLength) stepLength = cStepLengthMax;

    sead::Vector3f floorMove = { 0.0f, 0.0f, 0.0f };
    if ((mFlags & 1) != 0 && !(mFloorDepth < 0.0f) && mFloorHitInfo.mTriangle.isHostMoved()) {
        mFloorHitInfo.mTriangle.calcForceMovePower(&floorMove, checkPosition);
        const sead::Vector3f& floorNormal = mFloorHitInfo.mTriangle.mNormals[0];
        if (floorNormal.x * floorMove.x + floorNormal.y * floorMove.y + floorNormal.z * floorMove.z > 0.0f) {
            al::verticalizeVec(&floorMove, floorNormal, floorMove);
        }
    }

    mHitInfoNum = 0;
    mFloorDepth = -99999.0f;
    mWallDepth = -99999.0f;
    mCeilingDepth = -99999.0f;
    mFixVector.x = 0.0f;
    mFixVector.y = 0.0f;
    mFixVector.z = 0.0f;

    // First to where the floor carries it, then on by the velocity.
    al::SphereInterpolator interpolator;
    sead::Vector3f move; // where it should go, later what is left of the way
    move.setAdd(checkPosition, floorMove);
    interpolator.startInterp(mPreviousPosition, move, mPreviousRadius, mRadius, stepLength);
    s32 hitNum = 0;
    move.setAdd(checkPosition, floorMove);
    move.setSub(move, mPreviousPosition);
    if (!al::isNearZero(move, 0.001f) || !al::isNearZero(mPreviousRadius - mRadius, 0.001f)) {
        findCollidePos(&interpolator, &currentPosition, &currentRadius, hitInfos, maxHitInfoNum);
    }

    stepLength = mPreviousRadius * cStepRate;
    if (cStepLengthMax < stepLength) stepLength = cStepLengthMax;
    move.setAdd(currentPosition, velocity);
    interpolator.startInterp(currentPosition, move, mRadius, mRadius, stepLength);
    hitNum = 0;
    if (!moveUntilHit(this, &interpolator, mPartsFilter, mTriangleFilter, hitInfos, maxHitInfoNum, &hitNum)) {
        moveResult.setSub(currentPosition, checkPosition);
        moveResult.setAdd(moveResult, velocity);
    } else {
        // Slides along what it hits.
        sead::Vector3f fixSum = { 0.0f, 0.0f, 0.0f };
        bool isFirst = true;
        u32 startIndex = 0;
        for (;;) {
            sead::Vector3f fixVector = { 0.0f, 0.0f, 0.0f };
            sead::Vector3f fixNormal = { 0.0f, 0.0f, 0.0f };
            calcResultVec(hitInfos, &fixVector, &fixNormal, isFirst, startIndex);
            isFirst = false;
            startIndex += hitNum;

            interpolator.calcInterp(&currentPosition, &currentRadius, &move);
            currentPosition.setAdd(currentPosition, fixVector);
            fixSum.setAdd(fixSum, fixVector);

            sead::Vector3f fixDirection = fixVector;
            if (al::isNearZero(fixDirection, 0.001f)) fixDirection = fixNormal;
            al::normalizeOrZero(&fixDirection);
            f32 moveIntoWall = move.x * fixDirection.x + move.y * fixDirection.y + move.z * fixDirection.z;
            if (moveIntoWall < 0.0f) move.setMulAdd(-moveIntoWall, fixDirection, move);
            if (velocity.x * move.x + velocity.y * move.y + velocity.z * move.z < 0.0f) break;

            sead::Vector3f endPosition;
            endPosition.setAdd(currentPosition, move);
            interpolator.startInterp(currentPosition, endPosition, currentRadius, mRadius, stepLength);
            interpolator.nextStep();
            hitNum = 0;
            moveUntilHit(this, &interpolator, mPartsFilter, mTriangleFilter, hitInfos, maxHitInfoNum, &hitNum);
            if (interpolator.mRate < 1.0f) continue;

            interpolator.calcInterpPos(&currentPosition);
            if (hitNum > 0) {
                calcResultVec(hitInfos, &fixVector, NULL, false, startIndex);
                currentPosition.setAdd(currentPosition, fixVector);
            }
            break;
        }
        storeCurrentHitInfo(hitInfos);
        mFixVector = fixSum;
        moveResult.setSub(currentPosition, checkPosition);
    }

    mPreviousPosition.setAdd(checkPosition, moveResult);
    mPreviousRadius = mRadius;
    if (mFloorDepth >= 0.0f) {
        mTimeInAir = 0;
        mLastFloorNormal = mFloorHitInfo.mTriangle.mNormals[0];
    } else if (mTimeInAir < mTimeInAir + 1) {
        mTimeInAir++;
    }
    return pack(moveResult.x, moveResult.y, moveResult.z);
}
