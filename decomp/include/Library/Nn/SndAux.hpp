#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class SoftwareDelay; } }
namespace nn { namespace snd { class SoftwareReverb; } }

namespace nn { namespace snd { void setAuxDelay(s32 bus, nn::snd::SoftwareDelay* delay); } } // 001FA6D8
namespace nn { namespace snd { void setAuxReverb(s32 bus, nn::snd::SoftwareReverb* reverb); } } // 001FA6F0
