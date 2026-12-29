#pragma once

#include "Library/Sead/ResourceFactory.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class DirectResource; }
namespace sead { class NarcArchiveResFactory; }

// Makes the archives (NARC files) that the resource manager loads.
// 0x2c bytes, as far as is known
class sead::NarcArchiveResFactory : public sead::ResourceFactory
{
public:
    NarcArchiveResFactory();
    ~NarcArchiveResFactory(); // 00205400
    virtual sead::DirectResource* newResource(sead::Heap* heap, s32 alignment); // 0039A938 v14
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

};
