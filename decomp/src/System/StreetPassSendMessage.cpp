#include "System/StreetPassSendMessage.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Types.hpp"

s32 sendStreetPassMessage(void* message, s32 size)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    s32 result = systemKit->mStreetPassSystem->lock();
    s32 lockResult = result;
    if (lockResult == 0) {
        s32 writeResult = alProjectInterface::getSystemKit()->mStreetPassSystem->writeMessage(message, size, 1);
        if ((u8)lockResult == 0) {
            al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
            systemKit2->mStreetPassSystem->unlock();
        }
        result = writeResult;
    }
    return result;
}
