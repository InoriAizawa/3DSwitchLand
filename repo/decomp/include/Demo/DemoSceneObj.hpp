#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoSceneObj;
struct S_C_003CDFE0_4;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_C_003CDFE0_4
{
    s32 unk0; // 0
};

// 0x3c bytes, as far as is known
class DemoSceneObj
{
public:
    DemoSceneObj(); // 002650F0
    virtual void setBaseMtx(sead::Matrix34f* mtx); // 00188F98 v00
    virtual void end(); // 00188F94 v04
    virtual void startCut(s32 cut); // 00188F90 v08
    virtual void init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo); // 002606A8 v0C
    const char* getActionName(s32 index); // 0026068C

    const char**mActionNames; // 4
    s32 mActionNum; // 8
    sead::Matrix34f mBaseMtx; // C
};

namespace al { sead::Matrix34f* calcPlacementMtx(sead::Matrix34f* mtx, const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo); } // 001DE34C
