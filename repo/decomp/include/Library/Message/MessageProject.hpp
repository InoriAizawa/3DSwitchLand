#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class LmsBinary;
namespace al { class MessageAttribute; }
namespace al { class MessageProject; }
namespace al { class MessageStyle; }

// The colors, styles and attributes that all message files use.
// 0x24 bytes
class al::MessageProject
{
public:
    virtual void vf00() {}
    MessageProject(); // 001D10F8
    void load(); // 001D106C
    bool init(void* data, sead::Heap* heap); // 002DD764
    const char* getTagGroupName(s32 group); // 00244A1C
    const char* getTagName(s32 group, s32 tag); // 00244B68

    LmsBinary* mBinary; // 4
    s32 mColorNum; // 8
    u32* mColors; // C
    s32 mStyleNum; // 10
    al::MessageStyle* mStyles; // 14
    s32 mAttributeNum; // 18
    al::MessageAttribute* mAttributes; // 1C
    s32 mContentNum; // 20
};
