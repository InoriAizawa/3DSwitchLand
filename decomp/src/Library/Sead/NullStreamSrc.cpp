#include "Library/Sead/NullStreamSrc.hpp"

#include "Types.hpp"

u32 sead::NullStreamSrc::read(void* data, u32 size)
{
    return 0;
}

s32 sead::NullStreamSrc::skip(s32 offset)
{
    return 0;
}

u32 sead::NullStreamSrc::write(void* data, u32 size)
{
    return size;
}

void sead::NullStreamSrc::rewind()
{

}
