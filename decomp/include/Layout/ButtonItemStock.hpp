#pragma once

#include "Item/StockItem.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class ActorInitInfo; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }

// The button on the bottom screen that holds the item in stock and takes it out.
// 0x40 bytes
class ButtonItemStock : public al::LayoutActor
{
public:
    ButtonItemStock(const al::LayoutInitInfo& info, const al::ActorInitInfo& actorInfo); // 00158A00
    void startGet(StockItem item); // 0015897C
    void startGetWait(); // 001589E0
    void cancelUse(); // 00158920
    void startUse(); // 00158954

    ButtonGroup* mButtonGroup; // 30
    al::LiveActor** mItemModels; // 34
    al::LiveActor* mCurrentItemModel; // 38
    bool mIsValidInput; // 3C
    bool mIsInvalidPatapataWing; // 3D
    u8 unk3E[0x2];
};
