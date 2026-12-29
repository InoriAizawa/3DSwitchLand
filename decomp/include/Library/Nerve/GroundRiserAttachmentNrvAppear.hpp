#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class GroundRiserAttachmentNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036CCF0 v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 0036CCE0 v04

};
