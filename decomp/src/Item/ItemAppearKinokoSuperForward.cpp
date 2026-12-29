#include "Item/ItemAppearKinokoSuperForward.hpp"

#include "Item/ItemDirectorInit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::appearKinokoSuperForward(al::LiveActor* actor, const sead::Vector3f& position, const sead::Quatf& quat)
{
    s32 kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
    if (kinokoSuper != 0) kinokoSuper += 0x60;
    vcall<void>(kinokoSuper, 0x8, (s32)&position, (s32)&quat);
}
