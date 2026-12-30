al::Resource::Resource(const sead::SafeString& path)
    : mPath(path)
{
    mArchive = NULL;
    mDevice = NULL;
    mHeap = sead::Heap::getCurrent();
    mGraphicsFile = NULL;
    mMemoryArea = 0x10000;
    mGraphicsInfoIter = NULL;
    mArchive = (sead::NarcArchiveRes*)al::loadArchive(path);
    mDevice = new sead::ArchiveFileDevice(mArchive);
}
