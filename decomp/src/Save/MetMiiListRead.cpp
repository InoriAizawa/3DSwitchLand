#include "Save/MetMiiListRead.hpp"

#include "Library/Sead/RamReadStream.hpp"

void MetMiiList::read(sead::RamReadStream* stream)
{
    stream->readMemBlock(this, 8);
    stream->readMemBlock((void*)mMetCounts, 0x180);
    stream->readMemBlock((void*)mCreateIDs, 0x500);
}
