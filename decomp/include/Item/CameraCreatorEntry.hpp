#pragma once


namespace al { class CameraCreatorEntry; }

// 0x8 bytes, as far as is known
class al::CameraCreatorEntry
{
public:
    const char* mClassName; // 0
    void* mCreator; // 4
};
