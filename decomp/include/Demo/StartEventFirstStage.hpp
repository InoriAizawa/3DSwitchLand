#pragma once

#include "Demo/StartEvent.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

class StartEventFirstStage;
class StartEventFirstStageNrvDemo;
class StartEventFirstStageNrvEnd;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class WipeSimple; }

// The start of the first course: the camera flies in to the player.
// 0x98 bytes
class StartEventFirstStage : public StartEvent
{
public:
    StartEventFirstStage(const sead::SafeString& name); // 001997D8
    virtual void init(const al::ActorInitInfo& info); // 0019968C v04
    virtual bool isUseCinemaFrame(); // 0032DA08 v64
    virtual bool isUpdateDemoOnly(); // 0032DA10 v68
    virtual bool isDrawDemoOnly(); // 0032DA00 v6C

    sead::Matrix34f mBaseMtx; // 60
    al::CameraTicket* mCamera; // 90
    al::WipeSimple* mWipe; // 94
};

namespace al { bool tryGetMatrixTR(sead::Matrix34f* mtx, const al::ActorInitInfo& info); } // 0024B5EC

extern StartEventFirstStageNrvDemo sStartEventFirstStageNrvDemo;
extern StartEventFirstStageNrvEnd sStartEventFirstStageNrvEnd;
