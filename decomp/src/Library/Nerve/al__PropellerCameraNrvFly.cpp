#include "Library/Nerve/al__PropellerCameraNrvFly.hpp"

#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void al::PropellerCameraNrvFly::execute(al::NerveKeeper* a1)
{
    ((al::PropellerCamera*)a1->mHost)->exeFly();
}
