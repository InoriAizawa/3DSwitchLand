#pragma once

#include "Types.hpp"

enum PhotoWriteState : u8
{
    cPhotoWriteState_None = 0,
    cPhotoWriteState_Success = 1,
    cPhotoWriteState_NoCard = 2,
    cPhotoWriteState_Failure = 3,
    cPhotoWriteState_Writing = 4,
};
