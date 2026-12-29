#pragma once

#include "Types.hpp"

struct S_00253458_4;
struct S_00253574_0;
namespace al { class AreaObj; }
namespace al { class CameraSwitcher; }
namespace al { class CameraTicket; }

// 0xc bytes, as far as is known
struct S_00253574_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Cameras of a lower priority than the running one wait in a list of 5 until it ends.
// 0x8 bytes, as far as is known
class al::CameraSwitcher
{
public:
    CameraSwitcher(); // 0019AA50
    void start(al::CameraTicket* ticket); // 0019A958
    void end(al::CameraTicket* ticket); // 002534B0
    void removeWaitTicket(al::CameraTicket* ticket); // 00253458

    al::CameraTicket* mCurrentTicket; // 0
    al::CameraTicket** mWaitTickets; // 4
};

// 0x14 bytes, as far as is known
struct S_00253458_4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

namespace al { s32 getAreaObjArg1(al::AreaObj* areaObj); } // 00253418
namespace al { void endCameraTicket(al::CameraTicket* ticket); } // 00253558
namespace al { s32 getCameraTicketKind(al::CameraTicket* ticket); } // 00253574
