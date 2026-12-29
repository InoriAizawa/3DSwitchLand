#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class ItemStateAppearOnSpotNrvAppear;
namespace al { class LiveActor; }
namespace al { class MapObjActor; }

// An item comes out where it is: it hops up for a few frames, then falls until the animation is over.
// 0x10 bytes
class ItemStateAppearOnSpot : public al::NerveStateBase
{
public:
    ItemStateAppearOnSpot(al::MapObjActor* a1); // 00280010
    virtual void appear(); // 0015E310 v10

    al::LiveActor* mActor; // C
};

extern ItemStateAppearOnSpotNrvAppear sItemStateAppearOnSpotNrvAppear;
