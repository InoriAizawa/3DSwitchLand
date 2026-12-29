static sead::RomSoundArchiveImpl* makeRomSoundArchive(sead::Heap* heap)
{
    enum { cType_Rom = 0 };

    void* memory = newFromHeap(sizeof(sead::RomSoundArchiveImpl), heap, 32);
    if (memory == NULL) return NULL;
    // Its second parent is this class with some functions of its own.
    new ((u8*)memory + sizeof(sead::SoundArchive)) nw::snd::RomSoundArchive();
    sead::RomSoundArchiveImpl* archive = new (memory) sead::RomSoundArchiveImpl;
    archive->mType = cType_Rom;
    archive->mHeap = heap;
    archive->mInfoBlockBuffer = NULL;
    archive->mStringBlockBuffer = NULL;
    archive->mIsStringBlockNeeded = false;
    return archive;
}

void sead::AudioDataMgr::loadFromRom(const sead::SafeString& path, sead::Heap* heap, bool isStringBlockNeeded)
{
    mSoundArchive = makeRomSoundArchive(heap);
    sead::DynamicCast<sead::RomSoundArchiveImpl>(mSoundArchive)->mIsStringBlockNeeded = isStringBlockNeeded;
    mSoundArchive->open(path.cstr());

    const u32 size = getRequiredMemorySize(getSoundArchive());
    mBuffer = allocFromHeap(size, heap, 32);
    initialize(getSoundArchive(), mBuffer, size);
    mIsInitialized = true;
}
