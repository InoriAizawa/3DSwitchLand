#pragma once

#include "Library/Resource/FileLoadEntry.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"

namespace al { class ArchiveEntry; }
namespace sead { class ArchiveRes; }
namespace sead { class FileDevice; }
namespace sead { class Resource; }

// 0xbc bytes, as far as is known
class al::ArchiveEntry : public al::FileLoadEntry
{
public:
    ArchiveEntry(); // 00105354
    virtual void load(); // 001BF704 v00
    void request(const sead::SafeString& path, sead::Heap* heap, sead::FileDevice* device); // 00288CF0
    void clear(); // 001BF804
    sead::ArchiveRes* getResource(); // 00289E0C

    sead::ResourceLoadArg mLoadArg; // 8C
    sead::Resource* mResource; // B8
};
