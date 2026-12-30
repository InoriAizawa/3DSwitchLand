#pragma once

#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/List.hpp"
#include "Types.hpp"

namespace nn { namespace cec { class Message; } }
namespace nn { namespace cec { class MessageId; } }
namespace nn { namespace fnd { class ExpHeapHead; } }

// The head of the system library's heap, which keeps its free and used blocks in two lists.
// 0x3c bytes, as far as is known
class nn::fnd::ExpHeapHead
{
public:
    void initialize(s32 signature, void* start, void* end, s32 options); // 001F3688
    void* alloc(u32 size, s32 alignment); // 00109430
    u16 setGroupId(s32 groupId); // 00109584
    s32 setAllocMode(s32 mode); // 00109594
    bool useMarginOfAlignment(bool isUsed); // 001095B8
    void finalize(); // 001F3618

    s32 mSignature; // 0
    u8 unk4[0x8];
    nn::fnd::List mChildren; // C
    void* mStart; // 18
    void* mEnd; // 1C
    s32 mOptions; // 20
    nn::fnd::ExpHeapInfo mInfo; // 24
};

namespace nn { namespace fnd { nn::fnd::ExpHeapHead* findContainHeap(nn::fnd::List* heaps, void* address); } } // 0023BE8C
namespace nn { namespace cec { void getMessageId(nn::cec::MessageId* out, nn::cec::Message* message, nn::cec::MessageId* out2); } } // 0023BFB4
