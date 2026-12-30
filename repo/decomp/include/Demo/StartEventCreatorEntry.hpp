#pragma once


namespace rp { class StartEventCreatorEntry; }

// 0x8 bytes, as far as is known
class rp::StartEventCreatorEntry
{
public:
    const char* mObjectName; // 0
    void* mCreator; // 4
};
