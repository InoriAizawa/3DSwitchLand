#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class AsyncFunctorThread; }
namespace al { class FunctorBase; }
namespace sead { class DelegateThread; }

// 0x10 bytes
class al::AsyncFunctorThread
{
public:
    AsyncFunctorThread(const sead::SafeString& name, const al::FunctorBase& functor, s32 priority); // 0028EF30
    virtual ~AsyncFunctorThread(); // 001D7BC0 v00
    void threadFunction(); // 001D7B9C
    void start(); // 0027ADA0

    sead::DelegateThread* mThread; // 4
    al::FunctorBase* mFunctor; // 8
    bool mIsDone; // C
    u8 unkD[0x3];
};
