void JumpFlipBoardNrvWait::execute(al::NerveKeeper* keeper)
{
    JumpFlipBoard* host = (JumpFlipBoard*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mRotateDegree = host->mIsFlipped ? 0.0f : 180.0f;
        host->updateRotate();
    }
    if (rp::isPlayerJumpTrigger()) al::setNerve(host, &sJumpFlipBoardNrvFlip);
}
