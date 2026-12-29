#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Types.hpp"

nw::gfx::SceneNode* nw::gfx::SceneBuilder::create(nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator)
{
    return createNode(NULL, NULL, NULL, mResource, allocator, deviceAllocator, true, false);
}
