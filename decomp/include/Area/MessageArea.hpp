#pragma once

#include "Library/Area/AreaObj.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }

// 0x54 bytes
class MessageArea : public al::AreaObj
{
public:
    MessageArea(const char* name); // 0012F6D0
    virtual void init(const al::ByamlIter& placementInfo); // 0012F69C v08

    s32 unk4C; // 4C
    s32 unk50; // 50
};
