#pragma once


namespace al { class AnimResource; }

// 0x8 bytes, as far as is known
class al::AnimResource
{
public:
    AnimResource(); // 001BD0D4

    const char* mName; // 0
    void* mResource; // 4
};
