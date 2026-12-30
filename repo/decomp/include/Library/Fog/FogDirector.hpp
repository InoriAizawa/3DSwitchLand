#pragma once

#include "Effect/FogType.hpp"
#include "Library/Fog/FogAreaParam.hpp"
#include "Library/Fog/FogParam.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Types.hpp"

namespace al { class FogDirector; }
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class Fog; } }

// Goes to the fog of the area that the player or the camera is in, or back to the stage's own.
// 0x994 bytes
class al::FogDirector
{
public:
    FogDirector(); // 001BDD94
    virtual void execute(); // 001BDB20 v00
    virtual void vf04(); // 00330448 v04
    al::FogAreaParam* findAreaParam(s32 areaId); // 001BD6DC
    void init(const al::ByamlIter& fogParam); // 001BD5A0
    void endInit(); // 001BD914
    void registerAreas(const char* areaName); // 001BD778
    void setCamera(nw::gfx::Camera* camera); // 001BD900
    void draw(); // 001913A0
    void sendColor(); // 00190DA0

    nw::gfx::Fog* mFog; // 4
    al::FogParam mCurrentParam; // 8
    al::FogParam mStartParam; // 28
    al::FogParam mDefaultParam; // 48
    al::FogParam* mTargetParam; // 68
    al::FogParam* mPrevTargetParam; // 6C
    s32 mInterpoleStep; // 70
    FogType mFogType; // 74
    bool mIsSuspended; // 78
    bool mIsInvalid; // 79
    bool mIsStopUpdate; // 7A
    u8 unk7B[0x1];
    al::ByamlIter mFogAreas; // 7C
    al::FogAreaParam* mAreaParams; // 84
    s32 mMaxAreaParamNum; // 88
    s32 mFirstAreaParamIndex; // 8C
    s32 mAreaParamNum; // 90
    al::FogAreaParam mAreaParamBuffer[64]; // 94
};
