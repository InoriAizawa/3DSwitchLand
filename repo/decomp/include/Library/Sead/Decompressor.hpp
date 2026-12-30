#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class Decompressor; }
namespace sead { class Resource; }
namespace sead { class ResourceLoadArg; }

// 0x2c bytes, as far as is known
class sead::Decompressor : public sead::IDisposer
{
public:
    ~Decompressor(); // 002DA6D8
    virtual u8* tryDecompFromDevice(const sead::ResourceLoadArg& loadArg, sead::Resource* resource, u32* outSize, u32* outAllocSize, bool* outAllocated) = 0; // v08

    sead::ListNode mListNode; // 10
    sead::Decompressor* mListData; // 18
    sead::ListImpl* mList; // 1C
    sead::BufferedSafeString mExtension; // 20
};
