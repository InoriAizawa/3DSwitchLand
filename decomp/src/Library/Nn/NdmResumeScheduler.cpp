#include "Library/Nn/NdmResumeScheduler.hpp"

#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

s32 nn::ndm::ipcResumeScheduler()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x90000;
    s32 result = ::svc<0x32, 0x1>(v2, sNdmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
