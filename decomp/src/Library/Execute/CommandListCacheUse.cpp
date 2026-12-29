#include "Library/Execute/CommandListCacheUse.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Effect/CommandListCacheBuffer.hpp"
#include "Library/Execute/CommandListCacheWorkUse.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::CommandListCache::use()
{
    bool isDone;
    s32 isCopy;
    sead::FormatFixedSafeString<128> message("UseCache: BO:%d BS:%d RI:%d RS:%d \n", mBufferOffset, mBufferSize, mRequestIndex, mRequestNum);
    if (!mIsUseBuffer) {
        if (mIsCopyCommand) goto L1B;
        isDone = mWork->use();
    } else {
        isDone = mBuffer->use();
    }
    if (isDone) return;
    if (!mIsCopyCommand) {
        isCopy = 0;
        goto L1C;
    }
L1B:;
    isCopy = 1;
L1C:;
    nngxUseSavedCmdlist(mCommandList, mBufferOffset, mBufferSize, mRequestIndex, mRequestNum, 0, isCopy);
}

void al::setScissorByViewport(const sead::Viewport& viewport)
{
    sead::Vector2f position;
    sead::Vector2f size;
    sead::FrameBufferCtr* frameBuffer = sBoundFrameBuffer;
    ((sead::Viewport&)viewport).getOnFrameBufferPos(&position, *frameBuffer);
    ((sead::Viewport&)viewport).getOnFrameBufferSize(&size, *frameBuffer);
    sead::GraphicsCtr* graphics = sGraphics;
    graphics->setScissorImpl_(position.x, position.y, size.x, size.y);
}
