#include "Library/Sead/DirectoryHandle.hpp"
#include "Library/Sead/FileDevice.hpp"

sead::DirectoryHandle::~DirectoryHandle()
{
    sead::FileDevice* device = mDevice;
    if (device) device->tryCloseDirectory(this);
}
