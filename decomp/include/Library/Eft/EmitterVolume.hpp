#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002E6AA0;
struct S_002E6AA0_;
struct S_002E6AA0__;
struct S_002E6AA0__C;
struct S_002E6B64;
struct S_002E6B64_;
struct S_002E6B64__;
struct S_002E6B64__C;
struct S_002E6C28;
struct S_002E6C28_;
struct S_002E6C28__;
struct S_002E6C28__C;
struct S_002E7050;
struct S_002E7050_;
struct S_002E7050__;
struct S_002E7050__C;
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class PtclInstance; } }
namespace nw { namespace eft { class System; } }

// 0xec bytes, as far as is known
struct S_002E6AA0__
{
    u8 unk0[0x24];
    s32 unk24; // 24
    u8 unk28[0x8];
    s32 unk30; // 30
    u8 unk34[0xac];
    f32 unkE0; // E0
    f32 unkE4; // E4
    f32 unkE8; // E8
};

// 0x10 bytes, as far as is known
struct S_002E6AA0_
{
    u8 unk0[0xc];
    S_002E6AA0__C* unkC; // C
};

// 0x30 bytes, as far as is known
struct S_002E6AA0
{
    f32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
};

// 0xec bytes, as far as is known
struct S_002E6B64__
{
    u8 unk0[0x28];
    s32 unk28; // 28
    u8 unk2C[0x8];
    s32 unk34; // 34
    u8 unk38[0xa8];
    f32 unkE0; // E0
    f32 unkE4; // E4
    f32 unkE8; // E8
};

// 0x10 bytes, as far as is known
struct S_002E6B64_
{
    u8 unk0[0xc];
    S_002E6B64__C* unkC; // C
};

// 0x30 bytes, as far as is known
struct S_002E6B64
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
};

// 0xec bytes, as far as is known
struct S_002E6C28__
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
    u8 unk30[0x8];
    s32 unk38; // 38
    u8 unk3C[0xa4];
    f32 unkE0; // E0
    f32 unkE4; // E4
    f32 unkE8; // E8
};

// 0x10 bytes, as far as is known
struct S_002E6C28_
{
    u8 unk0[0xc];
    S_002E6C28__C* unkC; // C
};

// 0x30 bytes, as far as is known
struct S_002E6C28
{
    f32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0xec bytes, as far as is known
struct S_002E7050__
{
    u8 unk0[0x24];
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    u8 unk3C[0xa4];
    f32 unkE0; // E0
    f32 unkE4; // E4
    f32 unkE8; // E8
};

// 0x10 bytes, as far as is known
struct S_002E7050_
{
    u8 unk0[0xc];
    S_002E7050__C* unkC; // C
};

// 0x30 bytes, as far as is known
struct S_002E7050
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x198 bytes, as far as is known
struct S_002E6AA0__C
{
    u8 unk0[0x18c];
    f32 unk18C; // 18C
    f32 unk190; // 190
    f32 unk194; // 194
};

// 0x198 bytes, as far as is known
struct S_002E6B64__C
{
    u8 unk0[0x18c];
    f32 unk18C; // 18C
    f32 unk190; // 190
    f32 unk194; // 194
};

// 0x198 bytes, as far as is known
struct S_002E6C28__C
{
    u8 unk0[0x18c];
    f32 unk18C; // 18C
    f32 unk190; // 190
    f32 unk194; // 194
};

// 0x198 bytes, as far as is known
struct S_002E7050__C
{
    u8 unk0[0x18c];
    f32 unk18C; // 18C
    f32 unk190; // 190
    f32 unk194; // 194
};

namespace nw { namespace eft { void emitPoint(nw::eft::EmitterInstance* emitter); } } // 002E6208
namespace nw { namespace eft { void emitCircle(nw::eft::EmitterInstance* emitter); } } // 002E62F4
namespace nw { namespace eft { void emitSphere(nw::eft::EmitterInstance* emitter); } } // 002E6438
namespace nw { namespace eft { void emitFillBox(nw::eft::EmitterInstance* emitter); } } // 002E65DC
namespace nw { namespace eft { void emitCylinder(nw::eft::EmitterInstance* emitter); } } // 002E678C
namespace nw { namespace eft { void emitRectangle(nw::eft::EmitterInstance* emitter); } } // 002E690C
namespace nw { namespace eft { u32* writeChildRotateX(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child); } } // 002E6AA0
namespace nw { namespace eft { u32* writeChildRotateY(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child); } } // 002E6B64
namespace nw { namespace eft { u32* writeChildRotateZ(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child); } } // 002E6C28
namespace nw { namespace eft { void emitFillCircle(nw::eft::EmitterInstance* emitter); } } // 002E6CEC
namespace nw { namespace eft { void emitFillSphere(nw::eft::EmitterInstance* emitter); } } // 002E6E60
namespace nw { namespace eft { u32* writeChildRotateXYZ(u32* command, nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* child); } } // 002E7050
namespace nw { namespace eft { void emitFillCylinder(nw::eft::EmitterInstance* emitter); } } // 002E71C8

extern nw::eft::System* sEmitterCalcSystem;
extern sead::Vector3f* sEmitterRandomVectors;
