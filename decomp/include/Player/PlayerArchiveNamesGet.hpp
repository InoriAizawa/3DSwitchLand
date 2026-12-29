#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class LuigiSoundReplacer;
class PlayerAnimArchiveNames;
class PlayerArchiveNames;
class PlayerSoundReplacer;
struct S_0026054C;
namespace al { class LiveActor; }

// 0x10 bytes, as far as is known
struct S_0026054C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

namespace al { void startVisAnim(al::LiveActor* actor, const char* animName); } // 00260508
namespace al { void startSklAnim(al::LiveActor* actor, const char* animName, s32 index); } // 00260518
bool makeVectorRotation(sead::Quatf* out, sead::Vector3f* from, sead::Vector3f* to); // 0026054C
namespace rp { PlayerArchiveNames* getPlayerArchiveNames(); } // 002605F8
namespace rp { PlayerSoundReplacer* getPlayerSoundReplacer(); } // 00260618
namespace rp { PlayerAnimArchiveNames* getPlayerAnimArchiveNames(); } // 00260638
namespace rp { bool isDemoActionShowModel(const char* actionName); } // 00260644
namespace rp { bool isDemoActionHideModel(const char* actionName); } // 00260668

extern PlayerSoundReplacer sPlayerModelSoundReplacer;
extern LuigiSoundReplacer sPlayerModelSoundReplacerLuigi;
