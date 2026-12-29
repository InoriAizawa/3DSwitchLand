#include "Library/Sead/Color4u8.hpp"

#include "Library/Light/LightParam.hpp"

// Opaque black.
sead::Color4u8::Color4u8()
{
    a = 0xFF;
    b = 0;
    g = 0;
    r = 0;
}
