#pragma once


namespace al { class AreaObjCreatorEntry; }

// 0x8 bytes, as far as is known
class al::AreaObjCreatorEntry
{
public:
    const char* mName; // 0
    void* mCreator; // 4
};
