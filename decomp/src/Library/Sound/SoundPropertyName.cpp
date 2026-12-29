#include "Library/Sound/SoundPropertyName.hpp"

#include "Types.hpp"

extern const char* sSoundPropertyNames[6];

const char* al::getSoundPropertyName(s32 index)
{
    return sSoundPropertyNames[index];
}
