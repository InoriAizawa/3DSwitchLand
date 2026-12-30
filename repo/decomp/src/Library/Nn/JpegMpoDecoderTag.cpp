#include "Library/Nn/JpegMpoDecoderTag.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegExif.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Raw.hpp"
#include "System/PhotoJpegReader.hpp"
#include "Types.hpp"

extern f32 sStereoScreenWidth;

s32 nn::jpeg::JpegMpoDecoder::getDateTime(const char* dateTime, s32 a2, s32 a3)
{
    if (mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder = mDecoder;
        if (decoder->mError == cJpegError_None) return nn::jpeg::copyDateTime(dateTime, decoder, (s32)dateTime, a3);
    }
    return 0;
}

u32 nn::jpeg::JpegMpoDecoder::getUserDataSize(s32 index)
{
    s32 userData[2];
    if (mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder = mDecoder;
        if (decoder->mError == cJpegError_None && nn::jpeg::JpegDecoder::getUserData((nn::jpeg::TagData*)userData, decoder, index)) return field<s32>(userData, 0x4);
    }
    return 0;
}

const char* PhotoJpegReader::getSoftware()
{
    s32 software[2];
    nn::jpeg::JpegMpoDecoder* decoder = mDecoder;
    if (decoder->mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder2 = decoder->mDecoder;
        if (decoder2->mError == cJpegError_None && nn::jpeg::getSoftware((nn::jpeg::TagData*)software, decoder2)) return (const char*)field<s32>(software, 0x0);
    }
    return NULL;
}

s32 PhotoJpegReader::getUserDataSize()
{
    s32 userData[2];
    nn::jpeg::JpegMpoDecoder* decoder = mDecoder;
    if (decoder->mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder2 = decoder->mDecoder;
        if (decoder2->mError == cJpegError_None && nn::jpeg::JpegDecoder::getUserData((nn::jpeg::TagData*)userData, decoder2, 0)) return field<s32>(userData, 0x4);
    }
    return 0;
}

void* PhotoJpegReader::getUserData()
{
    s32 userData[2];
    nn::jpeg::JpegMpoDecoder* decoder = mDecoder;
    if (decoder->mIsInitialized) {
        nn::jpeg::JpegDecoder* decoder2 = decoder->mDecoder;
        if (decoder2->mError == cJpegError_None && nn::jpeg::JpegDecoder::getUserData((nn::jpeg::TagData*)userData, decoder2, 0)) return (void*)field<s32>(userData, 0x0);
    }
    return NULL;
}

s32 nn::jpeg::JpegMpoEncoder::getError()
{
    return mIsInitialized ? mEncoder->mError : -1;
}

f32 nn::ulcd::StereoCamera::GetCoefficientForParallax()
{
    return mLimitParallax / sStereoScreenWidth * 0.5f * ((*(u8*)0x1FF81084) == 0 ? (*(f32*)0x1FF81080) : 0.0f);
}
