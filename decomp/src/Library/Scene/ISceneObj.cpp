#include "Library/Scene/ISceneObj.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoWriteState.hpp"
#include "System/PhotoWriterWrite.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

extern u8 data_003C4880[];

PhotoWriter::PhotoWriter()
{
    s32 isFailed;
    field<s32>(this, 0x0) = (s32)data_003C4880; // al::ISceneObj's table: it has none of its own
    mThread = NULL;
    mState = cPhotoWriteState_None;
    mPhotoIndex = -1;
    mPhotoNum = 0;
    mPhotos = NULL;
    mIsErrorShown = false;
    mIsSleepDisabled = false;
    mWorkBuffer = (u8*)operator new[](0x200000);
    void* event = operator new(4);
    if (event) field<s32>(event, 0x0) = 0;
    mSdCardEvent = (s32*)event;
    do {
        s32 v3 = ldrex((s32)event);
        isFailed = strex(-1, (s32)event);
    } while (isFailed != 0);
    setSdCardNotificationEvent(mSdCardEvent);
}

void al::ISceneObj::initSceneObj()
{

}

void al::ISceneObj::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{

}

// The console sends notification 0x209 when an SD card is pushed in or pulled out.
void setSdCardNotificationEvent(s32* event)
{
    sSdCardEvent = event;
    s32 result = nn::srv::registerNotificationHandler((nn::srv::NotificationHandler*)&data_004212E8, 0x209);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    s32 subscribeResult = nn::srv::subscribe(0x209);
    if ((s32)((u32)subscribeResult >> 0x1F) == 0) return;
    nn::err::throwFatalResult(subscribeResult);
}

s32 nn::srv::subscribe(s32 notificationId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = notificationId;
    field<s32>(tls(), 0x80) = 0x90040;
    s32 result = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
