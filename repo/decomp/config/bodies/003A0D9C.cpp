extern const s32 data_003A0DDC[];
extern const s32 data_003A177C[];

void __cpp_initialize__aeabi_()
{
    // Each entry says how far its function is from the entry itself.
    for (const s32* entry = data_003A0DDC; entry != data_003A177C; ++entry) ((void (*)())((s32)entry + *entry))();
}
