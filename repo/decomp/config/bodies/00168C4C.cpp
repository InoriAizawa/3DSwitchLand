BunbunStateBattleBase::BunbunStateBattleBase(const sead::SafeString& name, Bunbun* bunbun)
{
    name.cstr(); // for the parent's constructor, which doesn't look at it
    mBunbun = bunbun;
}
