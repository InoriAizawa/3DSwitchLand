#include "System/PhotoWriteState.hpp"
#include "System/PhotoWriterWrite.hpp"

bool PhotoWriter::isWriting()
{
    return mState == cPhotoWriteState_Writing ? 1 : 0;
}
