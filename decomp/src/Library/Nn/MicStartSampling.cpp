#include "Library/Nn/MicStartSampling.hpp"

#include "Raw.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "Types.hpp"

s32 nn::mic::ipcStartSampling(s32 type, s32 rate, s32 offset, s32 size, bool isLoop)
{
    s32 args[] = { isLoop };
    s32 v2;
    field<s32>(tls(), 0x80) = 0x30140;
    field<u8>(tls(), 0x84) = type;
    field<u8>(tls(), 0x88) = rate;
    field<s32>(tls(), 0x8C) = offset;
    field<s32>(tls(), 0x90) = size;
    field<u8>(tls(), 0x94) = field<u8>(args, 0x0);
    s32 result = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
