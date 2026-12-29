#include "Library/Execute/CommandListCacheBufferUse.hpp"

#include "Library/Effect/CommandListCacheBuffer.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Types.hpp"

bool al::CommandListCacheBuffer::use()
{
    void* videoMemory = mVideoMemory;
    if (!videoMemory) videoMemory = mMemory;
    void* memory = videoMemory;
    u32 size = mSize;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::CommandListPatcher* commandListPatcher = systemKit->mCommandListPatcher;
    if (!commandListPatcher) return (s32)commandListPatcher;
    return alProjectInterface::getSystemKit()->mCommandListPatcher->tryAddCall(memory, size);
}
