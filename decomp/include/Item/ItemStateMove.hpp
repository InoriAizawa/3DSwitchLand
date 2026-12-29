#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class ItemMoveParam;
class ItemStateMove;
class ItemStateMoveNrvFall;
class ItemStateMoveNrvLand;
class ItemStateMoveNrvMove;
namespace al { class LiveActor; }

// How mushrooms walk: along the ground, down from an edge, and back from a wall.
// 0x14 bytes
class ItemStateMove : public al::NerveStateBase
{
public:
    ItemStateMove(al::LiveActor* actor, ItemMoveParam* param); // 002701F4
    virtual void appear(); // 0016CBD4 v10

    al::LiveActor* mActor; // C
    ItemMoveParam* mParam; // 10
};

namespace rp { bool isPlayingLandAction(al::LiveActor* actor); } // 0017E464

extern ItemStateMoveNrvMove sItemStateMoveNrvMove;
extern ItemStateMoveNrvLand sItemStateMoveNrvLand;
extern ItemStateMoveNrvFall sItemStateMoveNrvFall;
