ButtonAppear::ButtonAppear(ButtonTouch* touch, ButtonPaneAnim* anim, const char* waitAnimName)
    : ButtonDecide(touch, anim, waitAnimName)
{
    al::setNerve((al::LiveActor*)this, &sButtonAppearNrvAppear);
}
