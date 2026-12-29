bool al::updateNerveStateAndNextNerve(al::IUseNerve* user, al::Nerve* nextNerve)
{
    if (!user->getNerveKeeper()->mStateCtrl->updateCurrentState()) return false;
    al::setNerve((al::LiveActor*)user, nextNerve);
    return true;
}
