#pragma once

#include "Types.hpp"

enum TextureMappingMethod
{
    cTextureMappingMethod_Uv = 0,
    cTextureMappingMethod_CameraCube = 1,
    cTextureMappingMethod_CameraSphere = 2,
    cTextureMappingMethod_Projection = 3,
    cTextureMappingMethod_Shadow = 4,
    cTextureMappingMethod_ShadowCube = 5,
};
