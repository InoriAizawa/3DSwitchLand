#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageSetTextSize.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D9484[];

al::MessageHolder::MessageHolder()
{
    void* p = operator new(0xC);
    if (p) {
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x8) = 0;
        field<s32>(p, 0x0) = (s32)data_003D9484;
    }
    mMessageSet = (al::MessageSet*)p;
}
