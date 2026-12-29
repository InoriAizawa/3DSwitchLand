PhotoDatabase::~PhotoDatabase()
{
    PhotoKey* begin = mKeys.mBegin;
    if (begin) {
        nn::fnd::IAllocator* allocator = rp::getPhotoAllocator()->mAllocator;
        vcall<void>(allocator, 0x4, (s32)begin);
        mKeys.mEnd = NULL;
        mKeys.mBegin = NULL;
        mKeys.mCapacity = 0;
    }
    field<s32>(this, 0x0) = (s32)data_003DAE98; // the table of its parent, which has no other trace in the game
}
