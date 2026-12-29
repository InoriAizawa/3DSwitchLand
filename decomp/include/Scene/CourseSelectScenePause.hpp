#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PauseMenuMapNrvEnd;
class PauseMenuMapNrvSaveEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CourseSelectSceneNrvPause : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00365534 v00

};

extern PauseMenuMapNrvEnd sPauseMenuMapNrvEnd;
extern PauseMenuMapNrvSaveEnd sPauseMenuMapNrvSaveEnd;
