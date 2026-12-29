#include "Library/Nw/GfxColorPack.hpp"

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Red in the lowest byte, alpha in the highest.
u32 nw::gfx::packColor(const sead::Color4f& color)
{
    f32 red = color.r;
    if (red < 0.0f) {
        red = 0.0f;
    } else if (red > 1.0f) {
        red = 1.0f;
    }
    f32 green = color.g;
    s32 redInt = (u8)toUInt(0.5f + red * 255.0f);
    if (green < 0.0f) {
        green = 0.0f;
    } else if (green > 1.0f) {
        green = 1.0f;
    }
    f32 blue = color.b;
    s32 greenInt = (u8)toUInt(0.5f + green * 255.0f);
    if (blue < 0.0f) {
        blue = 0.0f;
    } else if (blue > 1.0f) {
        blue = 1.0f;
    }
    f32 alpha = color.a;
    s32 blueInt = (u8)toUInt(0.5f + blue * 255.0f);
    if (alpha < 0.0f) {
        alpha = 0.0f;
    } else if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    return toUInt(0.5f + alpha * 255.0f) << 0x18 | blueInt << 16 | greenInt << 8 | redInt;
}
