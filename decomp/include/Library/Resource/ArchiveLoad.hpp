#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0028C2F0;
struct S_0028C2F0_;
namespace sead { class ArchiveRes; }

// 0x8 bytes, as far as is known
struct S_0028C2F0_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0028C2F0
{
    s32 unk0; // 0
    const char* unk4; // 4
};

namespace al { sead::ArchiveRes* loadArchive(const sead::SafeString& path); } // 0028C29C
