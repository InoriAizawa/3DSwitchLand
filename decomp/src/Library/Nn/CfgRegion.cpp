#include "Library/Nn/CfgRegion.hpp"

#include "Library/Nn/CfgCommands.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u8 nn::cfg::getRegion()
{
    s32 region[1];
    field<s32>(region, 0x0) = 0;
    nn::cfg::ipcGetRegion((u8*)region);
    return field<u8>(region, 0x0);
}
