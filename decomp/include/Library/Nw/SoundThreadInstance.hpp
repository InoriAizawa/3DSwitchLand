#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class SoundThread; } } } }

namespace nw { namespace snd { namespace internal { namespace Util { s32 calcRandom(); } } } } // 0024B5BC

extern s32 sSoundThreadGuard;
extern nw::snd::internal::driver::SoundThread sSoundThread;
