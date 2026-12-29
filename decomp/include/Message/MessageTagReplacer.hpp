#pragma once

#include "Library/Message/MessageTagReplacerNoIcon.hpp"
#include "Types.hpp"

namespace al { class MessageTag; }

// Puts the text in the place of a message's tags; each function returns how many characters it wrote.
// 0x4 bytes, as far as is known
class MessageTagReplacer : public al::MessageTagReplacerNoIcon
{
public:
    virtual s32 replacePlayerIcon(const char16* out, al::MessageTag* tag, s32* args); // 0032ED60 v00
    s32 replace(const char16* out, const char16* text); // 002443A0
    s32 replaceArgs(const char16* out, const char16* text, s32* args); // 00335B5C

};
