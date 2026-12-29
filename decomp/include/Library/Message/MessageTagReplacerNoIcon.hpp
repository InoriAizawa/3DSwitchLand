#pragma once

#include "Types.hpp"

namespace al { class MessageTag; }
namespace al { class MessageTagReplacerNoIcon; }

// The replacer that puts nothing in the place of the player's icon.
// 0x4 bytes, as far as is known
class al::MessageTagReplacerNoIcon
{
public:
    virtual s32 replacePlayerIcon(const char16* out, al::MessageTag* tag, s32* args); // 00335FD0 v00
    virtual s32 replaceNumber(const char16* out, al::MessageTag* tag, s32* args); // 00335DCC v04
    virtual s32 replaceString(const char16* out, al::MessageTag* tag, s32* args); // 00335F74 v08
    virtual s32 replaceTagLabel(const char16* out, al::MessageTag* tag); // 00335AF4 v0C

};
