void al::LiveActor::initRailKeeper(const al::ActorInitInfo& info)
{
    mRailKeeper = al::tryCreateRailKeeper(*info.mPlacementInfo);
}
