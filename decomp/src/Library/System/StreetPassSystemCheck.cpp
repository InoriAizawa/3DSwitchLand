#include "Library/System/StreetPassSystemCheck.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Types.hpp"

s32 al::checkStreetPassBox()
{
    return alProjectInterface::getSystemKit()->mStreetPassSystem->checkMessageBox();
}

// Opens and closes the box: 0 if that works, 1 if there is no box, 5 for any other error.
s32 al::StreetPassSystem::checkMessageBox()
{
    s32 v = mMessageBox->openMessageBox(mTitleId, (s32)(s32)0xA082C175);
    if ((v & (s32)0x80000000) < 0) return v == (s32)(s32)0xC8A10BF0 ? 1 : 5;
    mMessageBox->closeMessageBox();
    return 0;
}
