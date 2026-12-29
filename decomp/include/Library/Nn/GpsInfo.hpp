#pragma once

#include "Library/Nn/JpegDecodeMcuRgb888.hpp"
#include "Types.hpp"

namespace nn { namespace jpeg { class GpsInfo; } }

// 0x100 bytes, as far as is known
class nn::jpeg::GpsInfo
{
public:
    bool mHasVersion; // 0
    bool mHasLatitude; // 1
    bool mHasLongitude; // 2
    bool mHasAltitudeRef; // 3
    bool mHasAltitude; // 4
    bool mHasTimeStamp; // 5
    bool mHasDop; // 6
    bool mHasSpeed; // 7
    bool mHasTrack; // 8
    bool mHasImageDirection; // 9
    bool mHasDestLatitude; // A
    bool mHasDestLongitude; // B
    bool mHasDestBearing; // C
    bool mHasDestDistance; // D
    bool mHasDifferential; // E
    u8 mAltitudeRef; // F
    u8 mVersion[4]; // 10
    char mLatitudeRef[2]; // 14
    char mLongitudeRef[2]; // 16
    char mStatus[2]; // 18
    char mMeasureMode[2]; // 1A
    char mSpeedRef[2]; // 1C
    char mTrackRef[2]; // 1E
    char mImageDirectionRef[2]; // 20
    char mDestLatitudeRef[2]; // 22
    char mDestLongitudeRef[2]; // 24
    char mDestBearingRef[2]; // 26
    char mDestDistanceRef[2]; // 28
    u16 mDifferential; // 2A
    nn::jpeg::Rational mLatitude[3]; // 2C
    nn::jpeg::Rational mLongitude[3]; // 44
    nn::jpeg::Rational mAltitude; // 5C
    nn::jpeg::Rational mTimeStamp[3]; // 64
    const char* mSatellites; // 7C
    nn::jpeg::Rational mDop; // 80
    nn::jpeg::Rational mSpeed; // 88
    nn::jpeg::Rational mTrack; // 90
    nn::jpeg::Rational mImageDirection; // 98
    const char* mMapDatum; // A0
    nn::jpeg::Rational mDestLatitude[3]; // A4
    nn::jpeg::Rational mDestLongitude[3]; // BC
    nn::jpeg::Rational mDestBearing; // D4
    nn::jpeg::Rational mDestDistance; // DC
    void* mProcessingMethod; // E4
    u32 mProcessingMethodSize; // E8
    void* mAreaInformation; // EC
    u32 mAreaInformationSize; // F0
    char mDateStamp[11]; // F4
    u8 unkFF[0x1];
};
