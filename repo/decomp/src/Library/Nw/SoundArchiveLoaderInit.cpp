#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Types.hpp"

nw::snd::internal::SoundArchiveLoader::SoundArchiveLoader()
{
    mSoundArchive = NULL;
    mLoadingCount = 0;
    mIsCanceled = false;
}
