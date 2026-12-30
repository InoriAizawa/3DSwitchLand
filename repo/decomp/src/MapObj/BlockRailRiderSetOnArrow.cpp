#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "MapObj/BlockRail.hpp"
#include "MapObj/BlockRailRider.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

bool BlockRailRider::trySetRailOnArrow(const sead::Vector3f& start, const sead::Vector3f& end)
{
    s32 railRate[2];
    bool isSuccess = al::isExistSceneObj(cSceneObjId_BlockRailHolder);
    if (isSuccess) {
        al::ISceneObj* railHolder = al::getSceneObj(cSceneObjId_BlockRailHolder);
        s32 i = 0;
        if (field<s32>(railHolder, 0x8) > 0) {
            for (;;) {
                field<f32>(railRate, 0x0) = 0.0f;
                s32 rail = field<s32>(field<s32>(railHolder, 0x4), i * 4);
                if (vcall<s32>(rail, 0x60, (s32)railRate, (s32)&start, (s32)&end) != 0) break;
                i++;
                if (field<s32>(railHolder, 0x8) <= i) return false;
            }
            s32 hitRail = field<s32>(field<s32>(railHolder, 0x4), i * 4);
            f32 railLength = vcall<f32>(hitRail, 0x64);
            setRail((BlockRail*)field<s32>(field<s32>(railHolder, 0x4), i * 4), railLength * field<f32>(railRate, 0x0));
            isSuccess = true;
            return isSuccess;
        }
        return false;
    }
    return isSuccess;
}
