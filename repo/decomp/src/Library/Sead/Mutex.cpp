#include "Library/Sead/Mutex.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Sead/MutexTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::svc::CreateMutex(nn::Handle* a1, bool a2)
{
    s32 v2;
    s32 v = ::svc<0x13, 0x2>(v2, a2);
    a1->mValue = v2;
    return v;
}

sead::Mutex::Mutex()
{
    nn::Handle handle;
    mHandle.mValue = 0;
    handle.mValue = 0;
    s32 createResult = nn::svc::CreateMutex(&handle, false);
    if ((s32)((u32)createResult >> 0x1F) == 0) {
        createResult = 0;
        mHandle.mValue = handle.mValue;
    }
    if ((s32)((u32)createResult >> 0x1F) != 0) nn::err::handleFailedResult(createResult);
}

sead::Mutex::~Mutex()
{
    s32 v2;
    s32 value = mHandle.mValue;
    if (value != 0) {
        s32 v = svc<0x23, 0x1>(v2, value);
        mHandle.mValue = 0;
    }
}
