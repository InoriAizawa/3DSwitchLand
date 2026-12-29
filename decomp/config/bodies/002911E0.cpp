void al::createHeap(sead::Heap** out, u32 size, const char* name, sead::Heap* parent, bool isLockEnabled, s32 direction)
{
    *out = sead::FrameHeap::create(size, name, parent, direction, isLockEnabled);
    field<s32>(*out, 0x6C) &= ~4;
}
