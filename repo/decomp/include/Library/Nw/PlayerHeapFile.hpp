#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class PlayerHeapFile; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::PlayerHeapFile
{
public:
    s32 mFileId; // 0
    void* mAddress; // 4
};
