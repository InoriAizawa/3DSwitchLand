#pragma once

#include "Types.hpp"

enum ExifType : u8
{
    cExifType_Byte = 1,
    cExifType_Ascii = 2,
    cExifType_Short = 3,
    cExifType_Long = 4,
    cExifType_Rational = 5,
    cExifType_Undefined = 7,
    cExifType_SLong = 9,
    cExifType_SRational = 10,
};
