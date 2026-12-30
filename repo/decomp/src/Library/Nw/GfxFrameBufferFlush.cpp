#include "Library/Nw/GfxFrameBufferFlush.hpp"

#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Types.hpp"

extern u8 data_003B2A98[];

void nw::gfx::sendFrameBufferFlush()
{
    nngxAddCmdlist((void*)data_003B2A98, 16, true);
}
