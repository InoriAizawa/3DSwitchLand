#pragma once

#include "Types.hpp"

enum JpegMpType
{
    cJpegMpType_Undefined = 0,
    cJpegMpType_LargeThumbnailVga = 65537,
    cJpegMpType_LargeThumbnailFullHd = 65538,
    cJpegMpType_Panorama = 131073,
    cJpegMpType_Disparity = 131074,
    cJpegMpType_MultiAngle = 131075,
    cJpegMpType_BaselinePrimary = 196608,
};
