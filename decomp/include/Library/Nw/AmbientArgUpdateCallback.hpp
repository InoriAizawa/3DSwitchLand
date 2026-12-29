#pragma once


namespace nw { namespace snd { class AmbientArgUpdateCallback; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }

// 0x4 bytes, as far as is known
class nw::snd::AmbientArgUpdateCallback
{
public:
    virtual void sf00_5C() {} // v00
    virtual void sf04_5C() {} // v04
    virtual void updateAmbientArg(nw::snd::Sound3DParam* param, nw::snd::internal::BasicSound* sound) = 0; // v08

};
