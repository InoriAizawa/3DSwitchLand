#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class ItemMoveParam;
class ItemStateFallLeafNrvFall;
namespace al { class LiveActor; }

// An item that sails down like a leaf until it lands.
// 0x14 bytes
class ItemStateFallLeaf : public al::NerveStateBase
{
public:
    ItemStateFallLeaf(al::LiveActor* actor, ItemMoveParam* param); // 00141628
    virtual void appear(); // 0014141C v10
    virtual void kill(); // 00141410 v14

    al::LiveActor* mActor; // C
    ItemMoveParam* mMoveParam; // 10
};

extern ItemStateFallLeafNrvFall sItemStateFallLeafNrvFall;
