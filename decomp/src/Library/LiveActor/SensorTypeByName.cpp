#include "Library/LiveActor/SensorTypeByName.hpp"

#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/SensorTypeName.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Types.hpp"

s32 alSensorFunction::findSensorTypeByName(const char* a1)
{
    HitSensorType type = cHitSensorType_MapObj;
    for (s32 i = 0; i < 0x11; i++) {
        if (al::isEqualString(sNameToTypeLookupTable[i].mName, a1)) {
            type = sNameToTypeLookupTable[i].mType;
            break;
        }
    }
    return type;
}
