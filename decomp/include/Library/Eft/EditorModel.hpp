#pragma once

#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002F0344;
namespace nw { namespace eft { class EditorEmitterSetList; } }
namespace nw { namespace eft { class EditorModel; } }
namespace nw { namespace eft { class EditorPreview; } }
namespace nw { namespace eft { class EditorSettings; } }

// One of the five models that the effect editor on the PC can show together with an effect.
// 0x11a4 bytes
class nw::eft::EditorModel
{
public:
    virtual void vf00() {}
    EditorModel(sead::Heap* heap, nw::eft::EditorSettings* settings, s32 index, nw::eft::EditorPreview* preview, nw::eft::EditorEmitterSetList* emitterSetList); // 002E9EA8
    void reset(); // 002E9DB0
    bool isActive(); // 0036EA44

    sead::Heap* mHeap; // 4
    nw::eft::EditorEmitterSetList* mEmitterSetList; // 8
    S_002F0344* unkC; // C
    u8 unk10[0x18];
    sead::FixedSafeString<256> unk28; // 28
    sead::FixedSafeString<128> mEditorText; // 134
    sead::FixedSafeString<256> unk1C0; // 1C0
    sead::FixedSafeString<256> unk2CC[4]; // 2CC
    sead::FixedSafeString<256> unk6FC[2]; // 6FC
    sead::FixedSafeString<256> unk914[2]; // 914
    sead::FixedSafeString<1024> unkB2C; // B2C
    sead::FixedSafeString<512> unkF38; // F38
    s32 unk1144; // 1144
    s32 unk1148; // 1148
    s32 unk114C; // 114C
    s32 unk1150; // 1150
    s32 unk1154; // 1154
    s32 unk1158; // 1158
    s32 mIndex; // 115C
    nw::eft::EditorPreview* mPreview; // 1160
    f32 unk1164; // 1164
    nw::eft::EditorSettings* mSettings; // 1168
    u8 unk116C; // 116C
    u8 unk116D[0x3];
    f32 unk1170; // 1170
    s32 unk1174; // 1174
    s32 unk1178; // 1178
    s32 unk117C; // 117C
    s32 unk1180; // 1180
    s32 unk1184; // 1184
    s32 unk1188; // 1188
    s32 unk118C; // 118C
    s32 unk1190; // 1190
    sead::Vector3f mScale; // 1194
    s32 unk11A0; // 11A0
};
