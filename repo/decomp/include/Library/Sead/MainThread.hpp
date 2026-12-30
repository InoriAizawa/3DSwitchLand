#pragma once

#include "Library/Sead/Thread.hpp"
#include "Types.hpp"

namespace sead { class MainThread; }

// 0x84 bytes, as far as is known
class sead::MainThread : public sead::Thread
{
public:
    MainThread();
    ~MainThread(); // 002D9B78
    virtual void destroy(); // 002D9B70 v08
    virtual void quit(bool isJam); // 002D9B68 v18
    virtual void waitDone(); // 002D9B74 v1C
    virtual void quitAndDestroySingleThread(bool isJam); // 002D9B64 v20
    virtual void setPriority(s32 priority); // 002D9B60 v28
    virtual void calc_(s32 message); // 002D9B6C v3C

};
