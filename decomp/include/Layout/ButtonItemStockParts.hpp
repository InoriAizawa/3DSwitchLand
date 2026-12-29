#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ButtonItemStockNrvConfirm;
class ButtonItemStockNrvInvalid;
class ButtonItemStockNrvNoItem;
class ButtonItemStockNrvOff;
class ButtonItemStockNrvWait;
class CourseMiniature;
struct S_001E49BC;
struct S_002CF084;
struct S_00430504;
namespace al { class LiveActor; }

// 0x54 bytes, as far as is known
struct S_002CF084
{
    S_001E49BC* unk0; // 0
    S_00430504* unk4; // 4
    s32 unk8; // 8
    CourseMiniature* unkC; // C
    u8 unk10[0x4];
    sead::Vector3f unk14; // 14
    u8 unk20[0x4];
    sead::Vector3f unk24; // 24
    sead::Vector3f unk30; // 30
    u8 unk3C[0xc];
    f32 unk48; // 48
    f32 unk4C; // 4C
    s32 unk50; // 50
};

namespace rp { bool tryUseStockItem(); } // 0018AB1C
namespace rp { void takeOutItemFireFlower(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CF084
namespace rp { void takeOutItemKinokoSuper(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CF3D8
namespace rp { void takeOutItemBoomerangFlower(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CFA74
namespace rp { void takeOutItemSuperLeaf(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CFB74
namespace rp { void takeOutItemSuperStar(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002D0490
namespace rp { void calcPlayerQuat(sead::Quatf* quat); } // 002D18E4
namespace rp { sead::Vector3f* getPlayerFront(); } // 002D1914
s32 func_002D1928(); // 002D1928

extern ButtonItemStockNrvNoItem sButtonItemStockNrvNoItem;
extern ButtonItemStockNrvWait sButtonItemStockNrvWait;
extern ButtonItemStockNrvConfirm sButtonItemStockNrvConfirm;
extern ButtonItemStockNrvInvalid sButtonItemStockNrvInvalid;
extern ButtonItemStockNrvOff sButtonItemStockNrvOff;
