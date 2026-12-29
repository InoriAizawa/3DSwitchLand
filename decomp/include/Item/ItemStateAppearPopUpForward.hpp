#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ItemMoveParam;
class ItemStateAppearPopUpForwardNrvFall;
class ItemStateAppearPopUpForwardNrvStart;
namespace al { class LiveActor; }
namespace al { class MapObjActor; }

// As ItemStateAppearPopUpAbove, but the item jumps to the front.
// 0x24 bytes
class ItemStateAppearPopUpForward : public al::NerveStateBase
{
public:
    ItemStateAppearPopUpForward(al::MapObjActor* actor, ItemMoveParam* moveParam, bool isTurnToCamera, bool isStartWaitAction); // 00280060
    virtual void appear(); // 0018D89C v10

    al::LiveActor* mActor; // C
    bool mIsTurnToCamera; // 10
    bool mIsStartWaitAction; // 11
    u8 unk12[0x2];
    sead::Vector3f mPopUpVelocity; // 14
    ItemMoveParam* mMoveParam; // 20
};

extern ItemStateAppearPopUpForwardNrvStart sItemStateAppearPopUpForwardNrvStart;
extern ItemStateAppearPopUpForwardNrvFall sItemStateAppearPopUpForwardNrvFall;
