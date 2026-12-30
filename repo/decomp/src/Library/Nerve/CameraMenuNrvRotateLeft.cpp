#include "Library/Nerve/CameraMenuNrvRotateLeft.hpp"

#include "Layout/CameraMenu.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CameraMenuNrvRotateLeft::execute(al::NerveKeeper* a1)
{
    ((CameraMenu*)a1->mHost)->exeRotate();
}
