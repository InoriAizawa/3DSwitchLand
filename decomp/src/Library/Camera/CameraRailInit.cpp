#include "Library/Camera/CameraRailInit.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::initCameraRail(al::RailKeeper** outRailKeeper, f32* speed, bool* isShake, const al::ByamlIter& rails, s32 railId)
{
    s32 speedArg;
    s32 isShakeArg[1];
    s32 railIter[2];
    s32 foundRailId;
    s32 railNum = ((al::ByamlIter&)rails).getSize();
    s32 i = 0;
    if (railNum > 0) {
        for (;;) {
            new (((al::ByamlIter*)railIter)) al::ByamlIter();
            ((al::ByamlIter&)rails).tryGetIterByIndex(((al::ByamlIter*)railIter), i);
            foundRailId = -1;
            ((al::ByamlIter*)railIter)->tryGetIntByKey(&foundRailId, "l_id");
            if (railId == foundRailId) break;
            i++;
            if (railNum <= i) return;
        }
        void* railKeeper = operator new(8);
        if (railKeeper) new (railKeeper) al::RailKeeper((*(al::ByamlIter*)railIter));
        *outRailKeeper = (al::RailKeeper*)railKeeper;
        speedArg = toInt(*speed);
        ((al::ByamlIter*)railIter)->tryGetIntByKey(&speedArg, "Arg0");
        *speed = (f32)speedArg;
        if (isShake) {
            field<u8>(isShakeArg, 0x0) = 0;
            al::tryGetArg7((bool*)isShakeArg, (*(al::ByamlIter*)railIter));
            *isShake = field<u8>(isShakeArg, 0x0);
        }
    }
}
