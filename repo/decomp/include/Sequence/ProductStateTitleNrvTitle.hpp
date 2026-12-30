#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class ProductStateTitleNrvTitle;
class TitleSceneNrvEnd;
class TitleSceneNrvFileSelectBack;
class TitleSceneNrvTimeOutEnd;
namespace al { class NerveKeeper; }

// Runs the title's scene until a file is chosen or the title is to start over.
// 0x4 bytes, as far as is known
class ProductStateTitleNrvTitle : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00183CD0 v00

};

namespace rp { s32 getCurrentCourseIndex(); } // 0016ADA0
namespace rp { void beginPlaySession(); } // 0016AEC8

extern TitleSceneNrvFileSelectBack sTitleSceneNrvFileSelectBack;
extern TitleSceneNrvTimeOutEnd sTitleSceneNrvTimeOutEnd;
extern TitleSceneNrvEnd sTitleSceneNrvEnd;
