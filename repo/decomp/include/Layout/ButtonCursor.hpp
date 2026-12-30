#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"

namespace al { class LayoutInitInfo; }

// 0x40 bytes
class ButtonCursor : public al::LayoutActor
{
public:
    ButtonCursor(const al::LayoutInitInfo& info, bool isTop); // 0018A1A0
    void setRect(const sead::Vector2f& center, const sead::Vector2f& size); // 00189E4C
    void appearAt(const sead::Vector2f& center, const sead::Vector2f& size); // 0025ECE8
    void startPush(); // 00189F8C
    void end(); // 0018A164

    sead::Vector2f mCenter; // 30
    sead::Vector2f mSize; // 38
};
