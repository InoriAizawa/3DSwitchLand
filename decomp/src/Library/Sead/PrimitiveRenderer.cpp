#include "Library/Sead/PrimitiveRenderer.hpp"


sead::PrimitiveRenderer::~PrimitiveRenderer()
{
    operator delete(mRendererImpl);
}
