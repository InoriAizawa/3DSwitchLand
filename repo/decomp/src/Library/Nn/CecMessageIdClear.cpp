#include "Library/Nn/CecMessageIdClear.hpp"

#include "Library/Nn/MessageBoxMessages.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::cec::MessageId::clear()
{
    nn::cec::MessageId* self = this;
    if (((s32)self & 1) != 0) {
        self->mCharacters[7] = 0;
        self->mCharacters[0] = 0;
        self = (nn::cec::MessageId*)&self->mCharacters[1];
    } else {
        field<u16>(self, 0x6) = 0;
    }
    field<u16>(self, 0x0) = 0;
    field<u16>(self, 0x2) = 0;
    field<u16>(self, 0x4) = 0;
}

void ErrEulaReserved::clear()
{
    unk0 = 0;
    unk2 = 0;
    unk4 = 0;
    unk6 = 0;
    unk8 = 0;
}
