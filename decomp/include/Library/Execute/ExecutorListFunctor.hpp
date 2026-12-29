#pragma once

#include "Library/Execute/ExecutorListBase.hpp"
#include "Raw.hpp"

namespace al { class ExecutorListFunctor; }
namespace al { class FunctorBase; }

// 0xc bytes
class al::ExecutorListFunctor : public al::ExecutorListBase
{
public:
    ExecutorListFunctor(const char* name); // 001DC888
    virtual void executeList(); // 00335194 v08
    virtual bool isActive(); // 003351A4 v0C
    void registerFunctor(const al::FunctorBase& functor); // 001DC868

    al::FunctorBase* mFunctor; // 8
};
