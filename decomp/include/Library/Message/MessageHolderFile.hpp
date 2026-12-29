#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace al { class MessageHolder; }
namespace al { class MessageSet; }

// 0x8 bytes
class al::MessageHolder
{
public:
    virtual void vf00() {}
    MessageHolder(); // 001C718C
    const char16* getText(const char* label); // 00266DD4
    s32 getTextLength(const char* label); // 0024319C
    s32 getTextSize(const char* label); // 0036E47C
    void init(const char* archivePath, const char* name); // 001C7124

    al::MessageSet* mMessageSet; // 4
};
