#include "Library/Sead/AssertEventTypes.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

sead::AssertEvent::~AssertEvent()
{
    sead::ListNode* node = mSlots.mStartEnd.mNext;
    while ((s32)node != (s32)&mSlots) {
        s32 slot = field<s32>(node, 0x8);
        node = node->mNext;
        if (field<u8>(slot, 0x38) != 0) {
            s32 list = field<s32>(slot, 0x1C);
            if (list != 0) {
                field<s32>(slot, 0x1C) = 0;
                ((sead::ListNode*)(slot + 16))->erase();
                field<s32>(list, 0x8)--;
            }
            field<u8>(slot, 0x38) = 0;
        }
    }
}
