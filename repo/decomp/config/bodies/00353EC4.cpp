void TeresaRailNrvReactionAppear::execute(al::NerveKeeper* keeper)
{
    TeresaRail* host = (TeresaRail*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host, "ReactionAppear");
        al::showShadow(host);
    }
    al::turnToTarget(host, rp::getPlayerTrans(), 3.0f);
    al::moveSyncRailTurn(host, host->mMoveSpeed);
    if (al::isActionEnd(host)) al::setNerve(host, &sTeresaRailNrvMove);
}
