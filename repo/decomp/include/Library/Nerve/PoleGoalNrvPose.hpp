#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PoleGoalNrvPoseWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PoleGoalNrvPose : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003176D0 v00

};

extern PoleGoalNrvPoseWait sPoleGoalNrvPoseWait;
