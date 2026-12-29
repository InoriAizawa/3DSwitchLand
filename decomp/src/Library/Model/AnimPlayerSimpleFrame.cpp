#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Types.hpp"

f32 al::AnimPlayerSimple::getFrame()
{
    return mAnimObj->mAnimFrameController.mFrame;
}
