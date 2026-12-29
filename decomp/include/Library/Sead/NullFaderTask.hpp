#pragma once

#include "Library/Sead/FaderTaskBase.hpp"
#include "Types.hpp"

namespace sead { class MethodTreeNode; }
namespace sead { class NullFaderTask; }
namespace sead { class TaskConstructArg; }

// 0x1dc bytes
class sead::NullFaderTask : public sead::FaderTaskBase
{
public:
    NullFaderTask(sead::TaskConstructArg* arg); // 002DC578
    ~NullFaderTask(); // 002DC5B4
    virtual void pauseDraw(bool isPaused); // 002DC574 v10
    virtual void attachDrawImpl(); // 002DC564 v3C
    virtual void detachDrawImpl(); // 002DC568 v44
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 002DC56C v4C
    virtual void pauseDrawRec(bool isPaused) {} // never called: not in the game, v18
    virtual s32 vf48() { return 0; } // never called: not in the game, v48

};
