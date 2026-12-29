#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/ResTransformAnim.hpp"

nw::gfx::CalculatedTransform::CalculatedTransform()
{
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mMtx, &sIdentityMtx34);
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mFlags = 0x801;
}
