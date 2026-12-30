#include "Library/Nw/BufferedMaterialActivator.hpp"

#include "Library/Nw/IMaterialActivator.hpp"

nw::gfx::BufferedMaterialActivator::~BufferedMaterialActivator()
{
    ((nw::gfx::IMaterialActivator*)this)->finalize();
}
