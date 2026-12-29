void rp::addButton(ButtonGroup* buttonGroup, al::LayoutActor* actor, const char* paneName, const char* name, ButtonIdSet* idSet, const char* seName)
{
    ButtonInitInfo buttonInitInfo;
    buttonInitInfo.mPaneName = NULL;
    buttonInitInfo.mName = NULL;
    buttonInitInfo.mId = -1;
    buttonInitInfo.mIsNoTouch = false;
    buttonInitInfo.mIsStartAppear = false;
    buttonInitInfo.mIdSet = NULL;
    buttonInitInfo.mSeName = NULL;
    buttonInitInfo.mSeMax = 0;
    buttonInitInfo.set(paneName, name, idSet, seName);
    buttonGroup->addButton(actor, buttonInitInfo);
}
