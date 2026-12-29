#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ItemMoveParam;
namespace al { class LiveActor; }

// An item from the player's stock: it is thrown up and a little to the front, and falls until it lands.
// 0x24 bytes
class ItemStateAppearTakeOut : public al::NerveStateBase
{
public:
    ItemStateAppearTakeOut(al::LiveActor* actor, ItemMoveParam* moveParam); // 0027B858
    virtual void appear(); // 0016CC70 v10
    void exeAppear(); // 0016CDFC

    al::LiveActor* mActor; // C
    ItemMoveParam* mMoveParam; // 10
    sead::Vector3f mRipplePos; // 14
    bool mIsInWater; // 20
    u8 unk21[0x3];
};
