#pragma once

#include "Library/Eft/EditorCamera.hpp"
#include "Library/Sead/ProcessMeter.hpp"
#include "Library/Sead/ProcessMeterSection.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class Editor; } }
namespace nw { namespace eft { class ResHeader; } }
namespace nw { namespace eft { class Resource; } }
namespace nw { namespace eft { class System; } }

// The part of the effect editor that runs in the game. Its performance meter is called "PtclEditor".
// 0x11140 bytes
class nw::eft::Editor
{
public:
    Editor(sead::Heap* heap, nw::eft::System* system, s32 resourceIndex); // 002E3E2C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // v14
    static nw::eft::ResHeader* createReservedResource(sead::Heap* heap, s32 emitterSetNum); // 002EB3A8
    void unbindResource(nw::eft::Resource* resource); // 002E3C8C
    void bindResource(nw::eft::Resource* resource); // 002E3CC4

    sead::Heap* mHeap; // 4
    nw::eft::EditorEmitterSetList* mEmitterSetList; // 8
    s32 mResourceIndex; // C
    nw::eft::System* mSystem; // 10
    s32 unk14; // 14
    void* unk18; // 18
    nw::eft::EditorPreview* mPreview; // 1C
    nw::eft::EditorSettings mSettings; // 20
    S_002EBB98* unkF04; // F04
    nw::eft::EditorCamera* mCamera; // F08
    s32 unkF0C; // F0C
    s32 unkF10; // F10
    u8 unkF14[0x10000];
    s32 unk10F14; // 10F14
    s32 unk10F18; // 10F18
    s32 unk10F1C; // 10F1C
    s32 unk10F20; // 10F20
    s32 unk10F24; // 10F24
    s32 unk10F28; // 10F28
    s32 unk10F2C; // 10F2C
    s32 unk10F30; // 10F30
    s32 unk10F34; // 10F34
    s32 unk10F38; // 10F38
    s32 unk10F3C; // 10F3C
    s32 unk10F40; // 10F40
    s32 unk10F44; // 10F44
    s32 unk10F48; // 10F48
    s32 unk10F4C; // 10F4C
    s32 unk10F50; // 10F50
    s32 unk10F54; // 10F54
    s32 unk10F58; // 10F58
    u8 unk10F5C; // 10F5C
    u8 unk10F5D; // 10F5D
    u8 unk10F5E; // 10F5E
    u8 unk10F5F[0x1];
    s32 unk10F60; // 10F60
    s32 unk10F64; // 10F64
    u8 unk10F68[0x4];
    u8 unk10F6C; // 10F6C
    u8 unk10F6D; // 10F6D
    u8 unk10F6E[0x2];
    void* unk10F70[2]; // 10F70
    s32 unk10F78; // 10F78
    u8 unk10F7C[0x4];
    void* mStripeVertexBuffers[2]; // 10F80
    u16* mStripeIndexBuffer; // 10F88
    s32 unk10F8C; // 10F8C
    sead::ProcessMeterBarBase mMeterBar; // 10F90
    sead::ProcessMeterSection mMeterSections[6]; // 11000
    u8 unk110F0[0x50];
};
