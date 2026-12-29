#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class FrameBufferCtr; }
namespace sead { class Viewport; }

// 0x18 bytes, as far as is known
class sead::Viewport
{
public:
    virtual void vf00() {}
    Viewport(); // 0024D230
    Viewport(f32 x, f32 y, f32 width, f32 height); // 00293310
    void apply(); // 0036F1F0
    void getOnFrameBufferSize(sead::Vector2f* size, const sead::FrameBufferCtr& frameBuffer); // 00220D2C
    void getOnFrameBufferPos(sead::Vector2f* position, const sead::FrameBufferCtr& frameBuffer); // 002126B0
    void setByFrameBuffer(const sead::FrameBufferCtr& frameBuffer); // 002930A0
    void project(sead::Vector2f* out, const sead::Vector2f& normalizedPos); // 0036F25C

    f32 mMinX; // 4
    f32 mMinY; // 8
    f32 mMaxX; // C
    f32 mMaxY; // 10
    u8 mDevicePosture; // 14
    u8 unk15[0x3];
};
