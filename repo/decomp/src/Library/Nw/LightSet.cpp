#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/LightSet.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::LightSet::~LightSet()
{
    mFixedLightsEnd = mFixedLightsBegin;
    nw::os::IAllocator* fixedLightsAllocator = mFixedLightsAllocator;
    if (fixedLightsAllocator) {
        void* fixedLightsBegin = mFixedLightsBegin;
        if (fixedLightsBegin) vcall<void>(fixedLightsAllocator, 0xC, (s32)fixedLightsBegin);
    }
    mLightsEnd = mLightsBegin;
    nw::os::IAllocator* lightsAllocator = mLightsAllocator;
    if (lightsAllocator) {
        void* lightsBegin = mLightsBegin;
        if (lightsBegin) vcall<void>(lightsAllocator, 0xC, (s32)lightsBegin);
    }
}
