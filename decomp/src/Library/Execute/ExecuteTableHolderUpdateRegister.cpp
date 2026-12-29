#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"

#include "Library/Execute/ExecutorListFunctor.hpp"
#include "Library/Execute/ExecutorListIUseExecutorUpdate.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Types.hpp"

bool al::ExecuteTableHolderUpdate::tryRegisterUser(void* user, const char* listName)
{
    s32 isRegistered = 0;
    s32 i = isRegistered;
    if (mExecuteListNum > 0) {
        do {
            al::ExecutorListIUseExecutorUpdate* list = mExecuteLists[i];
            if (al::isEqualString(list->mName, listName)) {
                list->registerUser(user);
                isRegistered = 1;
            }
            i++;
        } while (mExecuteListNum > i);
    }
    return isRegistered;
}

bool al::ExecuteTableHolderUpdate::tryRegisterFunctor(const al::FunctorBase& functor, const char* listName)
{
    s32 isRegistered = 0;
    s32 listIndex = isRegistered;
    if (mFunctorListNum > 0) {
        do {
            al::ExecutorListFunctor* functorList = mFunctorLists[listIndex];
            if (al::isEqualString(functorList->mName, listName)) {
                functorList->registerFunctor(functor);
                isRegistered = 1;
            }
            listIndex++;
        } while (mFunctorListNum > listIndex);
    }
    return isRegistered;
}
