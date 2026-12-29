#include "Library/LiveActor/ActorModelMtx.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Math/Vector.hpp"

void al::setModelMtx(al::LiveActor* actor, sead::Matrix34f* mtx)
{
    actor->mModelKeeper->setModelMtx(mtx);
}
