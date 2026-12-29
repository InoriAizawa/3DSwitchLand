void PunpunStateMoveNrvFall::execute(al::NerveKeeper* keeper)
{
    PunpunStateMove* host = (PunpunStateMove*)keeper->mHost;
    if (al::isActionEnd(host->mActor)) al::tryStartAction(host->mActor, "Fall");
    if (host->mParabola->isEnd()) {
        al::addVelocityToGravity(host->mActor, 1.0f);
    } else {
        host->mParabola->updateNerve();
    }
    const sead::Vector3f& playerTrans = rp::getPlayerTrans();
    al::turnVecToTarget(host->mActor, al::getFrontPtr(host->mActor), playerTrans, *host->mParam->mTurnSpeed);
    if (al::isGreaterStep((al::IUseNerve*)host, 10) && al::isOnGround(host->mActor, 0)) {
        al::setVelocityZero(host->mActor);
        al::tryStartAction(host->mActor, "Land");
        al::tryStartAction(host->mBoomerang, "JumpEnd");
        al::tryStartAction(al::getShadow(host->mBoomerang, "Body"), "JumpEnd");
        al::setNerve((al::LiveActor*)host, &sPunpunStateMoveNrvLand);
    }
}
