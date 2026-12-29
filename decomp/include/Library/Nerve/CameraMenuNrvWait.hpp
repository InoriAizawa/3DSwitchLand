#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class ButtonGroup;
class CameraMenuNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CameraMenuNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 001189E0 v00

};

namespace al { void addCameraRotateDirection(); } // 0014037C
namespace al { void subCameraRotateDirection(); } // 001403BC
namespace rp { void pushButton(ButtonGroup* group, s32 id); } // 00195EA4
