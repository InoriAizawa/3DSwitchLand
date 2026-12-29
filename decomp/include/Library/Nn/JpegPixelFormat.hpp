#pragma once

#include "Types.hpp"

enum JpegPixelFormat : u8
{
    cJpegPixelFormat_Yuyv422 = 0,
    cJpegPixelFormat_Rgb565 = 1,
    cJpegPixelFormat_Rgb565Block8 = 2,
    cJpegPixelFormat_Rgb888 = 3,
    cJpegPixelFormat_Bgr888Block8 = 4,
    cJpegPixelFormat_Rgba8888 = 5,
    cJpegPixelFormat_Abgr8888Block8 = 6,
    cJpegPixelFormat_Bgr888 = 7,
    cJpegPixelFormat_Abgr8888 = 8,
};
