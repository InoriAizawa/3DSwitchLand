#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

struct S_00213950;
struct S_00213950_18;
struct S_00213950_18_0;
struct S_00213950_20;
struct S_00213950_20_C;
struct S_00213A58_34;
struct S_00213A58_34_0;
struct S_00213A58_34_0_0;
struct S_00213A58_3C;
class ScreenColorFade;
namespace al { class KeyPoseKeeper; }
namespace al { class LiveActor; }
namespace sead { class Viewport; }

// 0x28 bytes, as far as is known
struct S_00213950
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x4];
    S_00213950_18* unk18; // 18
    u8 unk1C[0x4];
    S_00213950_20* unk20; // 20
    u8 unk24; // 24
    u8 unk25[0x3];
};

// 0x18 bytes, as far as is known
struct S_00213950_18_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_00213950_20
{
    u8 unk0[0xc];
    S_00213950_20_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00213A58_34
{
    S_00213A58_34_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00213A58_34_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// Lays a color over the top screen that gets denser frame by frame; off while its frame is -1.
// 0x20 bytes, as far as is known
class ScreenColorFade
{
public:
    ScreenColorFade(); // 001BEFF4
    void update(); // 001BEFE0
    void end(); // 001BEFCC
    void start(s32 delayFrameNum, s32 fadeFrameNum, const sead::Color4f& color, f32 alphaMax); // 00214048
    bool draw(sead::Viewport* viewport); // 0032FD60

    s32 mFrame; // 0
    s32 mDelayFrameNum; // 4
    s32 mFadeFrameNum; // 8
    f32 mAlphaMax; // C
    sead::Color4f mColor; // 10
};

// 0xc bytes, as far as is known
struct S_00213950_18
{
    S_00213950_18_0* unk0; // 0
    u8 unk4[0x4];
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0x10 bytes, as far as is known
struct S_00213950_20_C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00213A58_3C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00213A58_34_0
{
    S_00213A58_34_0_0* unk0; // 0
};

namespace al { f32 getRandom(); } // 00213EA8
namespace rp { void startMissBgm(); } // 00214000
namespace al { void invalidateCameraWave(); } // 00214068
namespace rp { bool isEndItemPopUp(al::LiveActor* actor); } // 002141E4
namespace rp { void startItemWait(al::LiveActor* actor, const char* actionName); } // 0021421C
namespace al { s32 getCurrentKeyArg2(al::KeyPoseKeeper* keyPoseKeeper); } // 00214268
namespace rp { bool tryAppearCountUpTimerAtStep7(al::LiveActor* actor); } // 00214294
namespace rp { bool isNearPlayerTrans(al::LiveActor* actor, f32 distance); } // 00214304
namespace rp { void appearPopCoinAbove(al::LiveActor* actor); } // 0021436C
