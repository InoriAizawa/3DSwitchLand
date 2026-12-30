#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class TreeAPlayerBinderNrvHandStandStart;
class TreeAPlayerBinderNrvHang;
class TreeAPlayerBinderNrvJump;
class TreeAPlayerBinderNrvSlideDown;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TreeAPlayerBinderNrvClimb : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00177BD8 v00

};

extern TreeAPlayerBinderNrvHang sTreeAPlayerBinderNrvHang;
extern TreeAPlayerBinderNrvSlideDown sTreeAPlayerBinderNrvSlideDown;
extern TreeAPlayerBinderNrvJump sTreeAPlayerBinderNrvJump;
extern TreeAPlayerBinderNrvHandStandStart sTreeAPlayerBinderNrvHandStandStart;
