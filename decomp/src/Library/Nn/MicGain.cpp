#include "Library/Nn/MicGain.hpp"

#include "Raw.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "Types.hpp"

s32 nn::mic::ipcGetGain(u8* gain)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x90000;
    s32 result = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((result & (s32)0x80000000) >= 0) {
        *gain = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
