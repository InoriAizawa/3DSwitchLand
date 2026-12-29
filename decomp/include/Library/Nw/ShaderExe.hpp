#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ShaderExe; } }

// One program of a shader binary (a DVLE).
// 0x40 bytes, as far as is known
class nw::gfx::ShaderExe
{
public:
    u8 unk0[0x6];
    bool mIsGeometryShader; // 6
    u8 unk7[0x1];
    s32 mMainAddress; // 8
    u8 unkC[0x6];
    u16 mOutRegisterMask; // 12
    u8 mGeometryMode; // 14
    u8 unk15[0x3];
    s32 mConstantsOffset; // 18
    s32 mConstantNum; // 1C
    u8 unk20[0x8];
    s32 mOutAttributesOffset; // 28
    s32 mOutAttributeNum; // 2C
    s32 mSymbolsOffset; // 30
    s32 mSymbolNum; // 34
    s32 mSymbolNamesOffset; // 38
    u8 unk3C[0x4];
};
