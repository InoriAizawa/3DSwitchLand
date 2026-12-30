#include "System/PhotoWriterFunction.hpp"

#include "System/PhotoWriterAccess.hpp"
#include "System/PhotoWriterWrite.hpp"
#include "Types.hpp"

bool rp::isWritingPhoto()
{
    PhotoWriter* photoWriter = rp::getPhotoWriter();
    if (!photoWriter) return (s32)photoWriter;
    return photoWriter->isWriting();
}
