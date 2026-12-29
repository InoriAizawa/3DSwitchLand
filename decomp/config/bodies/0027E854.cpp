void al::LayoutActor::kill()
{
    if (getEffectKeeper() != NULL) getEffectKeeper()->killAll();
    mIsAlive = false;
}
