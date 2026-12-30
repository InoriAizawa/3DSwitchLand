#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "System/Heap.hpp"
#include "System/HiddenMiiReaderDestructor.hpp"

void al::MiiSystem::createParts()
{
    mIconDrawer = new MiiIconDrawer();
    mHiddenMiiReader = new HiddenMiiReader();
    mTextureHolder = new MiiTextureHolder();
    mHiddenMiiReader->open();
    mIsPartsCreated = true;
}
