#include "Library/Nw/GroupContainer.hpp"

#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/ResExtUserDataList.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::lyt::Group* nw::lyt::GroupContainer::findGroupByName(const char* name)
{
    nw::ut::internal::LinkListNode* next = mGroups.mNode.mNext;
    s32 isEmpty = next != &mGroups.mNode ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        for (;;) {
            bool isEqual = nw::lyt::equalsPaneName((const char*)((u8*)next + 0x14), name);
            if (isEqual) break;
            next = next->mNext;
            s32 isEnd = next != &mGroups.mNode ? 0 : 1;
            if ((isEnd ^ 1) == 0) return NULL;
        }
        return (nw::lyt::Group*)((u8*)next + -0x4);
    }
    return NULL;
}
