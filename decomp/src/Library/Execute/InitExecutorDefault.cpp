#include "Library/Execute/InitExecutorDefault.hpp"

#include "Library/LiveActor/LiveActor.hpp"

// For actors whose file names no category for the executor.
void al::initExecutorDefault(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::registerExecutorActor(actor, info.mExecuteDirector, "\223\107" /* 敵 */, "\223\107" /* 敵 */);
}
