#include "Library/Crt/CppInitialize.hpp"

#include "Raw.hpp"
#include "Types.hpp"

extern const s32 data_003A0DDC[];
extern const s32 data_003A177C[];

// The end of _ll_ufrom_f for numbers that don't fit: all bits set, or 0 for a negative one.
u64 _ll_ufrom_f_saturate(s32 value)
{
    s32 half = ~(value >> 0x1F);
    return join(half, half);
}

// Runs the functions that construct the static objects: a table of offsets, each from its own place, from 003A0DDC to 003A177C.
void __cpp_initialize__aeabi_()
{
    // Each entry says how far its function is from the entry itself.
    for (const s32* entry = data_003A0DDC; entry != data_003A177C; ++entry) ((void (*)())((s32)entry + *entry))();
}
