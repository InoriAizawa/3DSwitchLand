#include "Library/Sound/SoundEmitterParts.hpp"

#include "Library/Sound/SoundEmitter.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

al::SoundEmitter::SoundEmitter(const sead::SafeString& name)
{
    mName.mStringTop = name.mStringTop;
}
