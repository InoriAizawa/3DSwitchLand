#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class Decompressor; }
namespace sead { class DirectResource; }
namespace sead { class ResourceFactory; }
namespace sead { class ResourceLoadArg; }

// Makes the resources of a kind of file. All of the game's make resources whose file is used in memory as it is, with the functions of sead::DirectResourceFactoryBase, a class between that has no table of its own here.
// 0x2c bytes, as far as is known
class sead::ResourceFactory : public sead::IDisposer
{
public:
    ~ResourceFactory(); // 00205404
    virtual sead::DirectResource* tryCreate(const sead::ResourceLoadArg& arg); // 002E372C v08
    virtual sead::DirectResource* tryCreateWithDecomp(const sead::ResourceLoadArg& arg, sead::Decompressor* decompressor); // 002E3644 v0C
    virtual s32 vf10() { return 0; } // pure in the game, v10

    sead::ListNode mListNode; // 10
    u8 unk18[0x8];
    sead::BufferedSafeString mExtension; // 20
};
