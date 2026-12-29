#include "Library/Math/FmodF.hpp"

#include "Library/Crt/MathF.hpp"
#include "Library/Nw/SequenceSoundPlayerUpdate.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 fmodF(f32 x, f32 y)
{
    s32 v = 0x7F800000 - (bits(x) & 0x7FFFFFFF);
    if ((s32)((u32)v >> 0x1F) == 0) {
        s32 v2 = 0x7F800000 - (bits(y) & 0x7FFFFFFF);
        if ((s32)((u32)v2 >> 0x1F) == 0 && ((s32)(s32)0xFF000000 == bits(x) << 1 || bits(y) << 1 == 0)) {
            setErrno(1);
            return 0.0f / 0.0f;
        }
    }
    f32 x6 = flt(_frem(bits(x), bits(y)));
    if ((u8)~((u32)bits(x6) >> 0x17) == 0) return x6;
    if ((bits(x) & (s32)0x80000000) == (bits(x6) & (s32)0x80000000)) return x6;
    return x6 - flt(bits(x6) & (s32)0x80000000 | bits(y) & 0x7FFFFFFF);
}
