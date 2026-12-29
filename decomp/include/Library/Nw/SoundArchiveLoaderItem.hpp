#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Types.hpp"

struct S_0022A60C_4C;
struct S_0022A60C_58;
struct S_0022A664_8;
struct S_0042A4D4;
namespace nw { namespace snd { namespace internal { namespace driver { class DisposeCallback; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class DisposeCallbackManager; } } } }

// 0xc bytes, as far as is known
class nw::snd::internal::driver::DisposeCallbackManager
{
public:
    static nw::snd::internal::driver::DisposeCallbackManager* getInstance(); // 0022A6DC
    void unregisterDisposeCallback(nw::snd::internal::driver::DisposeCallback* callback); // 0022A6C4
    void registerDisposeCallback(nw::snd::internal::driver::DisposeCallback* callback); // 0022A6CC
    void dispose(void* address, u32 size); // 002C6BD8

    nw::ut::internal::LinkListImpl mCallbackList; // 0
};

// 0x4 bytes, as far as is known
struct S_0022A60C_58
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0022A60C_4C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0022A664_8
{
    S_0022A664_8* unk0; // 0
};

extern s32 sDisposeCallbackManagerGuard;
extern nw::snd::internal::driver::DisposeCallbackManager sDisposeCallbackManager;
extern S_0042A4D4* data_0042A4D4;
extern S_0042A4D4* data_0042A4D8;
