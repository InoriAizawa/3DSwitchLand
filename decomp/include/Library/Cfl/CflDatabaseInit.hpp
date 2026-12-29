#pragma once

#include "Types.hpp"

struct S_0010EFD8;
struct S_0010EFD8_;
struct S_0010F234;
namespace cfl { class Coordinate; }
namespace cfl { class FileAccessor; }
namespace cfl { class ResourcePart; }

// 0x8 bytes, as far as is known
struct S_0010F234
{
    u16 unk0; // 0
    u8 unk2[0x6];
};

// 0x4 bytes, as far as is known
struct S_0010EFD8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010EFD8_
{
    s32 unk0; // 0
};

namespace cfl { void initDatabase(void** work, s32* workSize); } // 0010EFD8
namespace cfl { cfl::FileAccessor* createFileAccessor(void** work, s32* workSize, const char* path, s32* table); } // 0010F1F0
namespace cfl { cfl::Coordinate* resetCoordinate(); } // 0010F220
namespace cfl { cfl::ResourcePart* clearResourceInfo(); } // 0010F234
namespace cfl { void initResourceFile(void** work, s32* workSize); } // 0010F290
