#include "Library/Model/EmptyResAnim.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// An animation without members, for the player's animation object to start with.
nw::anim::ResAnim* al::createEmptyResAnim(nw::os::IAllocator* allocator, const char* targetAnimGroupName)
{
    s32 resAnim = vcall<s32>(allocator, 0x8, 0x44, 4);
    field<s32>(resAnim, 0x4) = 0x7000000;
    field<s32>(resAnim, 0x0) = 0x54414441;
    field<s32>(resAnim, 0x8) = 0x24E554 - (resAnim + 8);
    if (targetAnimGroupName) {
        field<s32>(resAnim, 0xC) = (s32)&targetAnimGroupName[resAnim * -1 - 12];
    } else {
        field<s32>(resAnim, 0xC) = 0;
    }
    field<u8>(resAnim, 0x10) = 0;
    field<f32>(resAnim, 0x14) = 1.0f;
    field<s32>(resAnim, 0x18) = 0;
    if (resAnim + 0x28 != 0) {
        field<s32>(resAnim, 0x1C) = resAnim - (resAnim + 0x1C) + 0x28;
    } else {
        field<s32>(resAnim, 0x1C) = 0;
    }
    field<s32>(resAnim, 0x20) = 0;
    if (resAnim + 0x28 != 0) {
        field<s32>(resAnim, 0x24) = resAnim - (resAnim + 0x24) + 0x28;
    } else {
        field<s32>(resAnim, 0x24) = 0;
    }
    field<s32>(resAnim, 0x28) = 0x54434944;
    field<s32>(resAnim, 0x2C) = 0x1C;
    field<s32>(resAnim, 0x30) = 0;
    field<s32>(resAnim, 0x34) = -1;
    field<u16>(resAnim, 0x38) = 0;
    field<u16>(resAnim, 0x3A) = 0;
    field<s32>(resAnim, 0x3C) = 0;
    field<s32>(resAnim, 0x40) = 0;
    return (nw::anim::ResAnim*)resAnim;
}
