#include "Library/LiveActor/MaterialCodeValidate.hpp"

#include "Library/LiveActor/LiveActor.hpp"

void al::validateMaterialCode(al::LiveActor* actor)
{
    actor->mFlags.mIsValidMaterialCode = true;
}
