#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }

// 0xc bytes
class StageInfo : public al::ISceneObj
{
public:
    StageInfo(); // 00184FAC
    void init(const char* stageName, s32 scenarioNo); // 00184E24
    s32 getPowerUpItemNum(); // 0032B894

    al::ByamlIter* mIter; // 4
    al::ByamlIter** mIterHolder; // 8
};
