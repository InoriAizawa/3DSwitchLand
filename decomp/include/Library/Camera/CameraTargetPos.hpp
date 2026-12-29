#pragma once

#include "Layout/PaneMovementInputFunction.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class PaneMovementSound;
class PaneMovementSoundCurve;
struct S_002CEA38_4;
struct S_002CEA38_4_0;
namespace al { class ByamlIter; }
namespace al { class Camera; }
namespace al { class CameraTicket; }
namespace al { class CameraTicketId; }
namespace al { class IUseAudioKeeper; }

// 0xc bytes, as far as is known
struct S_002CEA38_4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
class al::CameraTicket
{
public:
    CameraTicket(al::CameraTicketId* id); // 00136430
    void setCamera(al::Camera* camera); // 001363E4
    void initCamera(const al::ByamlIter& param, const al::ByamlIter& railInfos); // 001492D0

    al::CameraTicketId* mId; // 0
    al::Camera* mCamera; // 4
};

// 0x4 bytes, as far as is known
struct S_002CEA38_4
{
    S_002CEA38_4_0* unk0; // 0
};

// A sound of a photo's moving pane: its volume and pitch follow how fast the pane moves.
// 0x1c bytes, as far as is known
class PaneMovementSound
{
public:
    PaneMovementSound(); // 00278E6C
    void load(const al::ByamlIter& iter); // 00278D04

    const char* mLabel; // 0
    f32 mInputMin; // 4
    f32 mInputHoldStart; // 8
    f32 mInputHoldEnd; // C
    PaneMovementInputFunction mInputFunction; // 10
    PaneMovementSoundCurve* mVolume; // 14
    PaneMovementSoundCurve* mPitch; // 18
};

namespace al { void setCameraTargetPos(al::CameraTicket* ticket, sead::Vector3f* targetPos); } // 002CEA38
namespace rp { bool tryHoldPaneMovementSound(al::IUseAudioKeeper* user, PaneMovementSound* sound, f32 value, f32 isHeld); } // 002CEA48
