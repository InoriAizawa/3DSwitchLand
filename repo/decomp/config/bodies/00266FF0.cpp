void sead::PtrArrayImpl::erase(s32 a1, s32 a2)
{
    if (a1 < 0 || a2 < 0) return;
    s32 ptrNum = mPtrNum;
    if (ptrNum >= a1 + a2) {
        if (ptrNum > a1 + a2) {
            void** ptrs = mPtrs;
            moveMemory(&ptrs[a1], &ptrs[a1 + a2], (ptrNum - (a1 + a2)) * 4);
        }
        mPtrNum -= a2;
    }
}
