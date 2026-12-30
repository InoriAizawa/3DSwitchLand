#include "Library/Nw/TextureMapperCommands.hpp"

#include "Library/Nw/GfxTextureMapperCommands.hpp"
#include "Library/Nw/ResTextureSampler.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The commands of the mapper to which the sampler belongs, and how many bytes they are.
void nw::gfx::getTextureMapperCommands(nw::gfx::TextureMapperCommands* outCommands, nw::gfx::ResTextureSampler** sampler)
{
    nw::gfx::ResTextureSampler* sampler2 = *sampler;
    s32 mapperOffset = sampler2->mMapperOffset;
    s32 mapper = (s32)(mapperOffset == 0 ? NULL : (u8*)sampler2 + mapperOffset + 0x4);
    s32 size = field<s32>(mapper, 0x48);
    outCommands->mCommands = (u32*)(mapper + 16);
    outCommands->mSize = size;
}
