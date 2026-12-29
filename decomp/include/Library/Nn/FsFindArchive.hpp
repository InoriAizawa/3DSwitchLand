#pragma once

#include "Types.hpp"

struct S_003F71B0;
namespace nn { namespace fs { class ArchiveEntry; } }

namespace nn { namespace fs { void emulateLatency(bool isRead); } } // 0023D858
namespace nn { namespace fs { void* findArchive(const char16* path); } } // 0023D8E8

extern nn::fs::ArchiveEntry sArchiveEntries[32];
extern S_003F71B0* data_003F71B0;
extern S_003F71B0* data_003F71C0;
