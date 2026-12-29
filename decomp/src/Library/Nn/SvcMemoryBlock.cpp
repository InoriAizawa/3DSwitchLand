#include "Library/Nn/SvcMemoryBlock.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::svc::CreateMemoryBlock(nn::Handle* a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s32 v2;
    s32 v = ::svc<0x1e, 0xf>(v2, a5, a2, a3, a4);
    a1->mValue = v2;
    return v;
}
