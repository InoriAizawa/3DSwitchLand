#include "Library/Nn/GxlowVram.hpp"

#include "Library/Nn/NngxTextureObject.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

u32 nn::gxlow::getVramEndAddress(s32 area)
{
    if (area == 0x20000) {
        nn::gxlow::isVramShared();
        return 0x1F2FFFFF;
    }
    if (area != 0x30000) return 0;
    nn::gxlow::isVramShared();
    return 0x1F5FFFFF;
}

u32 nn::gxlow::getVramStartAddress(s32 area)
{
    s32 imageArea;
    s32 otherArea;
    if (area == 0x20000) {
        if (nn::gxlow::isVramShared()) {
            imageArea = 0x1F180000;
        } else {
            imageArea = 0x1F000000;
        }
        return imageArea;
    }
    if (area != 0x30000) return 0;
    if (!nn::gxlow::isVramShared()) {
        otherArea = 0x1F300000;
    } else {
        otherArea = 0x1F380000;
    }
    return otherArea;
}

void* sead::allocFromCurrentHeap(u32 size, s32 alignment)
{
    sead::Heap* current = sead::Heap::getCurrent();
    if (!current) return current;
    return (void*)vcall<s32>(current, 0x14, size, alignment);
}
