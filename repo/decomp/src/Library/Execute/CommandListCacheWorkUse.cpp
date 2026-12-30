#include "Library/Execute/CommandListCacheWorkUse.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Execute/CommandListFindEnd.hpp"
#include "Library/Nw/GlTexParameter.hpp"
#include "Types.hpp"

bool al::CommandListCacheWork::use()
{
    s32 isUsed;
    if (mRequestNum != 1) {
        isUsed = 0;
    } else {
        s32 bufferSize = mBufferSize;
        if (al::isCommandListPatched()) {
            u32* buffer = (u32*)(mBufferTop + mBufferOffset);
            u32* listEnd = al::findCommandListEnd(buffer, (u32*)((u8*)buffer + mBufferSize));
            if (listEnd) {
                s32 bufferTop = mBufferTop;
                s32 bufferOffset = mBufferOffset;
                if (((s32)listEnd & 0xF) != 0) listEnd = &listEnd[2];
                bufferSize = (s32)((u8*)listEnd + -bufferTop - bufferOffset);
            }
        }
        nngxAdd3DCommandNoCacheFlush((void*)(mBufferTop + mBufferOffset), bufferSize);
        al::flushCommandList((void*)(mBufferTop + mBufferOffset), mBufferSize);
        isUsed = 1;
    }
    return isUsed;
}
