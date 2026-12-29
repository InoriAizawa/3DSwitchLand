#pragma once

#include "Types.hpp"

namespace al { class ScreenCapture; }
namespace al { class ScreenCaptureBuffer; }
namespace sead { class DirectTextureCtr; }
namespace sead { class FrameBufferCtr; }
namespace sead { class Viewport; }

// Copies what the frame buffers hold and draws it again as a picture, for both eyes and the lower screen.
// 0x28 bytes
class al::ScreenCapture
{
public:
    virtual void vf00() {}
    ScreenCapture(sead::FrameBufferCtr* upperFrameBuffer, sead::FrameBufferCtr* lowerFrameBuffer, bool isDepth); // 001D1B00
    void captureUpper(bool isMain); // 001D19BC
    void captureLower(); // 001D1A84
    void drawUpper(sead::Viewport* viewport, bool isMain); // 00333E7C
    void drawLower(sead::Viewport* viewport); // 00333FD0
    void drawUpperMain(sead::Viewport* viewport); // 00333D3C

    al::ScreenCaptureBuffer* mUpperMainBuffer; // 4
    al::ScreenCaptureBuffer* mUpperSubBuffer; // 8
    al::ScreenCaptureBuffer* mLowerBuffer; // C
    sead::DirectTextureCtr* mUpperMainTexture; // 10
    sead::DirectTextureCtr* mUpperSubTexture; // 14
    sead::DirectTextureCtr* mLowerTexture; // 18
    sead::FrameBufferCtr* mUpperFrameBuffer; // 1C
    sead::FrameBufferCtr* mLowerFrameBuffer; // 20
    bool mIsDepth; // 24
    u8 unk25[0x3];
};
