#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class GyroLauncherNrvDokanOut;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class GyroLauncherNrvCancel : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00359358 v00

};

extern GyroLauncherNrvDokanOut sGyroLauncherNrvDokanOut;
