#include "Library/Sead/FileDevice.hpp"
#include "Types.hpp"

s32 sead::FileDevice::getLastRawError()
{
    return doGetLastRawError_();
}
