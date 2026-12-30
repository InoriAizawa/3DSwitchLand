#include "Item/ItemAppearBoomerangFlowerPopUpAbove.hpp"

#include "Item/ItemDirectorInit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::appearItemBoomerangFlowerPopUpAbove(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 boomerangFlower = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
    if (boomerangFlower != 0) boomerangFlower += 0x60;
    vcall<void>(boomerangFlower, 0xC, (s32)&trans, (s32)&quat);
}
