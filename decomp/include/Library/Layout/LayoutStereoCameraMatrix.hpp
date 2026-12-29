#pragma once

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001E448C_54;
namespace al { class LayoutCameraInfo; }
namespace al { class LayoutStereoCamera; }
namespace al { class LayoutSystem; }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class GraphicsResource; } }

// What drawing layouts needs: shaders, the drawer and the matrices for both screens.
// 0x58 bytes, as far as is known
class al::LayoutSystem
{
public:
    LayoutSystem(); // 001D0E0C
    void loadShaders(); // 001D0BFC
    void updateCameraInfo(al::LayoutCameraInfo* cameraInfo); // 001E4588
    void resetProjection(); // 00249CB8
    void update(); // 001E448C

    s32 unk0; // 0
    nw::lyt::GraphicsResource* mGraphicsResource; // 4
    nw::lyt::DrawInfo* mDrawInfo; // 8
    nw::lyt::Drawer* mDrawer; // C
    sead::Matrix44f mProjection; // 10
    al::LayoutStereoCamera* mUpperCamera; // 50
    al::LayoutStereoCamera* mWorldCamera; // 54
};

// 0x310 bytes, as far as is known
struct S_001E448C_54
{
    u8 unk0[0x4];
    f32 unk4; // 4
    nn::ulcd::StereoCamera unk8; // 8
    sead::Matrix34f unk68; // 68
    u8 unk98[0x278];
};
