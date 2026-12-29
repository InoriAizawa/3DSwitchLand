#pragma once

#include "Library/Sead/ControllerWrapper.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_003D68F4_178;
namespace al { class PadDataPlayer; }
namespace al { class PadReplayWrapper; }
namespace sead { class Controller; }

// The controller as the game sees it: its buttons can come from recorded input, and can be recorded.
// 0x180 bytes
class al::PadReplayWrapper : public sead::ControllerWrapper
{
public:
    SEAD_RTTI_OVERRIDE(al::PadReplayWrapper, sead::ControllerWrapper);
    PadReplayWrapper(sead::Controller* controller); // 001D15EC
    ~PadReplayWrapper(); // 002DF7C0
    virtual void calc(u32 prevHold, bool prevPointerOn); // 001D14B0 v0C

    u8 unk16C[0x4];
    al::PadDataPlayer* mPlayer; // 170
    bool mIsPlaying; // 174
    u8 unk175[0x3];
    S_C_003D68F4_178* mRecorder; // 178
    bool mIsRecording; // 17C
    u8 unk17D[0x3];
};
