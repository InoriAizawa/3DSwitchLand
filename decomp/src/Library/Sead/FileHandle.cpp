#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileHandle.hpp"
#include "Types.hpp"

sead::FileHandle::~FileHandle()
{
    sead::FileDevice* device = mDevice;
    if (device && device->mPermission && device->isMatchDevice_(this) && device->doClose_(this)) mDevice = NULL;
}
