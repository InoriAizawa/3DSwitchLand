#include "Library/Nn/FsSdmc.hpp"

#include "System/PhotoArchiveSdmcParts.hpp"

// The same as IsSdmcInserted.
bool nn::fs::isSdmcAvailable()
{
    return nn::fs::IsSdmcInserted();
}
