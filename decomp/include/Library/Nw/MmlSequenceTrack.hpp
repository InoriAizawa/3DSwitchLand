#pragma once

#include "Library/Nw/SequenceTrack.hpp"
#include "Types.hpp"

struct S_002147CC_;
struct S_002147CC_0;
struct S_002147CC__0;
namespace nw { namespace snd { namespace internal { namespace driver { class MmlParser; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrack; } } } }

// 0x4 bytes, as far as is known
struct S_002147CC_
{
    S_002147CC__0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002147CC_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002147CC__0
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
};

// 0xcc bytes, as far as is known
class nw::snd::internal::driver::MmlSequenceTrack : public nw::snd::internal::driver::SequenceTrack
{
public:
    MmlSequenceTrack(); // 002C430C
    ~MmlSequenceTrack(); // 002C31C8
    virtual bool parse(bool isNoteOn); // 003412BC v08

    nw::snd::internal::driver::MmlParser* mMmlParser; // C8
};
