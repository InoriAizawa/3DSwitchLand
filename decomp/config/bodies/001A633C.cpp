WalkerStateWanderParam::WalkerStateWanderParam(s32 waitTime, s32 walkTime, const char* walkActionName, f32 walkAccel, f32 turnSpeedDegree, f32 nearTargetDistance, const char* waitActionName)
    : mWalkActionName(walkActionName), mWaitActionName(waitActionName)
{
    mWaitTime = waitTime;
    mWalkTime = walkTime;
    mWalkAccel = walkAccel;
    mTurnSpeedDegree = turnSpeedDegree;
    mNearTargetDistance = nearTargetDistance;
}
