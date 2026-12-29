void TelescopeNrvBindStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    sead::Vector3f puppetDir;
    Telescope* host = (Telescope*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Press");
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, host);
    sead::Vector3f* puppetFront = &rp::getPuppetFront(host->mPuppet);
    f32 puppetFrontX = puppetFront->x;
    f32 puppetFrontY = puppetFront->y;
    puppetDir.z = puppetFront->z;
    puppetDir.x = puppetFrontX;
    puppetDir.y = puppetFrontY;
    if (al::isReverseDirection(frontDir, puppetDir, 0.01f)) al::rotateVectorDegreeY(&puppetDir, -5.0f);
    al::rotateVecToVec(&puppetDir, &puppetDir, &frontDir, 30.0f);
    rp::setPuppetFront(host->mPuppet, puppetDir);
    if (al::isActionEnd(host)) al::setNerve(host, &sTelescopeNrvLookStart);
}
