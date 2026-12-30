#include "Library/Eft/PtclInstance.hpp"

#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterComplexCalc.hpp"

nw::eft::PtclInstance::PtclInstance()
{
    mColor.r = cColorElementMin;
    mColor.g = cColorElementMin;
    mColor.b = cColorElementMin;
    mColor.a = cColorElementMax;
}
