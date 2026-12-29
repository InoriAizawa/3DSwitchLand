sead::MemorySoundArchive::~MemorySoundArchive()
{
    nw::snd::MemorySoundArchive& archive = *this;
    if (((nw::snd::SoundArchive*)&archive)->isAvailable()) archive.finalize();
}
