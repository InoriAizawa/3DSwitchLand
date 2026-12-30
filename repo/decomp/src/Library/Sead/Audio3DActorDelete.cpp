#include "Library/Sead/Audio3DActorDelete.hpp"

#include "Library/Nw/Sound3DActor.hpp"
#include "Library/Sead/Audio3DActor.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_002DA400()
{

}

sead::Audio3DActor* sead::Audio3DActor::destroyFromDisposer(sead::IDisposer* disposer)
{
    field<s32>(this, -0x2C) = (s32)data_003D73A4;
    field<s32>(this, 0x0) = (s32)data_003D73B8;
    field<s32>(this, -0x88) = (s32)data_003D732C;
    field<s32>(this, -0x84) = (s32)data_003D7380;
    ((sead::Audio3DActor*)((u8*)this + -0x88))->sead::Audio3DActor::stopAll(0);
    ((sead::IDisposer*)this)->sead::IDisposer::~IDisposer();
    ((nw::snd::Sound3DActor*)((u8*)this + -0x84))->nw::snd::Sound3DActor::~Sound3DActor();
    func_002DA400();
    return (sead::Audio3DActor*)((u8*)this + -0x88);
}
