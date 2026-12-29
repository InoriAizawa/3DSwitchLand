#include "Layout/PaneMovementSoundCurveLoad.hpp"

#include "Layout/PaneMovementSoundCurve.hpp"
#include "Library/Nn/NngxCmdlist.hpp"

void PaneMovementSoundCurve::load(const al::ByamlIter& iter)
{
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mInMin, "InMin");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mInMax, "InMax");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mOutMin, "OutMin");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mOutMax, "OutMax");
}
