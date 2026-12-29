#include "Library/Camera/PropellerCamera.hpp"

#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__PropellerCameraNrvEnd.hpp"
#include "Library/Nerve/al__PropellerCameraNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::PropellerCamera::PropellerCamera()
{
    mIsEnable = NULL;
    mLookAtCamera = NULL;
    mStartLookAtCamera = NULL;
    void* startCamera = operator new(0x58);
    if (startCamera) {
        void* p2 = startCamera;
        field<s32>(startCamera, 0x0) = (s32)data_003DA854;
        nn::math::MTX34Copy((sead::Matrix34f*)((u8*)startCamera + 0x4), &sIdentityMatrix34);
        field<s32>(p2, 0x0) = (s32)data_003D9628;
        field<f32>(p2, 0x34) = 0.0f;
        field<f32>(p2, 0x38) = 0.0f;
        field<f32>(p2, 0x3C) = 10.0f;
        field<f32>(p2, 0x40) = 0.0f;
        field<f32>(p2, 0x44) = 0.0f;
        field<f32>(p2, 0x48) = 0.0f;
        field<f32>(p2, 0x4C) = 0.0f;
        field<f32>(p2, 0x50) = 1.0f;
        startCamera = p2;
        field<f32>(p2, 0x54) = 0.0f;
    }
    mStartLookAtCamera = (sead::LookAtCamera*)startCamera;
    initNerve(&sPropellerCameraNrvWait, 0);
}
