#pragma once

#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "System/Container.hpp"

namespace al { class CollisionPartsOctreePoolNode; }

// 0x54 bytes, as far as is known
class al::CollisionPartsOctreePoolNode
{
public:
    al::CollisionPartsOctreeNode mNode; // 0
    sead::ListNode mListNode; // 4C
};
