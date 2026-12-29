#pragma once

#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraParamVision; }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x14 bytes, as far as is known
class al::CameraParamVision
{
public:
    CameraParamVision(); // 002711D8
    bool init(al::ByamlIter* iter); // 0017A3D4

    f32 mFovyDegree; // 0
    f32 mStereovisionDistance; // 4
    f32 mStereovisionDepth; // 8
    f32 mNearClipDistance; // C
    f32 mFarClipDistance; // 10
};

extern nw::ut::internal::RuntimeTypeInfo sCameraTypeInfo;
