#include "System/PhotoHeaderReader.hpp"
#include "Types.hpp"

extern bool sIsPhotoHeaderFileMaxSizeSet;

void PhotoHeaderReader::setMaxFileSize(u32 size)
{
    sPhotoHeaderFileMaxSize = size;
    sIsPhotoHeaderFileMaxSizeSet = true;
}
