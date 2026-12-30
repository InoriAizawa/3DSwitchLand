#include "Library/Nw/IMaterialActivator.hpp"
#include "Library/Nw/MaterialActivator.hpp"

nw::gfx::MaterialActivator::~MaterialActivator()
{
    ((nw::gfx::IMaterialActivator*)this)->finalize();
}
