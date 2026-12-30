#include "Library/Nw/UnbufferedMaterialActivator.hpp"

#include "Library/Nw/IMaterialActivator.hpp"

nw::gfx::UnbufferedMaterialActivator::~UnbufferedMaterialActivator()
{
    ((nw::gfx::IMaterialActivator*)this)->finalize();
}
