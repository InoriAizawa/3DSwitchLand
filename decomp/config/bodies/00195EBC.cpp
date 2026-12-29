void rp::addHoldButton(ButtonGroup* group, al::LayoutActor* layout, const char* paneName, const char* name, s32 id, const char* seName)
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
    buttonInitInfo.set(paneName, name, id, seName);
    group->addHoldButton(layout, buttonInitInfo);
}
