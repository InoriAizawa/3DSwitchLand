#include "Library/Nn/CfgCommands.hpp"

#include "Raw.hpp"
#include "Types.hpp"

s32 nn::cfg::ipcGetTransferableId(s32 uniqueId, s32* outId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = uniqueId;
    field<s32>(tls(), 0x80) = 0x30040;
    s32 result = ::svc<0x32, 0x1>(v2, sCfgSession);
    if ((result & (s32)0x80000000) >= 0) {
        copy<2>(outId, (void*)(tls() + 0x88));
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cfg::ipcGetRegion(u8* outRegion)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20000;
    s32 result = ::svc<0x32, 0x1>(v2, sCfgSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outRegion = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
