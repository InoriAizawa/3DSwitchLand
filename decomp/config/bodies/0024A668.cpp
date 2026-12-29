void sead::sleepThread(s64 ticks)
{
    s32 a1 = (s32)(ticks >> 32);
    s32 v = (s32)((join(0, 0x3B9ACA00) / join(0xFFB0FF0, 0xFFB0FF0 >> 0x1F)) >> 32);
    s32 v2 = (s32)(join(0, 0x3B9ACA00) / join(0xFFB0FF0, 0xFFB0FF0 >> 0x1F));
    s32 v3 = (s32)(((s64)((u64)(u32)ticks * (u32)v2)) >> 32);
    s32 v4 = (s32)((s64)((u64)(u32)a1 * (u32)v2));
    s32 v5 = (s32)((s64)((u64)(u32)v * (u32)ticks));
    nn::os::sleep(v4 + v5 + v3, a1 * 0 + ((a1 >> 0x1F) * (s32)v2 + (s32)(((s64)((u64)(u32)a1 * (u32)v2)) >> 32)) + (v * 0 + ((v >> 0x1F) * (s32)ticks + (s32)(((s64)((u64)(u32)v * (u32)ticks)) >> 32))) + ((u32)(v4 + v5) < (u32)v5) + ((s32)((s64)a1 * v) + ((u32)(v3) < (u32)v3)) + ((u32)(v4 + v5 + v3) < (u32)v3));
}
