#pragma once

#include "Types.hpp"

enum BlendOperationType
{
    cBlendOperationType_Bool = 0,
    cBlendOperationType_Int = 1,
    cBlendOperationType_Float = 2,
    cBlendOperationType_RgbaColor = 3,
    cBlendOperationType_Transform = 4,
    cBlendOperationType_Vector2 = 5,
    cBlendOperationType_Vector3 = 6,
    cBlendOperationType_Texture = 7,
    cBlendOperationType_TransformStandard = 8,
    cBlendOperationType_TransformSlerp = 9,
    cBlendOperationType_TransformAccurateScale = 10,
    cBlendOperationType_TransformAccurateScaleSlerp = 11,
};
