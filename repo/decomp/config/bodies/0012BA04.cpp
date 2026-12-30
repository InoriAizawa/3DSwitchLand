void CourseClear::exeAppear()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        al::startLayoutAnim(this, "Appear");

        const char* seActionName = NULL;
        mAppearEffectName = "AppearNormal";
        switch (getTimeLeftToShow() % 10) {
        case 1:
            seActionName = "AppearCracker";
            mAppearEffectName = "AppearC";
            break;
        case 3:
            seActionName = "AppearFirework";
            mAppearEffectName = "AppearA";
            break;
        case 6:
            seActionName = "AppearBalloon";
            mAppearEffectName = "AppearB";
            break;
        default:
            mAppearEffectName = "AppearNormal";
            break;
        }
        if (mIsLastCourse) {
            seActionName = NULL;
            mAppearEffectName = "AppearNormal";
        }

        al::tryEmitEffect(this, mAppearEffectName, NULL);
        if (seActionName) mActionSeCtrl->startAction(seActionName);
    }
    if (al::isLayoutAnimEnd(this)) al::setNerve((al::LiveActor*)this, &sCourseClearNrvWait);
}
