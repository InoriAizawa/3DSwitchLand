#pragma once

#include "Types.hpp"

enum PhotoError : u8
{
    cPhotoError_None = 0,
    cPhotoError_NotDone = 1,
    cPhotoError_InvalidParam = 2,
    cPhotoError_TableFull = 3,
    cPhotoError_NoNumberLeft = 4,
    cPhotoError_Failure = 5,
    cPhotoError_Broken = 6,
    cPhotoError_TooLarge = 7,
    cPhotoError_NoCard = 8,
    cPhotoError_WriteProtected = 9,
    cPhotoError_NoSpace = 10,
    cPhotoError_Canceled = 11,
    cPhotoError_ReadOnly = 13,
    cPhotoError_NotMounted = 14,
};
