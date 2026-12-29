#include "System/ClearTopScreenDepth.hpp"

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/MethodType.hpp"
#include "Library/Sead/StrTreeMap.hpp"

void al::clearTopScreenDepth()
{
    Application* application = al::getApplication();
    application->mFramework->clearMethodFrameBufferDepth(cMethodType_TopAppDraw);
}
