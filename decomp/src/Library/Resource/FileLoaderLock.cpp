#include "Library/Resource/FileLoaderLock.hpp"

#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"

al::FileLoaderLock::~FileLoaderLock()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mFileLoader->mCriticalSection.unlock();
}

al::FileLoaderLock::FileLoaderLock()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mFileLoader->mCriticalSection.lock();
}
