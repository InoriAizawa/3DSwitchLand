#include "Library/Save/SaveDataReadBroken.hpp"

#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Save/SaveDataSequenceRead.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Types.hpp"

// Broken either by the check of what was read or by the last result (verification failures of the file system).
bool al::isSaveDataReadBroken()
{
    s32 isBroken;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    if (systemKit->mSaveDataDirector->mReadSequence->mIsBroken) {
        isBroken = 1;
    } else {
        al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
        s32 result = systemKit2->mSaveDataDirector->getLastResult();
        s32 module = (u32)(result & 0x3FC00) >> 0xA;
        if ((module != 0x11 || (result & 0x3FF) < 0x168 || (result & 0x3FF) > 0x185) && (module != 0x11 || 0x186 > (result & 0x3FF) || (result & 0x3FF) >= 0x190)) return false;
        isBroken = 1;
    }
    return isBroken;
}
