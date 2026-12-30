#pragma once

#include "Types.hpp"

namespace nn { namespace cec { class MessageExHeader; } }

// 0xc bytes, as far as is known
class nn::cec::MessageExHeader
{
public:
    s32 mType; // 0
    s32 mSize; // 4
    void* mData; // 8
};
