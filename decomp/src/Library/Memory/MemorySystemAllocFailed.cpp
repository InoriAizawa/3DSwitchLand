#include "Library/Sead/AllocFailedCallbackArg.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "System/Application.hpp"

// The heap manager's callback: the game stops here when a heap is full.
void al::MemorySystem::onAllocFailed(sead::AllocFailedCallbackArg* arg)
{
    nn::dbg::Break(0);
}
