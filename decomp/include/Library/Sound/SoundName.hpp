#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ProductSequence;
struct S_003F39E0;
namespace al { class LayoutActor; }
namespace al { class Scene; }
namespace al { class ScreenCapture; }
namespace al { class ScreenCaptureExecutor; }
namespace al { class SoundArchiveAccessor; }
namespace nn { namespace os { class CriticalSection; } }
namespace sead { class FrameBufferCtr; }
namespace sead { class Viewport; }

// 0xc bytes, as far as is known
class al::ScreenCaptureExecutor
{
public:
    ScreenCaptureExecutor(sead::FrameBufferCtr* upperFrameBuffer, sead::FrameBufferCtr* lowerFrameBuffer); // 001E0E38
    bool tryCaptureUpper(bool isMain); // 001E0D60
    void tryCaptureLower(); // 001E0DB8
    void requestCaptureUpper(bool isStopDraw); // 001E0DE8
    void requestCapture(bool isStopDraw); // 001E0E0C
    void tryDrawUpper(sead::Viewport* viewport, bool isMain); // 003359A8
    void tryDrawLower(sead::Viewport* viewport); // 00335990

    al::ScreenCapture* mScreenCapture; // 0
    bool mIsRequestUpperMain; // 4
    bool mIsRequestUpperSub; // 5
    bool mIsRequestLower; // 6
    bool mIsDrawUpperMain; // 7
    bool mIsDrawUpperSub; // 8
    bool mIsDrawLower; // 9
    u8 unkA[0x2];
};

namespace al { s32 getSoundId(const sead::SafeString& name); } // 0025215C
namespace al { const char* getSoundName(s32 soundId); } // 00252178
namespace rp { bool setStageSeType(s32 type); } // 00252194
namespace rp { bool isExistSoundSystem(); } // 00252274
namespace al { void updateCameraVelocityOffset(f32* offset, const sead::Vector3f& dir, f32 maxOffset); } // 002522A0
namespace rp { bool isEulaAgreed(); } // 002523C4
namespace rp { bool isEulaDisagreed(); } // 0025252C
namespace rp { bool isStreetPassRestrictedByParentalControl(); } // 00252550
void setExistStreetPassBox(bool isExist); // 00252584
namespace rp { bool isEmptyAllFiles(); } // 002525B8
namespace rp { bool isSaveDataAccessSuccess(); } // 00252600
namespace rp { void setGuideLineMessage(al::LayoutActor* layout, const char* paneName, const char* messageLabel); } // 0025261C
namespace sead { s32 appendWithFormat(sead::WBufferedSafeString* string, const char16* format, ...); } // 00252674
namespace rp { void requestCaptureByScene(ProductSequence* productSequence, al::Scene* scene); } // 00252764

extern al::SoundArchiveAccessor* sSoundArchiveAccessor;
extern nn::os::CriticalSection sApplicationIconLock;
extern S_003F39E0* data_003F39E0;
