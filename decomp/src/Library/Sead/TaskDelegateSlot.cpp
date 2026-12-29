#include "Library/Sead/TaskDelegateSlot.hpp"

#include "System/Container.hpp"
#include "Types.hpp"

sead::TaskDelegateSlot::~TaskDelegateSlot()
{
    if (mIsConnected) {
        sead::ListImpl* list = mList;
        if (list) {
            mList = NULL;
            mListNode.erase();
            list->mCount--;
        }
        mIsConnected = false;
    }
}
