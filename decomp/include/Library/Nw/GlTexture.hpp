#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace ut { class BinaryFileHeader; } }

namespace nw { namespace ut { bool isValidBinaryFile(nw::ut::BinaryFileHeader* header, u32 signature, u32 version, u16 minBlockNum); } } // 0022D924
void glTexParameteri(s32 target, s32 name, s32 value); // 0022D9A4
void glTexParameterf(s32 target, s32 name, f32 value); // 0022D9B8
void glTexImage2D(s32 target, s32 level, s32 internalFormat, s32 width, s32 height, s32 border, s32 format, s32 type, void* data); // 0022D9D0
