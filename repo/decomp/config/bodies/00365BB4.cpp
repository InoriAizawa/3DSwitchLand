void EntranceCameraObjNrvEndByPlayerLand::execute(al::NerveKeeper* keeper)
{
    EntranceCameraObj* host = (EntranceCameraObj*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) rp::invalidateCameraOperation();
    if (rp::isPlayerOnGround()) {
        al::endCamera(host->mCameraTicket);
        rp::validateCameraOperation();
        host->kill();
    }
}
