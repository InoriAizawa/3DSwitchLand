#include "Layout/GuideView3DIsEnable.hpp"

#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/GuideView3D.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

bool rp::isEnableGuideView3D()
{
    GuideView3D* guideView3D = (GuideView3D*)al::isExistSceneObj(cSceneObjId_CommonLayoutHolder);
    if (guideView3D) {
        CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
        guideView3D = commonLayoutHolder->mGuideView3D;
        if (guideView3D) guideView3D = (GuideView3D*)(s8)guideView3D->unk2D;
    }
    return (s32)guideView3D;
}
