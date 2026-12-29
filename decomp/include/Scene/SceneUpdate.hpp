#pragma once

#include "Math/Vector.hpp"
#include "Scene/SceneObjId.hpp"
#include "Types.hpp"

class CameraShaker;
class CommonLayoutHolder;
class CounterHolder;
namespace al { class AreaObjDirector; }
namespace al { class ClippingDirector; }
namespace al { class CollisionDirector; }
namespace al { class EffectDataTable; }
namespace al { class EffectSystem; }
namespace al { class ExecuteDirector; }
namespace al { class FogDirector; }
namespace al { class HitSensorDirector; }
namespace al { class ISceneObj; }
namespace al { class LayoutSystem; }
namespace al { class LightDirector; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }
namespace al { class LiveActorKit; }
namespace al { class ModelRenderer; }
namespace al { class ProjTex1dMatrix; }
namespace al { class SceneAudio; }
namespace al { class SceneCameraInfo; }
namespace al { class ShadowVolumeColor; }
namespace al { class StageSwitchDirector; }

// 0x44 bytes, as far as is known
class al::LiveActorKit
{
public:
    LiveActorKit(s32 maxActorNum); // 001C0CCC
    ~LiveActorKit(); // 001C0D54
    void endInit(); // 00274988
    void init(); // 001C0B40
    void execute(); // 00277658

    s32 mMaxActorNum; // 0
    al::ExecuteDirector* mExecuteDirector; // 4
    al::EffectSystem* mEffectSystem; // 8
    al::EffectDataTable* mEffectDataTable; // C
    al::ModelRenderer* mModelRenderer; // 10
    al::FogDirector* mFogDirector; // 14
    al::LightDirector* mLightDirector; // 18
    al::ProjTex1dMatrix* unk1C; // 1C
    al::SceneCameraInfo* mSceneCameraInfo; // 20
    al::ClippingDirector* mClippingDirector; // 24
    al::CollisionDirector* mCollisionDirector; // 28
    al::HitSensorDirector* mHitSensorDirector; // 2C
    al::ShadowVolumeColor* mShadowVolumeColor; // 30
    al::StageSwitchDirector* mStageSwitchDirector; // 34
    al::AreaObjDirector* mAreaObjDirector; // 38
    al::LiveActorGroup* mAllActors; // 3C
    al::LayoutSystem* mLayoutSystem; // 40
};

namespace al { void holdSeVolumeSystem(const char* presetName, s32 startFrames, s32 endFrames); } // 002774FC
namespace rp { CameraShaker* getCameraShaker(); } // 002775B0
namespace al { al::ISceneObj* getSceneObj(SceneObjId index); } // 002775B8
namespace rp { CounterHolder* getCounterHolder(); } // 00277648
namespace rp { CommonLayoutHolder* getCommonLayoutHolder(); } // 00277650
namespace al { void finishCameraUpdate(); } // 0027766C
namespace al { al::SceneAudio* getSceneAudio(); } // 00277684
namespace al { void makeMtxFrontUpPos(sead::Matrix34f* mtx, const sead::Vector3f& front, const sead::Vector3f& up, const sead::Vector3f& pos); } // 0027787C
namespace al { f32 calcClosestSegmentPoint(sead::Vector3f* out, const sead::Vector3f& pos, const sead::Vector3f& start, const sead::Vector3f& end); } // 002778A8
namespace al { void validateHitSensors(al::LiveActor* actor); } // 00277984
