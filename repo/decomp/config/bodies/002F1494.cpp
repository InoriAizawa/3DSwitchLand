void sead::ExpHeap::destroy()
{
    C_003DA754* parent = mParent;
    u8* start = mStart;
    this->~ExpHeap();
    if (parent && parent->isFreeable()) parent->free(start);
}
