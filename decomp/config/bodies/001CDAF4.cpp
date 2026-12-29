al::ActionEffectCtrl* al::ActionEffectCtrl::tryCreate(al::IUseEffectKeeper* user)
{
    if (!user->getEffectKeeper()) return NULL;

    al::EffectKeeper* keeper = user->getEffectKeeper();
    s32 actionNum = 0;
    for (s32 i = 0; i < keeper->mEffectNum; i++) actionNum += keeper->mEffects[i]->mInfo->mActionNum;
    if (actionNum <= 0) return NULL;

    al::ActionEffectCtrl* ctrl = (al::ActionEffectCtrl*)operator new(sizeof(al::ActionEffectCtrl));
    if (!ctrl) return NULL;
    ctrl->mUser = user;
    ctrl->mActionName = NULL;
    ctrl->mInfoNum = 0;
    ctrl->mInfos = NULL;

    keeper = user->getEffectKeeper();
    s32 infoNum = 0;
    for (s32 i = 0; i < keeper->mEffectNum; i++) infoNum += keeper->mEffects[i]->mInfo->mActionNum;
    ctrl->mInfoNum = infoNum;
    void* infos = operator new[](infoNum * sizeof(al::ActionEffectInfo));
    if (infos) constructArray(infos, (void*)&construct<al::ActionEffectInfo>, sizeof(al::ActionEffectInfo), infoNum);
    ctrl->mInfos = (al::ActionEffectInfo*)infos;

    s32 infoIndex = 0;
    for (s32 i = 0; i < keeper->mEffectNum; i++) {
        al::EffectInfo* effectInfo = keeper->mEffects[i]->mInfo;
        for (s32 j = 0; j < effectInfo->mActionNum; j++, infoIndex++) {
            al::ActionEffectInfo* info = &ctrl->mInfos[infoIndex];
            info->mActionInfo = &effectInfo->mActionInfos[j];
            info->mEffectName = effectInfo->mName;
        }
    }
    return ctrl;
}
