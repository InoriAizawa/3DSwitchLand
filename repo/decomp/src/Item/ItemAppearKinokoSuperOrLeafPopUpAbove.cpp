#include "Item/ItemAppearKinokoSuperOrLeafPopUpAbove.hpp"

#include "Item/ItemDirectorInit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::appearItemKinokoSuperOrLeafPopUpAbove(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 kinokoSuper;
    if (!rp::isPlayerFigureMini()) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj, 0x51) == 0) {
            kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
            if (kinokoSuper == 0) goto L25;
        } else {
            kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
            if (kinokoSuper == 0) goto L25;
        }
    } else {
        kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (kinokoSuper == 0) goto L25;
    }
    kinokoSuper += 0x60;
L25:;
    vcall<void>(kinokoSuper, 0xC, (s32)&trans, (s32)&quat);
}
