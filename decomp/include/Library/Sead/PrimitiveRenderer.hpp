#pragma once

#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class Camera; }
namespace sead { class PrimitiveQuadArg; }
namespace sead { class PrimitiveRenderer; }
namespace sead { class PrimitiveRendererCtr; }
namespace sead { class PrimitiveUvArg; }
namespace sead { class Projection; }
namespace sead { class TextureCtr; }
namespace sead { class Viewport; }

// 0x54 bytes, as far as is known
class sead::PrimitiveRenderer : public sead::IDisposer
{
public:
    ~PrimitiveRenderer(); // 002DF954
    static sead::PrimitiveRenderer* createInstance(sead::Heap* heap); // 00101924
    void prepare(sead::Heap* heap, void* shaderBinary, u32 shaderBinarySize); // 001019B8
    void setCamera(const sead::Camera& camera); // 0022521C
    void setProjection(sead::Projection& projection); // 0022520C
    void setViewport(const sead::Viewport& viewport); // 002251FC
    void setModelMatrix(const sead::Matrix34f& matrix); // 002251F4
    void begin(); // 002251E4
    void end(); // 002251D4
    void drawTexturedQuad(sead::TextureCtr* texture, const sead::PrimitiveQuadArg& quad, const sead::PrimitiveUvArg& uv); // 002DF884
    void drawQuad(const sead::PrimitiveQuadArg& arg); // 00225114

    u8 unk10[0x10];
    sead::PrimitiveRendererCtr* mRendererImpl; // 20
    sead::Matrix34f mModelMatrix; // 24
};
