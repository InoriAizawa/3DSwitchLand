nn::fnd::ExpHeap::~ExpHeap()
{
    field<s32>(this, 0x0) = (s32)data_003D7E98; // the parent's table
    finalizeHead();
    ((nn::fnd::HeapBase*)this)->~HeapBase();
}
