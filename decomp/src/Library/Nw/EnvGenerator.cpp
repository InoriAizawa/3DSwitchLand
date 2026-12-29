#include "Library/Nw/Channel.hpp"
#include "Types.hpp"

void nw::snd::internal::EnvGenerator::setRelease(s32 release)
{
    f32 releaseRate;
    if (release == 0x7F) {
        releaseRate = 65535.0f;
    } else {
        releaseRate = release == 0x7E ? 24.0f : (release >= 0x32 ? 60.0f / (f32)(0x7E - release) : (f32)((release << 1) + 1) * 0.0078125f) * 0.2f;
    }
    mRelease = releaseRate;
}
