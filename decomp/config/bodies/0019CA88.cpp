static void killWithEffect(al::LayoutActor* layout)
{
    if (layout->getEffectKeeper()) al::tryKillEmitterAndParticleAll(layout);
    rp::tryKill(layout);
}

void CommonLayoutHolder::killLayouts()
{
    if (mSpotLight) killWithEffect(mSpotLight);
    if (mCannonScope) killWithEffect(mCannonScope);
    if (mChangeCover) killWithEffect(mChangeCover);
    if (mGuide3D) killWithEffect(mGuide3D);
}
