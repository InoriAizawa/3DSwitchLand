void sead::FrameHeap::destroy()
{
    C_003DA754* parent = mParent;
    u8* start = mStart;
    this->~FrameHeap();
    if (parent && parent->isFreeable()) parent->free(start);
}
