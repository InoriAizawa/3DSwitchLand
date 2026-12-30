void TelescopeNrvLookStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    Telescope* host = (Telescope*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->startLook();
        rp::changeBgmVolume(2, 0x14);
    }
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, host);
    host->updateCamera(frontDir, 1.0f);
    if (al::isStep(host, 0xF)) al::setNerve(host, &sTelescopeNrvLook);
}
