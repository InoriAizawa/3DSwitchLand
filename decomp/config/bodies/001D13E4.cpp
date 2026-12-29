al::RailMoveMovement::RailMoveMovement(al::LiveActor* actor, const al::ActorInitInfo& info, const char* speedArgName, const char* moveTypeArgName)
    : mActor(actor), mSpeed(10.0f), mMoveType(0)
{
    al::tryGetArgF32(&mSpeed, *info.mPlacementInfo, speedArgName);
    al::tryGetArgS32(&mMoveType, *info.mPlacementInfo, moveTypeArgName);
    if ((u32)mMoveType >= 3) mMoveType = 0;
    initNerve(&sRailMoveMovementNrvMove, 0);
}
