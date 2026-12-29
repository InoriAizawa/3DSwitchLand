#pragma once

#include "Library/Sead/ResourceFactory.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class GraphicsFileResourceFactory; } }
namespace sead { class DirectResource; }

// 0x2c bytes, as far as is known
class nw::eft::GraphicsFileResourceFactory : public sead::ResourceFactory
{
public:
    GraphicsFileResourceFactory();
    ~GraphicsFileResourceFactory(); // 0039A9CC
    virtual sead::DirectResource* newResource(sead::Heap* heap, s32 alignment); // 0039A99C v14
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

};
