#include "Boss/KoopaCameras.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/KoopaSwitch.hpp"

void KoopaSwitch::onStageSwitch()
{
    al::tryOnStageSwitchB(&((al::IUseStageSwitch&)*this));
}
