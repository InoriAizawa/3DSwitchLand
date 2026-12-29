#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

class DemoSceneObjHolder;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x14 bytes, as far as is known
class DemoBase : public al::NerveExecutor
{
public:
    DemoBase(const char* stageName); // 00267FD4
    virtual void init(const al::ActorInitInfo& info); // 0014A810 v0C
    virtual void start(); // 00268004 v10
    virtual void end(); // 0014A814 v14
    virtual bool update(); // 0014A820 v18
    virtual void control(); // 0014A854 v1C
    void initSceneObjHolder(const char* stageName, const al::ActorInitInfo& info, s32 playerFigure, al::LiveActor* playerModel, bool isUseModelHolder); // 00268010
    bool tryStartPuppet(); // 0014A858
    DemoSceneObjHolder* getSceneObjHolder(); // 00327B18
    bool tryShakePhoto(); // 0025BBD8
    void endPhoto(); // 0021328C

    DemoSceneObjHolder* mSceneObjHolder; // 8
    const char* mStageName; // C
    bool mIsEnd; // 10
    u8 unk11[0x3];
};
