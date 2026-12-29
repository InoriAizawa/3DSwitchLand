#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001E95E4_0;
namespace al { class ByamlIter; }
namespace al { class Rail; }
namespace al { class RailSection; }

// 0x14 bytes, as far as is known
class al::Rail
{
public:
    Rail(); // 001E982C
    f32 getTotalLength(); // 00260FA0
    void calcPos(sead::Vector3f* pos, f32 coord); // 00260F48
    f32 getIncludedSectionLength(f32* partDistance, f32* restDistance, f32 coord); // 002495C8
    f32 calcNearestCoord(const sead::Vector3f& position, f32 interval); // 00336EA4
    void calcPosDir(sead::Vector3f* pos, sead::Vector3f* dir, f32 coord); // 0023E7F0
    f32 normalizeLength(f32 coord); // 0023E85C
    s32 getIncludedSection(al::RailSection** section, f32* sectionDistance, f32 coord); // 0021677C
    void init(const al::ByamlIter& iter); // 001E95E4
    s32 getIncludedSectionIndex(f32 coord); // 00216770

    al::ByamlIter** mPointIters; // 0
    al::RailSection* mSections; // 4
    s32 mSectionNum; // 8
    s32 mPointNum; // C
    bool mIsClosed; // 10
    u8 unk11[0x3];
};

// 0x4 bytes, as far as is known
struct S_001E95E4_0
{
    sead::SafeString* unk0; // 0
};
