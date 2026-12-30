#pragma once

#include "Item/ItemType.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class BgmLinePlayer; }
namespace al { class BgmPlayParamList; }
namespace al { class BgmPlayerBase; }
namespace al { class LiveActor; }

// 0x1c bytes, as far as is known
class al::BgmPlayerBase
{
public:
    BgmPlayerBase(); // 001BD410
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void update(); // 001BD368 v08
    void pause(s32 fadeFrames); // 001BD3F4
    void resume(s32 fadeFrames); // 00266B84
    void resumeLinePlayer(s32 fadeFrames); // 00266B88

    bool mIsPaused; // 4
    u8 unk5[0x3];
    al::BgmLinePlayer* mLinePlayer; // 8
    f32 mVolumeRate; // C
    u8 unk10; // 10
    u8 unk11[0x3];
    al::BgmPlayParamList* mPlayParamList; // 14
    bool mIsMute; // 18
    u8 unk19[0x3];
};

namespace al { bool isExistAction(al::LiveActor* actor, const char* actionName); } // 00266254
namespace rp { void appearItemPopUpAbove(ItemType itemType, al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 00266318
namespace rp { void appearItemCountUpCoin(al::LiveActor* actor, const sead::Vector3f& trans); } // 00266B10
