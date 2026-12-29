#pragma once

#include "Library/Sead/LookAtCameraTypes.hpp"

namespace sead { class OrthoCamera; }
namespace sead { class OrthoProjection; }

// 0x58 bytes, as far as is known
class sead::OrthoCamera : public sead::LookAtCamera
{
public:
    OrthoCamera(sead::OrthoProjection* projection); // 0022522C

};
