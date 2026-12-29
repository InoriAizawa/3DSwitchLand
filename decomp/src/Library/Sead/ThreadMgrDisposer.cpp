#include "Library/Sead/ThreadMgrDisposer.hpp"

#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::ThreadMgrDisposer::~ThreadMgrDisposer()
{
    if (this == sThreadMgrDisposer) {
        sThreadMgrDisposer = NULL;
        sead::ThreadMgr* threadMgr = sThreadMgr;
        vcall<void>(threadMgr, 0x0);
        sThreadMgr = NULL;
    }
}
