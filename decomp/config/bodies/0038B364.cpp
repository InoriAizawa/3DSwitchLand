void initGyroscopeStatics()
{
    if ((sHidVectorZeroGuard & 1) == 0 && __cxa_guard_acquire(&sHidVectorZeroGuard)) {
        sHidVectorZero.x = 0.0f;
        sHidVectorZero.y = 0.0f;
        sHidVectorZero.z = 0.0f;
    }
    sZeroVector3 = sHidVectorZero;
    if ((sHidDirectionIdentityGuard & 1) == 0 && __cxa_guard_acquire(&sHidDirectionIdentityGuard)) {
        sHidDirectionIdentity.x.x = 1.0f;
        sHidDirectionIdentity.x.y = 0.0f;
        sHidDirectionIdentity.x.z = 0.0f;
        sHidDirectionIdentity.y.x = 0.0f;
        sHidDirectionIdentity.y.y = 1.0f;
        sHidDirectionIdentity.y.z = 0.0f;
        sHidDirectionIdentity.z.x = 0.0f;
        sHidDirectionIdentity.z.y = 0.0f;
        sHidDirectionIdentity.z.z = 1.0f;
    }
    sIdentityDirection = sHidDirectionIdentity;
    sGyroscopeReadyTickLow = 0;
    sGyroscopeReadyTickHigh = 0;
}
