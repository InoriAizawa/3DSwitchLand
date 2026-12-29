#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace sead { class Color4f; }

// 0x4 bytes, as far as is known
class StageSceneNrvMiss : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00353828 v00

};

extern sead::Color4f sStageSceneMissColor;
