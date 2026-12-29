#include "Library/Crt/FloatToUInt.hpp"

#include "Raw.hpp"
#include "Types.hpp"

u32 __aeabi_f2uiz(s32 bits)
{
    return toUInt(flt(bits));
}
