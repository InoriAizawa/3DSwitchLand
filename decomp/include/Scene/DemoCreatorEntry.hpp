#pragma once


namespace rp { class DemoCreatorEntry; }

// 0x8 bytes, as far as is known
class rp::DemoCreatorEntry
{
public:
    const char* mStageName; // 0
    void* mCreator; // 4
};
