#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class PlayerArchiveNames;
class PlayerDecoration;
class PlayerModel;
struct S_0025DE9C_4;
struct S_0025DE9C_4_0;
struct S_0025DE9C_4_8;
struct S_0025E01C_48;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0025DE9C_4_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0025DE9C_4_0
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_0025E01C_48
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_0025DE9C_4
{
    S_0025DE9C_4_0* unk0; // 0
    s32 unk4; // 4
    S_0025DE9C_4_8* unk8; // 8
};

namespace rp { bool isPlayerCharacterLuigi(); } // 0025DDC8
void openNextRoad(s32 courseIndex); // 0025DE38
void setMysteryBoxEmpty(s32 courseIndex, s32 worldIndex); // 0025DE74
namespace rp { PlayerDecoration* createPlayerHand(const char* name, const char* archiveName, const char* animArchiveName, const al::ActorInitInfo& info, f32 frameOffset, al::LiveActor* model, const char* jointName, bool isUseShadow, bool* isHide, const char* visAnimName, const char* controlJointName, s32 controlIndex); } // 0025DEC4
namespace rp { PlayerDecoration* createPlayerTail(const char* name, const char* archiveName, const char* animArchiveName, const al::ActorInitInfo& info, al::LiveActor* model, const char* jointName, bool isUseShadow, bool* isHide, const char* waitActionName); } // 0025E030
namespace rp { PlayerModel* appendPlayerHands(PlayerModel* model, const al::ActorInitInfo& info, PlayerArchiveNames* archiveNames, bool* isHideShadow); } // 0025E134
