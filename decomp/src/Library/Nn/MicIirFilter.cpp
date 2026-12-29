#include "Library/Nn/MicIirFilter.hpp"

#include "Raw.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "Types.hpp"

s32 nn::mic::ipcSetIirFilter(void* filter, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xC0042;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x8C) = (s32)filter;
    field<s32>(tls(), 0x88) = 0xA | size << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
