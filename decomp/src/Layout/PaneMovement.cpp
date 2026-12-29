#include "Layout/PaneMovement.hpp"

#include "Layout/PhotoLayout.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"

void PaneMovement::shake()
{

}

void PaneMovement::init(const al::ByamlIter& iter)
{

}

void PaneMovement::reset()
{

}

void PaneMovement::applyAccel(const sead::Vector3f& accel)
{

}

PaneMovement::PaneMovement(const char* name, PhotoLayout* layout)
{
    mLayout = layout;
}
