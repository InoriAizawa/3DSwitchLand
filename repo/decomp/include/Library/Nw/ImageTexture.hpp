#pragma once


namespace nw { namespace gfx { class ResImageTexture; } }
namespace nw { namespace gfx { class ResShadowTexture; } }

namespace nw { namespace gfx { void setupShadowTexture(nw::gfx::ResShadowTexture* texture); } } // 002ABBEC
namespace nw { namespace gfx { void cleanupImageTexture(nw::gfx::ResImageTexture* texture); } } // 002ABC68
