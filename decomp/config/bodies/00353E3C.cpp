void TeresaRailNrvReaction::execute(al::NerveKeeper* keeper)
{
    TeresaRail* host = (TeresaRail*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host, "Reaction");
        al::hideShadow(host);
    }
    al::turnToTarget(host, rp::getPlayerTrans(), 3.0f);
    al::moveSyncRailTurn(host, host->mMoveSpeed);
    if (al::isActionEnd(host)) al::setNerve(host, &sTeresaRailNrvReactionAppear);
}
