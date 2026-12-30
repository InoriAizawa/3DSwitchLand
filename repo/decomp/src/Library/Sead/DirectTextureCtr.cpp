#include "Library/Sead/DirectTextureCtr.hpp"

#include "Types.hpp"

sead::DirectTextureCtr::DirectTextureCtr()
{
    mWidth = 1;
    mAddress = 0;
    mHeight = 1;
    mFormat = 0;
    mMaxLevel = 0;
}

s32 sead::DirectTextureCtr::getFormat()
{
    return mFormat;
}

s32 sead::DirectTextureCtr::getMaxLevel()
{
    return mMaxLevel;
}

u32 sead::DirectTextureCtr::getAddress()
{
    return mAddress;
}

s32 sead::DirectTextureCtr::getWidth()
{
    return mWidth;
}

s32 sead::DirectTextureCtr::getHeight()
{
    return mHeight;
}
