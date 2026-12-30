#pragma once

#include "Library/Nw/SequenceArgType.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MmlParser; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrack; } } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::driver::MmlParser
{
public:
    virtual void processCommand(nw::snd::internal::driver::SequenceTrack* track, s32 command, s32 arg1, s32 arg2); // 003409F4 v00
    virtual void processNoteOn(nw::snd::internal::driver::SequenceTrack* track, s32 key, s32 velocity, s32 length, bool isTie); // 00341294 v04
    s32 readArg(u8** address, nw::snd::internal::driver::SequenceSoundPlayer* player, nw::snd::internal::driver::SequenceTrack* track, SequenceArgType argType); // 002147CC

};
