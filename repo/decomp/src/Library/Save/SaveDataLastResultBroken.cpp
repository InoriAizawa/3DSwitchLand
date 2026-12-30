#include "Library/Save/SaveDataLastResultBroken.hpp"

#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Types.hpp"

bool al::isSaveDataLastResultBroken()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    s32 result = systemKit->mSaveDataDirector->getLastResult();
    s32 module = (u32)(result & 0x3FC00) >> 0xA;
    if ((module != 0x11 || (result & 0x3FF) < 0x168 || (result & 0x3FF) > 0x185) && (module != 0x11 || 0x186 > (result & 0x3FF) || (result & 0x3FF) >= 0x190)) return false;
    return true;
}
