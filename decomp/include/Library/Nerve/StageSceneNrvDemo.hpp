#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class StageSceneNrvPlay;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class StageSceneNrvDemo : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003536F0 v00

};

extern StageSceneNrvPlay sStageSceneNrvPlay;
