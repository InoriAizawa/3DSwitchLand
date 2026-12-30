#include "Library/Sead/Audio3DActorAmbientArg.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/Sound3DActorSetup.hpp"
#include "Library/Sead/Audio3DActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::Audio3DActor::updateAmbientArg(nw::snd::Sound3DParam* param, nw::snd::internal::BasicSound* sound)
{
    param->mPosition = mPosition;
    param->mVelocity = mVelocity;
    param->mActorUserParam = field<s32>(this, 0x68);
}
