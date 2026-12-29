#include "Library/Sead/PrimitiveVertex.hpp"

#include "Library/Eft/EditorCamera.hpp"

sead::PrimitiveVertex::PrimitiveVertex()
{
    mColorRate.r = cColorElementMin;
    mColorRate.g = cColorElementMin;
    mColorRate.b = cColorElementMin;
    mColorRate.a = cColorElementMax;
}
