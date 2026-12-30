#include "Library/Sead/MainThread.hpp"

#include "Library/Sead/ThreadState.hpp"
#include "Types.hpp"

void sead::MainThread::setPriority(s32 priority)
{

}

void sead::MainThread::quitAndDestroySingleThread(bool isJam)
{

}

void sead::MainThread::quit(bool isJam)
{

}

void sead::MainThread::calc_(s32 message)
{

}

void sead::MainThread::destroy()
{

}

void sead::MainThread::waitDone()
{

}

sead::MainThread::~MainThread()
{
    mState = cThreadState_Terminated;
}
