#include "Library/KeyPose/KeyPoseCurrent.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

al::KeyPose* al::KeyPoseKeeper::getCurrentKeyPose()
{
    s32 currentIndex = mCurrentIndex;
    return &mKeyPoses[currentIndex];
}

// offset is where in the object its list node lies.
void insertionSortList(sead::ListImpl* list, s32 offset, void* compare)
{
    sead::ListNode* next;
    s32 nodeNum = list->mCount;
    if (nodeNum > 1) {
        sead::ListNode* node = (u32)nodeNum > 1 ? list->mStartEnd.mNext->mNext : NULL;
        if ((s32)node != (s32)list) {
            do {
                sead::ListNode* prev = node->mPrev;
                next = node->mNext;
                s32 object = (s32)((u8*)node + -offset);
                s32 order = ((s32 (*)(s32, s32))compare)((s32)((u8*)prev + -offset), (s32)((u8*)node + -offset));
                if (order > 0) {
                    sead::ListNode* insertAfter = prev->mPrev;
                    while ((s32)insertAfter != (s32)list) {
                        s32 insertOrder = ((s32 (*)(s32, s32))compare)((s32)((u8*)insertAfter + -offset), object);
                        if (insertOrder <= 0) break;
                        insertAfter = insertAfter->mPrev;
                    }
                    sead::ListNode* oldPrev = node->mPrev;
                    if (oldPrev) oldPrev->mNext = node->mNext;
                    sead::ListNode* oldNext = node->mNext;
                    if (oldNext) oldNext->mPrev = node->mPrev;
                    node->mNext = NULL;
                    node->mPrev = NULL;
                    sead::ListNode* insertBefore = insertAfter->mNext;
                    insertAfter->mNext = node;
                    node->mNext = insertBefore;
                    node->mPrev = insertAfter;
                    if (insertBefore) insertBefore->mPrev = node;
                }
                node = next;
            } while ((s32)next != (s32)list);
        }
    }
}
