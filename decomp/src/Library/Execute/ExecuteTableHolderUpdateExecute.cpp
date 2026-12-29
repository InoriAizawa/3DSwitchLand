#include "Library/Execute/ExecuteTableHolderUpdateExecute.hpp"

#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"
#include "Library/Execute/ExecutorListBase.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Types.hpp"

void al::ExecuteTableHolderUpdate::executeList(const char* listName)
{
    for (s32 i = 0; mActiveListNum > i; i++) {
        if (al::isEqualString(mActiveLists[i]->mName, listName)) {
            al::ExecutorListBase* activeLists = mActiveLists[i];
            activeLists->executeList();
        }
    }
}

void al::ExecuteTableHolderUpdate::execute()
{
    for (s32 i = 0; mActiveListNum > i; i++) {
        al::ExecutorListBase* activeLists = mActiveLists[i];
        activeLists->executeList();
    }
}
