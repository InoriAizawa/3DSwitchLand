#include "Library/Nerve/NerveSmoothValue.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceFind.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CourseSelectScene::requestPreLoadStage()
{
    ProductStageStartParam* startParam = mStartParam;
    const char* stageName_ = startParam->getStageName();
    ProductStageStartParam* startParam2 = mStartParam;
    s32 scenario_ = startParam2->getScenario();
    sead::FormatFixedSafeString<128> archivePath;
    al::makeStageDataArchivePath(&archivePath, stageName_, scenario_, "Map");
    al::Resource* resource = al::findResource(archivePath);
    if (resource) {
        sead::FormatFixedSafeString<32> listName("PreLoadFileList%d", scenario_);
        sead::FormatFixedSafeString<32> listFileName("%s.byml", listName.cstr());
        if ((resource->isExistFile(listFileName) ^ 1) == 0) {
            al::ByamlIter byamlIter(resource->getByml(listName));
            rp::createSceneResourceHeap(stageName_);
            requestLoadStageArchive(archivePath, al::getSceneResourceHeap());
            al::requestPreLoadFiles(byamlIter, al::getSceneResourceHeap());
        }
    }
}
