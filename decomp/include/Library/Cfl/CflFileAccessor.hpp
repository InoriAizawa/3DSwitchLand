#pragma once

#include "Types.hpp"

namespace cfl { class FileAccessor; }
namespace cfl { class MemoryFileAccessor; }

namespace cfl { s32 writeFsFile(cfl::FileAccessor* file, void* buffer, s32 size, bool isFlush); } // 00114150
namespace cfl { s32 closeMemoryFile(cfl::MemoryFileAccessor* file); } // 001141B4
