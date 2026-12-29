#pragma once

#include "Layout/GameCountUp.hpp"
#include "Types.hpp"

class GameCountUpTime;
namespace al { class LayoutActor; }

// 0x40 bytes, as far as is known
class GameCountUpTime : public GameCountUp
{
public:
    GameCountUpTime();
    virtual void setCount(s32 count); // 00159FBC v2C
    virtual f32 getOffsetZ(); // 00328844 v30

};

void setShortTimeText(al::LayoutActor* actor, const char* paneName, s32 time); // 002CE75C
