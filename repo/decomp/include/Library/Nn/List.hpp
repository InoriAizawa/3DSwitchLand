#pragma once

#include "Types.hpp"

namespace nn { namespace fnd { class List; } }

// A list whose links lie in its members, mNodeOffset bytes in.
// 0xc bytes, as far as is known
class nn::fnd::List
{
public:
    void initialize(u16 nodeOffset); // 001F3740
    void* getNext(void* object); // 0023BEE0
    void append(void* object); // 001F3554
    void remove(void* object); // 001F35BC

    void* mHead; // 0
    void* mTail; // 4
    u16 mCount; // 8
    u16 mNodeOffset; // A
};
