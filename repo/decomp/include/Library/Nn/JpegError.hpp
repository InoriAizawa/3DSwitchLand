#pragma once

#include "Types.hpp"

enum JpegError : s8
{
    cJpegError_Internal = -127,
    cJpegError_QuantTableCutOff = -96,
    cJpegError_PictureCutOff = -91,
    cJpegError_SegmentCutOff = -90,
    cJpegError_NoHuffmanTable = -70,
    cJpegError_NoQuantTable = -69,
    cJpegError_NoFrame = -68,
    cJpegError_NoScan = -67,
    cJpegError_BrokenRestartInterval = -66,
    cJpegError_BrokenQuantTable = -65,
    cJpegError_BrokenScan = -64,
    cJpegError_BrokenHuffmanTable = -63,
    cJpegError_UnsupportedSampling = -62,
    cJpegError_BrokenFrame = -61,
    cJpegError_NoJpeg = -60,
    cJpegError_MissingPart = -50,
    cJpegError_BrokenMpf = -32,
    cJpegError_NoThumbnail = -31,
    cJpegError_BrokenExif = -30,
    cJpegError_WrongSize = -21,
    cJpegError_PictureTooLarge = -20,
    cJpegError_BrokenBlock = -10,
    cJpegError_OutputFull = -9,
    cJpegError_NoPictureLeft = -8,
    cJpegError_InvalidMpType = -7,
    cJpegError_InvalidPictureNum = -6,
    cJpegError_MpfTooLarge = -5,
    cJpegError_Misaligned = -3,
    cJpegError_InvalidArgument = -2,
    cJpegError_None = 0,
};
