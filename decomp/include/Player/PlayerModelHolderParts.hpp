#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PatanBoard;
class PlayerActorInitInfo;
class PlayerCollision;
class PlayerModel;
class PlayerSoundNameWithMaterial;
struct S_00162074;
struct S_00182704;
struct S_001BF6C4_28;
struct S_001BF6C4_28_C;
struct S_001D2548_28;
struct S_001D2548_28_0;
struct S_001D2548__28;
struct S_001D2548__28_0;
struct S_001DD0A8_28;
struct S_001DD0A8_28_0;
struct S_001DE728_28;
struct S_001DE728_28_0;
struct S_001DE728__28;
struct S_001DE728__28_0;
struct S_001E2604_28;
struct S_001E2604_28_0;
struct S_001E2604__28;
struct S_001E2604__28_0;
struct S_002439E8_28;
struct S_002439E8_28_0;
struct S_0024AD24_28;
struct S_0024AD24_28_0;
struct S_0025777C_68;
struct S_00262514_28;
struct S_00262514_28_0;
struct S_0033084C_14;
namespace al { class ActorInitInfo; }
namespace al { class AnimPlayerSimple; }
namespace al { class AnimPlayerSkl; }
namespace al { class JointLookAtController; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_00182704
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001BF6C4_28
{
    u8 unk0[0xc];
    S_001BF6C4_28_C* unkC; // C
};

// 0x5a bytes, as far as is known
struct S_001BF6C4_28_C
{
    u8 unk0[0x59];
    s8 unk59; // 59
};

// 0x4 bytes, as far as is known
struct S_001D2548__28
{
    S_001D2548__28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_001D2548__28_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001D2548_28
{
    S_001D2548_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_001D2548_28_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001DD0A8_28
{
    S_001DD0A8_28_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_001DD0A8_28_0
{
    u8 unk0[0x2c];
    al::AnimPlayerSimple* unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_001DE728__28
{
    S_001DE728__28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_001DE728__28_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001DE728_28
{
    S_001DE728_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_001DE728_28_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001E2604__28
{
    S_001E2604__28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_001E2604__28_0
{
    u8 unk0[0x20];
    al::AnimPlayerSkl* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001E2604_28
{
    S_001E2604_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_001E2604_28_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_002439E8_28
{
    S_002439E8_28_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_002439E8_28_0
{
    u8 unk0[0x2c];
    al::AnimPlayerSimple* unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0024AD24_28
{
    S_0024AD24_28_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_0024AD24_28_0
{
    u8 unk0[0x2c];
    al::AnimPlayerSimple* unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0025777C_68
{
    PatanBoard* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00262514_28
{
    S_00262514_28_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_00262514_28_0
{
    u8 unk0[0x2c];
    al::AnimPlayerSimple* unk2C; // 2C
};

// 0x28 bytes, as far as is known
struct S_0033084C_14
{
    u8 unk0[0x24];
    f32* unk24; // 24
};

// 0x8 bytes, as far as is known
struct S_00162074
{
    u8 unk0[0x4];
    PlayerCollision* unk4; // 4
};

namespace rp { PlayerModel* createPlayerModelFire(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts); } // 00162074
namespace rp { PlayerModel* createPlayerModelRaccoonDogWhite(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts, sead::Vector3f* tailOffset); } // 00162114
namespace rp { PlayerModel* createPlayerModelMini(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts); } // 00162228
namespace rp { PlayerModel* createPlayerModelSuper(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts); } // 001623C8
namespace rp { PlayerModel* createPlayerModelBoomerang(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts); } // 001624C4
namespace rp { PlayerModel* createPlayerModelRaccoonDog(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts, sead::Vector3f* tailOffset); } // 00162564
namespace rp { PlayerModel* createPlayerModelRaccoonDogSpecial(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts, sead::Vector3f* tailOffset); } // 00162678
namespace al { bool isHideSilhouetteModel(al::LiveActor* actor); } // 001BF6C4
namespace al { bool isExistAnyAnim(al::LiveActor* actor); } // 001C7FD0
namespace al { void copySklAnimFrame(al::LiveActor* actor, al::LiveActor* source); } // 001D2548
namespace al { f32 getMtpAnimFrameRate(al::LiveActor* actor); } // 001DD0A8
namespace al { void copySklAnimFrameRate(al::LiveActor* actor, al::LiveActor* source); } // 001DE728
namespace al { void copySklAnimBlendWeight(al::LiveActor* actor, al::LiveActor* source); } // 001E2604
namespace al { void setMtpAnimFrameRate(al::LiveActor* actor, f32 frameRate); } // 002439E8
namespace al { void setMtpAnimFrame(al::LiveActor* actor, f32 frame); } // 0024AD24
namespace rp { al::JointLookAtController* initPlayerHeadLookAt(al::LiveActor* model); } // 00257570
namespace rp { void initPlayerJointScaler(al::LiveActor* model, bool* isValid); } // 00257628
namespace al { bool isExistMclAnim(al::LiveActor* actor); } // 0025774C
namespace al { bool isExistMtpAnim(al::LiveActor* actor); } // 00257764
namespace al { f32 getMtpAnimFrame(al::LiveActor* actor); } // 00262514
