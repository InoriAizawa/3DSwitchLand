#include "Library/Nw/Channel.hpp"
#include "Library/Nw/EnvStatus.hpp"
#include "Types.hpp"

f32 nw::snd::internal::EnvGenerator::getValue()
{
    f32 x;
    if (mStatus == cEnvStatus_Attack) {
        x = 0.0f;
        if (mAttack == x) return x;
    }
    x = mValue * 0.1f;
    return x;
}
