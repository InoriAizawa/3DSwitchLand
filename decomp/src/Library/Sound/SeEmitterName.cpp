#include "Library/Sound/SeEmitterName.hpp"

#include "Raw.hpp"
#include "Types.hpp"

const char* al::SeEmitter::getName()
{
    return (const char*)field<s32>(mInfo, 0x4);
}
