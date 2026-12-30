#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class CourseSelectStateStartNrvKinopioHousePresent;
namespace al { class NerveKeeper; }

// The player comes back from a Toad House and has taken its present: the house's icon is emptied.
// 0x4 bytes, as far as is known
class CourseSelectStateStartNrvKinopioHousePresent : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00373084 v00

};

void setKinopioHousePresentEmpty(s32 serialIndex); // 0016D10C
