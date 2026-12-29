#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class ItemMoveParam;
class ItemStateAppearPopUpAboveNrvFall;
class ItemStateAppearPopUpAboveNrvStart;
namespace al { class LiveActor; }
namespace al { class MapObjActor; }

// An item jumps out of the top of its block and falls until it lands.
// 0x18 bytes
class ItemStateAppearPopUpAbove : public al::NerveStateBase
{
public:
    ItemStateAppearPopUpAbove(al::MapObjActor* actor, ItemMoveParam* moveParam, bool isTurnToCamera, bool isStartWaitAction); // 002800F0
    virtual void appear(); // 0018D858 v10

    al::LiveActor* mActor; // C
    bool mIsTurnToCamera; // 10
    bool mIsStartWaitAction; // 11
    u8 unk12[0x2];
    ItemMoveParam* mMoveParam; // 14
};

extern ItemStateAppearPopUpAboveNrvStart sItemStateAppearPopUpAboveNrvStart;
extern ItemStateAppearPopUpAboveNrvFall sItemStateAppearPopUpAboveNrvFall;
