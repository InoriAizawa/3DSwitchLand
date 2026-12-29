#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/TaskThread.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::snd::internal::TaskThread::~TaskThread()
{
    s32 signaledIndex;
    nn::Handle handle;
    s32 v10;
    s32 v14;
    if (mIsCreated) {
        mIsFinishing = true;
        nw::snd::internal::TaskManager::getInstance()->cancelWait();
        handle.mValue = mThread.mHandle;
        s32 result = nn::svc::WaitSynchronizationN(&signaledIndex, &handle, 1, false, -1, -1);
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
        mThread.mCanFinalize = true;
        ((nn::os::Thread*)this)->join();
        s32 handle2 = mThread.mHandle;
        if (handle2 != 0) {
            s32 v9 = svc<0x23, 0x1>(v10, handle2);
            mThread.mHandle = 0;
        }
        mLock.mLockCount = -1;
        mIsCreated = false;
    }
    ((nn::os::Thread*)this)->join();
    s32 handle3 = mThread.mHandle;
    if (handle3 != 0) {
        s32 v13 = svc<0x23, 0x1>(v14, handle3);
        mThread.mHandle = 0;
    }
}
