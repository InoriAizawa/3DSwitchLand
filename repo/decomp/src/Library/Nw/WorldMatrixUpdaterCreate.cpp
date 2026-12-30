#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/WorldMatrixUpdater.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D8398[];

nw::gfx::WorldMatrixUpdater* nw::gfx::WorldMatrixUpdater::create(s32 unused, nw::os::IAllocator* allocator)
{
    s32 updater = vcall<s32>(allocator, 0x8, 8, 4);
    if (updater != 0) {
        field<s32>(updater, 0x0) = (s32)data_003D8398;
        field<s32>(updater, 0x4) = (s32)allocator;
    }
    return (nw::gfx::WorldMatrixUpdater*)updater;
}
