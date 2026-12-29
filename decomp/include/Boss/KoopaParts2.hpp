#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class KoopaBeam;
class KoopaDoor;
class KoopaFires;
class KoopaSwitch;
namespace al { class ActorInitInfo; }
namespace al { class JointLookAtController; }
namespace al { class LiveActor; }
namespace al { class MapObjActor; }

// The models and objects that belong to Bowser's battle.
// 0x28 bytes, as far as is known
class KoopaParts
{
public:
    KoopaParts(al::MapObjActor* koopa, const al::ActorInitInfo& info, const char* trueFormArchiveName, const char* fireName, const char* secondFireName, bool isLookAtEyes, sead::Vector3f* a7); // 0016E1AC

    al::LiveActor* mTrueFormModel; // 0
    al::LiveActor* mTrueFormLeafModel; // 4
    KoopaDoor* mDoor; // 8
    KoopaSwitch* mSwitch; // C
    KoopaSwitch* mLastSwitch; // 10
    KoopaFires* mFires; // 14
    KoopaFires* mLongFires; // 18
    u8 unk1C[0x4];
    KoopaBeam* mBeam; // 20
    al::JointLookAtController* mEyeController; // 24
};
