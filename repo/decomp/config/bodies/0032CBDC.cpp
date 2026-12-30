bool PlayerStateInfo::isHipDrop()
{
    PlayerAction* action = mActionGraph->getCurrentAction();
    if (sead::IsDerivedFrom<PlayerActionHipDrop>(action)) return true;
    if (sead::IsDerivedFrom<PlayerActionStatue>(action)) {
        PlayerProperty* property = mParts->mProperty;
        if (0.0f > property->mVelocity.x * property->mOppositeGravity.x + property->mVelocity.y * property->mOppositeGravity.y + property->mVelocity.z * property->mOppositeGravity.z) return true;
    }
    return sead::IsDerivedFrom<PlayerActionSwimDive>(action) || sead::IsDerivedFrom<PlayerActionSwimHipDrop>(action);
}
