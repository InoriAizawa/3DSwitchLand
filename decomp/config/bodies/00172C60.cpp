void rp::calcPlayerSwimSquatVelocity(PlayerProperty* property, PlayerInput* input, f32 speed, f32 frontRate, f32 brakeRate)
{
    sead::Vector3f sideDir7;
    sead::Vector3f sideDir6;
    sead::Vector3f sideDir5;
    sead::Vector3f sideDir4;
    sead::Vector3f newVelocity;
    sead::Vector3f sideDir3;
    sead::Vector3f newFront;
    sead::Vector3f addVelocity;
    sead::Vector3f sideDir2;
    sead::Vector3f velocityDiff;
    sead::Vector3f inputDir;
    sead::Vector3f frontPart;
    sead::Vector3f sideDir;
    sead::Vector3f inputPart;
    sead::Vector3f targetVelocity;
    sead::Vector3f velocityH;
    sead::Vector3f velocityV;
    f32 x;
    f32 z;
    al::verticalizeVec(&velocityH, property->mOppositeGravity, property->mVelocity);
    al::parallelizeVec(&velocityV, property->mOppositeGravity, property->mVelocity);
    if (!input->isMove()) {
        velocityH.setMul(velocityH, brakeRate);
    } else {
        sead::Vector3f* moveInput = &input->getMoveInput();
        f32 x15 = moveInput->x;
        f32 y = moveInput->y;
        inputDir.z = moveInput->z;
        inputDir.x = x15;
        inputDir.y = y;
        al::normalize(&inputDir);
        if (property->mFrontVec.x * inputDir.x + property->mFrontVec.y * inputDir.y + property->mFrontVec.z * inputDir.z < 0.0f) {
            crossProduct(&sideDir, &property->mUpVec, &property->mFrontVec);
            al::normalize(&sideDir);
            z = sideDir.z;
            f32 x28 = sideDir.x;
            f32 y2 = sideDir.y;
            if (x28 * inputDir.x + y2 * inputDir.y + z * inputDir.z >= 0.0f) {
                inputDir.z = z;
                inputDir.x = x28;
                inputDir.y = y2;
            } else {
                inputDir.z = -z;
                inputDir.x = -x28;
                inputDir.y = -y2;
            }
        }
        sideDir2.setMul(inputDir, 1.0f - frontRate);
        inputPart = sideDir2;
        sideDir3.setMul(property->mFrontVec, frontRate);
        frontPart = sideDir3;
        sideDir4.setAdd(inputPart, frontPart);
        newFront = sideDir4;
        al::normalize(&newFront);
        property->setFrontVec(newFront);
        sideDir5.setMul(newFront, speed);
        targetVelocity = sideDir5;
        sideDir6.setSub(targetVelocity, velocityH);
        velocityDiff = sideDir6;
        sideDir7.setMul(velocityDiff, 0.5f);
        addVelocity = sideDir7;
        velocityH.setAdd(velocityH, addVelocity);
    }
    newVelocity.setAdd(velocityH, velocityV);
    property->mVelocity = newVelocity;
}
