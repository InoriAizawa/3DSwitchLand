#include "Library/Sead/StreamRead.hpp"

#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::Stream::readS16(s16* value)
{
    sead::TextStreamFormat* format = mFormat;
    *value = format->readS16(mSrc, field<u8>(this, 0xC));
}

void sead::Stream::readS32(s32* value)
{
    sead::TextStreamFormat* format = mFormat;
    *value = format->readS32(mSrc, field<u8>(this, 0xC));
}

void sead::Stream::readU16(u16* value)
{
    sead::TextStreamFormat* format = mFormat;
    *value = format->readU16(mSrc, field<u8>(this, 0xC));
}

// Gets the edges of the view volume back out of a projection matrix.
void sead::getFrustum(f32* top, f32* bottom, f32* left, f32* right, f32* nearDistance, f32* farDistance, const sead::Matrix44f& projection)
{
    f32 m;
    f32 nearValue = projection.m[11] / projection.m[10];
    *nearDistance = nearValue;
    m = projection.m[10];
    *farDistance = m * nearValue / (m + 1.0f);
    f32 rightValue = *nearDistance * (projection.m[2] + 1.0f) / projection.m[0];
    *right = rightValue;
    *left = rightValue - *nearDistance * 2.0f / projection.m[0];
    f32 topValue = *nearDistance * (projection.m[6] + 1.0f) / projection.m[5];
    *top = topValue;
    *bottom = topValue - *nearDistance * 2.0f / projection.m[5];
}
