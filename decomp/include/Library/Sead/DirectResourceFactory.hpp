#pragma once

#include "Library/Sead/ResourceFactory.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class DirectResource; }
namespace sead { class DirectResourceFactory; }

// 0x2c bytes, as far as is known
class sead::DirectResourceFactory : public sead::ResourceFactory
{
public:
    DirectResourceFactory();
    ~DirectResourceFactory(); // 0039A998
    virtual sead::DirectResource* newResource(sead::Heap* heap, s32 alignment); // 0039A968 v14
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

};
