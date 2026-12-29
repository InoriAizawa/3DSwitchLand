#pragma once


namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class StreamSoundHandle; } }
namespace nw { namespace snd { namespace internal { class StreamSound; } } }

// 0x4 bytes, as far as is known
class nw::snd::StreamSoundHandle
{
public:
    StreamSoundHandle(nw::snd::SoundHandle* handle); // 00244BBC
    void detachSound(); // 00244B84

    nw::snd::internal::StreamSound* mSound; // 0
};
