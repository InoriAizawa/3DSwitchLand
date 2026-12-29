#pragma once


class ItemMoveParam;
namespace al { class LiveActor; }

namespace rp { void updateItemMove(al::LiveActor* actor, ItemMoveParam* param); } // 0017E484
namespace rp { bool killItemByFloorCode(al::LiveActor* actor); } // 0017E5A8
namespace rp { void turnToCamera(al::LiveActor* actor); } // 0017E5FC
