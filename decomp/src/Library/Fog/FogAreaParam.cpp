#include "Library/Fog/FogAreaParam.hpp"


al::FogAreaParam::FogAreaParam()
{
    mParam.mColor.r = 1.0f;
    mParam.mColor.g = 1.0f;
    mParam.mColor.b = 1.0f;
    mParam.mColor.a = 1.0f;
    mParam.mColor.clamp();
    mParam.mDensity = 0.0f;
    mParam.mMinDepth = 30000.0f;
    mParam.mMaxDepth = 0.0f;
    mParam.mInterpoleFrame = 0;
}
