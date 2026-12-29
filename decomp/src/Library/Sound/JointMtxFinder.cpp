#include "Library/Sound/JointMtxFinder.hpp"

#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"
#include "Library/Execute/ExecutorListBase.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

al::JointMtxFinder::JointMtxFinder(al::ModelKeeper* modelKeeper)
{
    mModelKeeper = modelKeeper;
}

sead::Matrix34f* al::JointMtxFinder::getJointMtxPtr(const char* jointName)
{
    return mModelKeeper->getJointMtxPtr(jointName);
}

void al::ExecuteTableHolderDraw::executeList(const char* listName)
{
    for (s32 i = 0; mActiveListNum > i; i++) {
        if (al::isEqualString(mActiveLists[i]->mName, listName)) {
            al::ExecutorListBase* activeLists = mActiveLists[i];
            activeLists->executeList();
        }
    }
}

void al::ExecuteTableHolderDraw::execute()
{
    for (s32 i = 0; mActiveListNum > i; i++) {
        al::ExecutorListBase* activeLists = mActiveLists[i];
        activeLists->executeList();
    }
}
