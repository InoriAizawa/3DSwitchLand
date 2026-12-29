#include "Library/Nerve/al__PropellerCameraNrvFallStart.hpp"

#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void al::PropellerCameraNrvFallStart::execute(al::NerveKeeper* a1)
{
    ((al::PropellerCamera*)a1->mHost)->exeFallStart();
}
