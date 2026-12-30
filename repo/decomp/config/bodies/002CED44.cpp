bool rp::tryRemovePlayerBlock(al::HitSensor* playerSensor, bool isAtGoal, bool isBlowLow)
{
    s32 kind = 0;
    if (!((PlayerActor*)playerSensor->mParentActor)->mParts->mWearBox->isWearKind(kind)) {
        kind = 1;
        if (!((PlayerActor*)playerSensor->mParentActor)->mParts->mWearBox->isWearKind(kind)) return false;
    }
    ((PlayerActor*)playerSensor->mParentActor)->mModelHolder->showShadow();
    ((PlayerActor*)playerSensor->mParentActor)->mParts->mWearBox->remove(kind, isAtGoal, isBlowLow);
    return true;
}
