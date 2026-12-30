#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class KuriboTowerChildNrvBlowDown;
class KuriboTowerChildNrvHipDropPressDown;
class KuriboTowerChildNrvPressDown;
class KuriboTowerChildNrvSurprise;
class RailPointList;
class RailPointQueue;
struct S_00153C54_4;
struct S_00153C54_4_0;
struct S_00153C54_4_C;
struct S_0026F3FC_4;
namespace al { class AreaObj; }
namespace al { class AreaObjGroup; }
namespace al { class IUseStageSwitch; }
namespace al { class LiveActor; }

// 0x10 bytes, as far as is known
struct S_00153C54_4
{
    S_00153C54_4_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    S_00153C54_4_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0026F3FC_4
{
    al::IUseStageSwitch* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00153C54_4_0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00153C54_4_C
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
class RailPointList
{
public:
    RailPointList(al::LiveActor* host, s32 pointIndex); // 00153C54
    bool isNearPoint(al::LiveActor* actor, f32 distance); // 003285A4
    void next(); // 0027994C
    sead::Vector3f* getCurrentPoint(); // 00217F10
    bool isEdgePoint(); // 00328674

    al::LiveActor* mHost; // 0
    RailPointQueue* mQueue; // 4
    s32 mPointIndex; // 8
    bool mIsReturn; // C
    u8 unkD[0x3];
    sead::Vector3f mReturnPos; // 10
};

namespace al { bool keepInArea(sead::Vector3f* nearestPos, al::LiveActor* actor, al::AreaObjGroup* group, al::AreaObj* areaObj); } // 0026EFD4
namespace al { al::AreaObj* tryFindAreaObj(al::AreaObjGroup* group, const sead::Vector3f& pos); } // 0026F150

extern KuriboTowerChildNrvSurprise sKuriboTowerChildNrvSurprise;
extern KuriboTowerChildNrvPressDown sKuriboTowerChildNrvPressDown;
extern KuriboTowerChildNrvHipDropPressDown sKuriboTowerChildNrvHipDropPressDown;
extern KuriboTowerChildNrvBlowDown sKuriboTowerChildNrvBlowDown;
