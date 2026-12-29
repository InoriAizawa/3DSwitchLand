u64 sead::Endian::swapU64(u64 value)
{
    return join(rev((s32)(value >> 32)), rev((s32)value));
}
