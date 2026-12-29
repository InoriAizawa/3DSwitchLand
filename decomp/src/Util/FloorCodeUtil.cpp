#include "Util/FloorCodeUtil.hpp"

#include "Library/Collision/JMapData.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 al::getFloor2Code(const al::Triangle& triangle)
{
    JMapInfoIter triangleInfo;
    s32 codeBuffer[2];
    s32 code;
    al::getTriangleAttributes(&triangleInfo, triangle);
    JMapInfo* info = triangleInfo.mInfo;
    s32 triangleIndex = triangleInfo.mIndex;
    if (info && triangleIndex >= 0) {
        JMapData* data = info->mData;
        if (data) data = (JMapData*)data->mEntryNum;
        if (triangleIndex < (s32)data) {
            field<s32>(codeBuffer, 0x0) = 0;
            s32 keyIndex = info->searchItemInfo("Floor2_code");
            if (keyIndex >= 0 && info->getValueFast(triangleIndex, keyIndex, (s32*)codeBuffer)) {
                code = field<s32>(codeBuffer, 0x0);
                return code;
            }
        }
    }
    code = 0;
    return code;
}
