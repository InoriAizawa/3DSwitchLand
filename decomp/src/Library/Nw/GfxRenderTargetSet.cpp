#include "Library/Nw/GfxRenderTargetSet.hpp"

#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/RenderContextTarget.hpp"
#include "Library/Nw/RenderTarget.hpp"
#include "Library/Nw/RenderTargetDescription.hpp"
#include "Types.hpp"

void nw::gfx::RenderContext::setRenderTarget(nw::gfx::RenderTarget* renderTarget)
{
    nw::gfx::ViewportRect viewportRect;
    f32 height = 0.0f;
    f32 width = height;
    if (renderTarget) {
        nw::gfx::RenderTargetDescription* description = renderTarget->getDescription();
        width = (f32)description->mWidth;
        nw::gfx::RenderTargetDescription* description7 = renderTarget->getDescription();
        height = (f32)description7->mHeight;
    }
    viewportRect.mLeft = 0.0f;
    viewportRect.mTop = 0.0f;
    viewportRect.mRight = 0.0f + width;
    viewportRect.mBottom = 0.0f + height;
    viewportRect.mNear = 0.0f;
    viewportRect.mFar = 1.0f;
    setRenderTargetWithViewport(renderTarget, viewportRect);
}
