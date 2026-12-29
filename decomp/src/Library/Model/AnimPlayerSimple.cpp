#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nw/Model.hpp"
#include "Types.hpp"

al::AnimPlayerSimple::AnimPlayerSimple(nw::gfx::Model* gfxModel)
{
    mAnimObj = NULL;
    mGfxModel = gfxModel;
    mEmptyAnim = NULL;
    mCurrentResource = NULL;
}
