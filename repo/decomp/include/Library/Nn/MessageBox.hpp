#pragma once

#include "Library/Nn/BoxInfo.hpp"
#include "Library/Nn/BoxList.hpp"
#include "Library/Nn/CecCommand.hpp"
#include "Library/Nn/CecPathType.hpp"
#include "Library/Nn/MetaInfo.hpp"
#include "Library/Nn/OutboxIndex.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_0023CAA4_0;
struct S_0023CF10;
struct S_00421290;
namespace nn { namespace cec { class Message; } }
namespace nn { namespace cec { class MessageBox; } }
namespace nn { namespace cec { class MessageHeader; } }
namespace nn { namespace cec { class MessageId; } }
namespace nn { namespace cfg { class ApplicationIcon; } }
namespace nn { namespace fnd { class IAllocator; } }
namespace nn { namespace os { class CriticalSection; } }

// 0x2c bytes, as far as is known
struct S_0023CAA4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x18];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_0023CF10
{
    sead::Heap* unk0; // 0
};

// A program's StreetPass box on the console: what it wants to send and what it has received.
// 0x8bc bytes
class nn::cec::MessageBox
{
public:
    MessageBox(bool isEulaCheckSkipped); // 001F18C8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 openFile(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize); // 003382E0 v08
    virtual s32 readFile(void* buffer, s32 size, s32* outReadSize); // 00338360 v0C
    virtual s32 writeFile(void* buffer, s32 size); // 003383BC v10
    virtual s32 readMessageFile(s32 titleId, s32 boxType, nn::cec::MessageId* messageId, s32 idSize, s32* outReadSize, void* buffer, s32 bufferSize); // 001F0AD8 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 writeMessageFile(s32 titleId, s32 boxType, nn::cec::MessageId* messageId, s32 idSize, void* message, s32 messageSize, u8* hmacKey); // 001F16C0 v20
    virtual s32 deleteFile(s32 titleId, CecPathType pathType, s32 boxType, nn::cec::MessageId* messageId, s32 idSize); // 001F1748 v24
    virtual s32 setServiceData(s32 titleId, void* data, s32 size, s32 option); // 001F17C4 v28
    virtual s32 getSystemInfo(void* outInfo, s32 outSize, s32 infoType, void* param, s32 paramSize); // 001F184C v2C
    s32 deleteMessage(s32 boxType, nn::cec::MessageId* messageId); // 001F0724
    s32 readMessage(nn::cec::Message* message, void* buffer, s32 size, s32 boxType, nn::cec::MessageId* messageId); // 001F00B8
    bool isOpened(); // 001F183C
    s32 openMessageBox(s32 titleId, s32 privateId); // 00244694
    void closeMessageBox(); // 00244898
    s32 createMessageBox(s32 titleId, s32 privateId, const char* hmacKey, void* icon, s32 iconSize, const char16* title, s32 titleSize, s32 inBoxSizeMax, s32 outBoxSizeMax, s32 inBoxMessageNumMax, s32 outBoxMessageNumMax, s32 messageSizeMax); // 001F0B60
    s32 getBoxNum(s32 flags); // 001F0FC4
    s32 deleteAllMessages(s32 boxType); // 001F10D4
    s32 setData(CecPathType pathType, u8* data, s32 size); // 001F1278
    s32 readBoxList(); // 001F13EC
    s32 checkIsAllowed(); // 001F153C
    s32 writeBoxList(); // 0023C2D0
    s32 writeMetaInfo(); // 0023C71C
    void close(bool isDiscarded); // 0023C8B8
    s32 readOutboxIndex(); // 0023CAA4
    s32 writeBoxInfo(s32 boxType, nn::cec::BoxInfo* info); // 0023CD08
    s32 readBoxInfo(nn::cec::BoxInfo* outInfo, nn::cec::MessageHeader** outHeaders, void* buffer, s32 boxType); // 0023CF10
    s32 readMessage(nn::cec::MessageHeader* buffer, s32 size, s32 boxType, nn::cec::MessageId* messageId); // 001EFFEC
    s32 getMessageId(nn::cec::MessageId* out, s32 boxType, s32 index); // 001F0104
    s32 writeMessage(nn::cec::Message* message, s32 boxType, nn::cec::MessageId* outMessageId); // 001F0148
    s32 writeMessage(nn::cec::Message* message, s32 boxType, nn::cec::MessageId* outMessageId, bool isInfoWritten); // 001F0164
    s32 deleteMessage(s32 boxType, nn::cec::MessageId* messageId, bool isInfoWritten); // 001F072C
    s32 getMessageSize(s32 boxType, s32 index); // 001F0AC4
    nn::cec::MessageHeader* getMessageHeader(s32 boxType, s32 index); // 0023D3C4
    s32 findMessage(s32 boxType, nn::cec::MessageId* messageId); // 0023CE2C
    s32 readMetaInfo(nn::cec::MetaInfo* outInfo, s32 titleId); // 00338234
    nn::cec::MessageId getMessageId(s32 boxType, s32 index); // 002448B4

    s32 mTitleId; // 4
    bool mIsInitialized; // 8
    bool mIsEulaCheckSkipped; // 9
    bool mIsInboxInfoCached; // A
    bool mIsOutboxInfoCached; // B
    u8 unkC[0x4];
    nn::cec::BoxList mBoxList; // 10
    nn::cec::MetaInfo mMetaInfo; // 19C
    nn::cec::BoxInfo mInboxInfo; // 1FC
    nn::cec::MessageHeader* mInboxHeaders[99]; // 21C
    void* mInboxBuffer; // 3A8
    nn::cec::BoxInfo mOutboxInfo; // 3AC
    nn::cec::MessageHeader* mOutboxHeaders[99]; // 3CC
    void* mOutboxBuffer; // 558
    nn::cec::OutboxIndex mOutboxIndex; // 55C
    nn::cec::BoxInfo mCachedInboxInfo; // 87C
    nn::cec::BoxInfo mCachedOutboxInfo; // 89C
};

namespace nn { namespace fs { bool isInitialized(); } } // 001EC764
namespace nn { namespace cec { bool isInitialized(); } } // 001EFEC8
namespace nn { namespace cec { s32 suspendDaemon(); } } // 001EFF00
namespace nn { namespace cec { void setAllocator(nn::fnd::IAllocator* allocator); } } // 001F1998
namespace nn { namespace cec { s32 ipcReadMessage(s32 titleId, s32 boxType, void* messageId, s32 idSize, s32* outReadSize, void* buffer, s32 bufferSize); } } // 001F19A8
namespace nn { namespace cec { s32 ipcGetState(s32* outState); } } // 001F1A38
namespace nn { namespace cec { s32 waitForConnection(); } } // 001F1A6C
namespace nn { namespace cec { s32 connect(); } } // 001F1AB8
namespace nn { namespace cec { s32 ipcWriteMessageWithHmac(s32 titleId, s32 boxType, void* messageId, s32 idSize, void* message, s32 messageSize, void* hmacKey); } } // 001F1AF4
namespace nn { namespace cec { s32 ipcGetChangeStateEvent(s32* outEvent); } } // 001F1B84
namespace nn { namespace cec { s32 cmdReadMessage(s32 titleId, s32 boxType, void* messageId, s32 idSize, s32* outReadSize, void* buffer, s32 bufferSize); } } // 001F1BB8
namespace nn { namespace cec { s32 cmdGetState(s32* outState); } } // 001F1C38
namespace nn { namespace cec { s32 cmdWriteMessageWithHmac(s32 titleId, s32 boxType, void* messageId, s32 idSize, void* message, s32 messageSize, void* hmacKey); } } // 001F1C78
namespace nn { namespace cec { s32 cmdGetChangeStateEvent(s32* outEvent); } } // 001F1D00
namespace nn { namespace cec { s32 cmdOpen(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize); } } // 001F1D3C
namespace nn { namespace cec { s32 cmdRead(s32* outReadSize, void* buffer, s32 size); } } // 001F1D8C
namespace nn { namespace cec { s32 cmdStop(CecCommand command); } } // 001F1DDC
namespace nn { namespace cec { s32 cmdStart(CecCommand command); } } // 001F1E14
namespace nn { namespace cec { s32 cmdWrite(void* buffer, s32 size); } } // 001F1E4C
namespace nn { namespace cec { s32 cmdDelete(s32 titleId, CecPathType pathType, s32 boxType, void* messageId, s32 idSize); } } // 001F1E94
namespace nn { namespace cec { s32 cmdSetData(s32 titleId, void* data, s32 size, s32 option); } } // 001F1EF0
namespace nn { namespace cec { s32 cmdReadData(void* outData, s32 outSize, s32 infoType, void* param, s32 paramSize); } } // 001F1F34
namespace nn { namespace cec { s32 ipcOpen(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize); } } // 001F1F8C
namespace nn { namespace cec { s32 ipcRead(s32* outReadSize, void* buffer, s32 size); } } // 001F1FC0
namespace nn { namespace cec { s32 ipcStart(CecCommand command); } } // 001F1FF4
namespace nn { namespace cec { s32 ipcWrite(void* buffer, s32 size); } } // 001F2028
namespace nn { namespace cec { s32 cmdSystemReadMessage(s32 titleId, s32 boxType, void* messageId, s32 idSize, s32* outReadSize, void* buffer, s32 bufferSize); } } // 001F205C
namespace nn { namespace cec { s32 cmdSystemGetState(s32* outState); } } // 001F20DC
namespace nn { namespace cec { s32 cmdSystemWriteMessageWithHmac(s32 titleId, s32 boxType, void* messageId, s32 idSize, void* message, s32 messageSize, void* hmacKey); } } // 001F211C
namespace nn { namespace cec { s32 cmdSystemGetChangeStateEvent(s32* outEvent); } } // 001F21A4
namespace nn { namespace cec { s32 cmdSystemOpen(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize); } } // 001F21E0
namespace nn { namespace cec { s32 cmdSystemRead(s32* outReadSize, void* buffer, s32 size); } } // 001F2230
namespace nn { namespace cec { s32 cmdSystemStop(CecCommand command); } } // 001F2280
namespace nn { namespace cec { s32 cmdSystemStart(CecCommand command); } } // 001F22B8
namespace nn { namespace cec { s32 cmdSystemWrite(void* buffer, s32 size); } } // 001F22F0
namespace nn { namespace cec { s32 cmdSystemDelete(s32 titleId, CecPathType pathType, s32 boxType, void* messageId, s32 idSize); } } // 001F2338
namespace nn { namespace cec { s32 cmdSystemSetData(s32 titleId, void* data, s32 size, s32 option); } } // 001F2394
namespace nn { namespace cec { s32 cmdSystemReadData(void* outData, s32 outSize, s32 infoType, void* param, s32 paramSize); } } // 001F23D8
namespace nn { namespace cec { s32 ipcDelete(s32 titleId, CecPathType pathType, s32 boxType, void* messageId, s32 idSize); } } // 001F2430
namespace nn { namespace cec { s32 ipcSetData(s32 titleId, void* data, s32 size, s32 option); } } // 001F2490
namespace nn { namespace cec { s32 ipcReadData(void* outData, s32 outSize, s32 infoType, void* param, s32 paramSize); } } // 001F24C4
namespace nn { namespace ndm { s32 resume(s32 daemon); } } // 001F5F38
namespace nn { namespace cfg { s32 readApplicationIcon(nn::cfg::ApplicationIcon* out); } } // 0023BFF8
namespace nn { namespace cec { s32 stopDaemon(bool isForced, bool isAsync); } } // 0023C420
s32 memcmp(void* a, void* b, u32 size); // 0023C66C
namespace nn { namespace cec { s32 startDaemon(bool isFilterReset); } } // 0023C788
namespace nn { namespace cec { nn::cec::MessageId* copyMessageId(nn::cec::MessageId* out, nn::cec::MessageId* in); } } // 0023D3A8
namespace nn { namespace cec { void* allocate(s32 size, s32 alignment); } } // 0023D480
namespace nn { namespace cec { void free(void* buffer); } } // 0023D4A4
namespace nn { namespace cec { s32 ipcStop(CecCommand command); } } // 0023D4D0
namespace nn { namespace ndm { s32 suspend(s32 daemon); } } // 0023D504
s32 func_0023D524(); // 0023D524
namespace nn { namespace ndm { s32 ipcSuspendDaemons(u32 daemons); } } // 0028EBC8

extern u8 data_003D7DD8[];
extern bool sIsCecInitialized;
extern bool sIsCecDebugMode;
extern bool sIsCecBoxDataChanged;
extern bool sIsCecDaemonStopped;
extern nn::fnd::IAllocator* sCecAllocator;
extern s32 sCecSession;
extern s32 sCecSystemSession;
extern nn::os::CriticalSection sCecDaemonLock;
extern S_00421290* data_00421290;
extern nn::os::CriticalSection sCecBoxLock;
extern nn::os::CriticalSection sCecBufferLock;
