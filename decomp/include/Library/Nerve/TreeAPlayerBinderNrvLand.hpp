#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PlayerBindEndParam;
class TreeAPlayerBinderNrvEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TreeAPlayerBinderNrvLand : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00177828 v00

};

extern TreeAPlayerBinderNrvEnd sTreeAPlayerBinderNrvEnd;
extern PlayerBindEndParam sTreeALandBindEndParam;
