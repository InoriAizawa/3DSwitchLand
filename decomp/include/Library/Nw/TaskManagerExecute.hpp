#pragma once

#include "Library/Nn/DspComponent.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

struct S_002BEA54_24_0;
namespace nw { namespace snd { namespace internal { class Task; } } }

// 0xc bytes, as far as is known
struct S_002BEA54_24_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
class nw::snd::internal::Task
{
public:
    Task(); // 0022A2D4
    virtual ~Task(); // 002C16D0 v00
    virtual void execute() {} // v08

    nw::ut::internal::LinkListNode mLink; // 4
    nn::os::LightEvent mFinishedEvent; // C
    u8 mState; // 10
    u8 unk11[0x3];
    u32 mId; // 14
};
