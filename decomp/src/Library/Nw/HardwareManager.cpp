#include "Library/Nw/HardwareManager.hpp"

#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Raw.hpp"

nw::snd::internal::driver::HardwareManager* nw::snd::internal::driver::HardwareManager::destruct()
{
    __aeabi_vec_dtor((void*)mEffects, (void*)&::destruct<nw::ut::internal::LinkListImpl>, 0xC, 2);
    return this;
}
