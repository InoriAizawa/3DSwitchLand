#pragma once

#include "Demo/DemoSceneObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }

// The camera of a demo: one camera animation for each of its cuts.
// 0x74 bytes
class DemoCamera : public DemoSceneObj
{
public:
    DemoCamera(); // 0015A838
    virtual void setBaseMtx(sead::Matrix34f* mtx); // 0015A828 v00
    virtual void end(); // 0015A7E8 v04
    virtual void startCut(s32 cut); // 0015A60C v08
    virtual void init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo); // 0015A664 v0C
    void endAll(); // 0015A624
    bool isCutEnd(s32 cut); // 0032887C
    s32 getCutFrameMax(s32 cut); // 00328898

    al::CameraTicket** mCutCameras; // 3C
    s32 mCutNum; // 40
    sead::Matrix34f mCameraMtx; // 44
};
